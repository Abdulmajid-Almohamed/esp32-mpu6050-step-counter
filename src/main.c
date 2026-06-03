#include <stdio.h>
#include <math.h>                // för sqrtf()
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_pm.h"              // för power management
#include "esp_err.h"             // för ESP_ERROR_CHECK()
#include "i2c.h"                 // din egen I2C-modul
#include "mpu6050.h"             // din MPU6050-modul
#include "buffer.h"
#include "driver/gpio.h"




// Sampling frequency = 25 Hz
// Humans rarely exceed 5 steps per second → Nyquist = 10 Hz
// 25 Hz chosen as a safe balance between accuracy and power consumption
#define SAMPLING_PERIOD_MS 40  // 25 Hz = 40 ms per sample
#define ALGO_PERIOD_MS 2000  // hur ofta algoritmen körs för steg (varannan sekund)

circular_buffer_t accelBuffer;
int step_count = 0;

#define LED_PIN 27
#define BUTTON_PIN 26
#define STEP_GOAL 10



// FreeRTOS task: sampling acceleration

void sampling_task()
{
    accel_data_t data;
    //Konverterar 40 ms till FreeRTOS "ticks"
    const TickType_t xFrequency = pdMS_TO_TICKS(SAMPLING_PERIOD_MS);
    TickType_t xLastWakeTime = xTaskGetTickCount();

    while (1)
    {
        // 1️ Läs acceleration från MPU6050
        readAcceleration(&data);

        // 2️ Beräkna magnitud (total acceleration)
        float magnitude = sqrtf((data.x * data.x) +
                                (data.y * data.y) +
                                (data.z * data.z));

        // 3️ Lägg till i buffern
        addToBuffer(&accelBuffer, magnitude);

        // 4️ Skriv ut för att se att det funkar (valfritt)
        //printf("Ny mätning: %.2f\n", magnitude);

        // 5️ Vänta tills nästa sampling
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

void print_task()
{
    while (1)
    {
        //printf("\n========== BUFFER STATUS ==========\n");
        printBuffer(&accelBuffer);
        //printf("Antal värden i buffern: %d\n", getBufferCount(&accelBuffer));
        //printf("===================================\n");

        //Vänta 2 sekunder mellan varje utskrift
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

// FreeRTOS task: Step detection (förberedd)
void step_count_task()
{
    // K=1.5 chosen as a balance: lower values detect more steps (sensitive to noise),
    // higher values miss actual steps (too strict). Tested and adjusted for walking speed.
    const float K = 1.5f;
    // 300ms chosen because: humans rarely exceed ~3.3 steps/second during normal walking
    // This debouncing prevents counting the same step multiple times when acceleration
    // remains above threshold for several samples during a single heel strike
    const int MIN_STEP_INTERVAL_MS = 300;
    static int samples_since_last_step = 999; // stort startvärde så första steget går igenom
    
    while (1)
    {
        int size = getBufferCount(&accelBuffer);
        if (size > 0)
        {
            // --- 1️ Hitta var det äldsta värdet finns ---
            int start = (accelBuffer.head - accelBuffer.count + BUFFER_SIZE) % BUFFER_SIZE;

            // --- 2️ Räkna ut mean ---
            float sum = 0.0f;
            for (int i = 0; i < size; i++) {
                int index = (start + i) % BUFFER_SIZE;
                sum += accelBuffer.data[index];
            }
            float mean = sum / size;

            // --- 3 Räkna ut SD ---
            float sum_diff_sq = 0.0f;
            for (int i = 0; i < size; i++) {
                int index = (start + i) % BUFFER_SIZE;
                float value = accelBuffer.data[index];
                sum_diff_sq += (value - mean) * (value - mean);
            }
            float sd = sqrtf(sum_diff_sq / size);
            // Håll SD över ett minimum för att undvika falskt detekterade steg från brus
            // 400.0f chosen through testing: high enough to filter out stationary noise,
            // but low enough to detect gentle walking movements (walking typically SD ~2000-4000)
            const float MIN_SD = 400.0f;
            if (sd < MIN_SD)
                sd = MIN_SD;
            

            // --- 4️ Beräkna tröskelvärde ---
            float threshold = mean + K * sd;

            // --- 5️ Gå igenom alla värden och hitta steg ---
            int local_steps = 0;
            for (int i = 0; i < size; i++)
            {
                int index = (start + i) % BUFFER_SIZE;
                float value = accelBuffer.data[index];
                
                if (value > threshold && samples_since_last_step > (MIN_STEP_INTERVAL_MS / SAMPLING_PERIOD_MS))
                {
                    step_count++;
                    local_steps++;
                    samples_since_last_step = 0;
                }
                
                samples_since_last_step++;
            }

            // --- 6️ Skriv ut resultat ---
            printf("\n--- Step Analysis ---\n");
            printf("Antal prover: %d\n", size);
            printf("Mean: %.2f\tSD: %.2f\n", mean, sd);
            printf("Threshold: %.2f\n", threshold);
            printf("Steg hittade denna gång: %d\tTotalt: %d\n", local_steps, step_count);
            
            // --- 7️ Rensa bufferten ---
            initBuffer(&accelBuffer);
        }
        else
        {
            printf("Buffer tom, väntar på data...\n");
        }
        
        vTaskDelay(pdMS_TO_TICKS(ALGO_PERIOD_MS));
    }
}

void button_task()
{
    while (1)
    {
        // Vänta tills knappen trycks (logiknivå 0)
        if (gpio_get_level(BUTTON_PIN) == 0)
        {
            if (step_count >= STEP_GOAL)
            {
                gpio_set_level(LED_PIN, 1);  // Mål uppnått → LED ON
                printf(" Step goal reached! (%d steps)\n", step_count);
            }
            else
            {
                gpio_set_level(LED_PIN, 0);  // Ej uppnått → LED OFF
                printf(" Keep going! %d / %d steps\n", step_count, STEP_GOAL);
            }

            // Debounce för att undvika flera tryck
            vTaskDelay(pdMS_TO_TICKS(300));
        }

        vTaskDelay(pdMS_TO_TICKS(50)); // Kontrollera knappen ofta
    }
}



void app_main(void)
{
    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

    gpio_reset_pin(BUTTON_PIN);
    gpio_set_direction(BUTTON_PIN, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BUTTON_PIN, GPIO_PULLUP_ONLY);  // knapp mot GND
    printf("Initierar systemet...\n");

    // Initiera sensorn och I2C
    initI2C(33, 32);
    initMPU6050();

    // Initiera buffern
    initBuffer(&accelBuffer);

    // Starta sampling-task
    xTaskCreate(sampling_task, "sampling_task", 4096, NULL, 5, NULL);

    // (valfritt) – task som visar buffern ibland
    //xTaskCreate(print_task, "print_task", 4096, NULL, 4, NULL);
    xTaskCreate(step_count_task, "step_count_task", 4096, NULL,6, NULL);
    xTaskCreate(button_task, "button_task", 4096, NULL,4, NULL);
}




