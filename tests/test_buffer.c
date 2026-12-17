#include "buffer.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    circular_buffer_t buffer;
    float value = -1.0f;
    initBuffer(&buffer);
    assert(getBufferCount(&buffer) == 0);
    assert(!readFromBuffer(&buffer, 0, &value));
    assert(!readFromBuffer(&buffer, -1, &value));
    assert(value == -1.0f);

    /* Retain the latest capacity values in insertion order after wraparound. */
    for (int i = 0; i < BUFFER_SIZE + 25; ++i) {
        addToBuffer(&buffer, (float)i);
    }
    assert(getBufferCount(&buffer) == BUFFER_SIZE);
    for (int i = 0; i < BUFFER_SIZE; ++i) {
        assert(readFromBuffer(&buffer, i, &value));
        assert(value == (float)(25 + i));
    }
    assert(!readFromBuffer(&buffer, BUFFER_SIZE, &value));

    initBuffer(&buffer);
    assert(getBufferCount(&buffer) == 0);
    assert(!readFromBuffer(&buffer, 0, &value));
    addToBuffer(&buffer, 123.5f);
    assert(readFromBuffer(&buffer, 0, &value));
    assert(value == 123.5f);
    puts("PASS: empty state, invalid indices, wraparound, overwrite and reset");
    return 0;
}
