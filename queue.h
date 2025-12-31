#ifndef QUEUE_H
#define QUEUE_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t *buf;          // buffer bên ngoài cấp
    uint16_t size;         // kích thước buffer
    volatile uint16_t head; // vị trí ghi
    volatile uint16_t tail; // vị trí đọc
} Queue_t;


void Queue_Init( volatile Queue_t *q, uint8_t *buf, uint16_t size);


bool Queue_Push( volatile Queue_t *q, uint8_t data);


bool Queue_Pop(volatile Queue_t *q, uint8_t *data);


bool Queue_IsEmpty(volatile Queue_t *q);
bool Queue_IsFull(volatile Queue_t *q);

#endif
