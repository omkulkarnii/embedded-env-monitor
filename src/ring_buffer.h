#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>

#define RB_CAPACITY 10

typedef struct {
    float    data[RB_CAPACITY];
    uint32_t count;   /* number of valid entries (<= RB_CAPACITY) */
    uint32_t idx;      /* next write position                     */
} RingBuffer;

void  RB_Init(RingBuffer *rb);
void  RB_Push(RingBuffer *rb, float value);
float RB_Average(const RingBuffer *rb);
float RB_Min(const RingBuffer *rb);
float RB_Max(const RingBuffer *rb);

#endif /* RING_BUFFER_H */
