#ifndef BUFFER_H
#define BUFFER_H

#include <stdint.h>
#include <stdbool.h> 


// -----------------------------
// Storlek på buffern
// -----------------------------
// Du kan ändra detta senare beroende på hur många värden du vill lagra
#define BUFFER_SIZE 50

// -----------------------------
// Struktur för cirkulär buffer
// -----------------------------

typedef struct {
    float data[BUFFER_SIZE]; // lagrar magnitudvärden
    int head;                // nästa position att skriva till
    int count;               // antal lagrade värden (<= BUFFER_SIZE)
} circular_buffer_t;

// -----------------------------
// Funktionsdeklarationer
// -----------------------------

// Initierar buffern (nollställer innehåll)
void initBuffer(circular_buffer_t *buf);

// Lägger till ett nytt värde i buffern (ersätter äldsta om full)
void addToBuffer(circular_buffer_t *buf, float value);

// Läser värdet på en viss position (utan att ta bort det)
bool readFromBuffer(circular_buffer_t *buf, int index, float *outValue);

// Returnerar antal värden som just nu finns i buffern
int getBufferCount(circular_buffer_t *buf);

// Skriver ut bufferns innehåll (för debug/test)
void printBuffer(circular_buffer_t *buf);

#endif
