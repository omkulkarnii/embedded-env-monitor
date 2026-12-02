#include "ring_buffer.h"

void RB_Init(RingBuffer *rb) {
    rb->count = 0;
    rb->idx   = 0;
    for (int i = 0; i < RB_CAPACITY; i++) rb->data[i] = 0.0f;
}

void RB_Push(RingBuffer *rb, float value) {
    rb->data[rb->idx] = value;
    rb->idx = (rb->idx + 1) % RB_CAPACITY;
    if (rb->count < RB_CAPACITY) rb->count++;
}

float RB_Average(const RingBuffer *rb) {
    if (rb->count == 0) return 0.0f;
    float sum = 0.0f;
    for (uint32_t i = 0; i < rb->count; i++) sum += rb->data[i];
    return sum / (float)rb->count;
}

float RB_Min(const RingBuffer *rb) {
    if (rb->count == 0) return 0.0f;
    float m = rb->data[0];
    for (uint32_t i = 1; i < rb->count; i++) if (rb->data[i] < m) m = rb->data[i];
    return m;
}

float RB_Max(const RingBuffer *rb) {
    if (rb->count == 0) return 0.0f;
    float m = rb->data[0];
    for (uint32_t i = 1; i < rb->count; i++) if (rb->data[i] > m) m = rb->data[i];
    return m;
}
