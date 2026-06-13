#include <stdio.h>
#include <stdint.h>

#define BUFFER_SIZE 8U

#define RB_OK 0
#define RB_ERROR -1

/* Structure for ring buffer */
typedef struct
{
    uint8_t buffer[BUFFER_SIZE];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} RingBuffer;

/* Create one ring buffer object */
static RingBuffer rb;

/* Initialize the buffer */
void ringbuf_init(void)
{
    rb.head = 0U;
    rb.tail = 0U;
    rb.count = 0U;
}

/* Check whether buffer is empty */
uint8_t ringbuf_is_empty(void)
{
    return (rb.count == 0U);
}

/* Check whether buffer is full */
uint8_t ringbuf_is_full(void)
{
    return (rb.count == BUFFER_SIZE);
}

/* Return current number of bytes in buffer */
uint8_t ringbuf_count(void)
{
    return rb.count;
}

/* Write one byte into the buffer */
int ringbuf_write(uint8_t data)
{
    /* Do not write if buffer is already full */
    if (ringbuf_is_full())
    {
        return RB_ERROR;
    }

    rb.buffer[rb.head] = data;

    /*
     * Move head to next position.
     * Bitwise AND is used instead of modulo (%)
     * because it is faster on many embedded systems.
     * This works because buffer size is 8,
     * which is a power of 2.
     */
    rb.head = (rb.head + 1U) & (BUFFER_SIZE - 1U);

    rb.count++;

    return RB_OK;
}

/* Read one byte from the buffer */
int ringbuf_read(uint8_t *data)
{
    /* Return error if buffer is empty */
    if (ringbuf_is_empty())
    {
        return RB_ERROR;
    }

    *data = rb.buffer[rb.tail];

    /* Move tail to next position */
    rb.tail = (rb.tail + 1U) & (BUFFER_SIZE - 1U);

    rb.count--;

    return RB_OK;
}

int main(void)
{
    uint8_t data;
    uint8_t i;

    /* Initial data to fill the buffer */
    uint8_t initial_data[BUFFER_SIZE] =
    {
        0x41, 0x42, 0x43, 0x44,
        0x45, 0x46, 0x47, 0x48
    };

    /* Data used after reading 3 bytes */
    uint8_t new_data[3] = {0x49, 0x4A, 0x4B};

    ringbuf_init();

    /* Step 1: Write 8 bytes into the buffer */
    for (i = 0U; i < BUFFER_SIZE; i++)
    {
        if (ringbuf_write(initial_data[i]) == RB_OK)
        {
            printf("[WRITE] 0x%02X -> OK (count=%u)",
                   initial_data[i],
                   ringbuf_count());

            if (ringbuf_is_full())
            {
                printf(" FULL");
            }

            printf("\n");
        }
    }

    /* Step 2: Try writing one more byte */
    if (ringbuf_write(0x99) == RB_ERROR)
    {
        printf("[WRITE] 0x99 -> FAIL (buffer full)\n");
    }

    /* Step 3: Read first 3 bytes */
    for (i = 0U; i < 3U; i++)
    {
        if (ringbuf_read(&data) == RB_OK)
        {
            printf("[READ] -> 0x%02X (count=%u)\n",
                   data,
                   ringbuf_count());
        }
    }

    /* Step 4: Write 3 new bytes */
    for (i = 0U; i < 3U; i++)
    {
        if (ringbuf_write(new_data[i]) == RB_OK)
        {
            printf("[WRITE] 0x%02X -> OK (count=%u)\n",
                   new_data[i],
                   ringbuf_count());
        }
    }

    /* Step 5: Read all remaining bytes */
    while (!ringbuf_is_empty())
    {
        if (ringbuf_read(&data) == RB_OK)
        {
            printf("[READ] -> 0x%02X (count=%u)\n",
                   data,
                   ringbuf_count());
        }
    }

    /* Step 6: Try reading from empty buffer */
    if (ringbuf_read(&data) == RB_ERROR)
    {
        printf("[READ] (empty) -> FAIL (buffer empty)\n");
    }

    return 0;
}
