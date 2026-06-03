#include "buffer.h"
#include <stdio.h>   // för printf om vi vill debugga


void initBuffer(circular_buffer_t *buf)
{
    buf->head = 0;
    buf->count = 0;

    // Nollställ innehållet 
    for (int i = 0; i < BUFFER_SIZE; i++) {
        buf->data[i] = 0.0f;
    }

    printf("Buffer initialiserad (storlek = %d)\n", BUFFER_SIZE);
}


void addToBuffer(circular_buffer_t *buf, float value)
{
    //  Lägg in värdet på nuvarande head-position
    buf->data[buf->head] = value;

    //  Flytta head till nästa position (cirkulärt)
    buf->head = (buf->head + 1) % BUFFER_SIZE;

    //  Om buffern inte är full – öka count
    if (buf->count < BUFFER_SIZE)
    {
        buf->count++;
    }

    // Om buffern är full så skrivs äldsta värden över automatiskt
}

// Läser värdet på en viss position (utan att ta bort det)
// -----------------------------
bool readFromBuffer(circular_buffer_t *buf, int index, float *outValue)
{
    //  Kontrollera att indexet är giltigt
    if (index < 0 || index >= buf->count)
    {
        return false; // ogiltigt index
    }

    //  Beräkna den faktiska positionen i arrayen
    int start = (buf->head - buf->count + BUFFER_SIZE) % BUFFER_SIZE;
    int pos = (start + index) % BUFFER_SIZE;

    //  Hämta värdet
    *outValue = buf->data[pos];
    return true;
}

int getBufferCount(circular_buffer_t *buf)
{
    return buf->count;
}

// Skriver ut hela bufferns innehåll (för debug)
// -----------------------------
void printBuffer(circular_buffer_t *buf)
{
    //printf("Bufferinnehåll (%d värden):\n", buf->count);

    float value;
    for (int i = 0; i < buf->count; i++)
    {
        if (readFromBuffer(buf, i, &value))
        {
            printf("  [%02d] %.2f\n", i, value);
        }
    }
    printf("-----------------------------\n");
}