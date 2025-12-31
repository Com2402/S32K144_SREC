#include "queue.h"

void Queue_Init(volatile Queue_t *q, uint8_t *buf, uint16_t size)
{
    q->buf  = buf;
    q->size = size;
    q->head = 0;
    q->tail = 0;
}

bool Queue_IsEmpty(volatile Queue_t *q)
{
    return (q->head == q->tail);
}

bool Queue_IsFull(volatile Queue_t *q)
{
    return ((q->head + 1) % q->size) == q->tail;
}

bool Queue_Push(volatile Queue_t *q, uint8_t data)
{
    uint16_t next = (q->head + 1) % q->size;

    if (next == q->tail) {

        return false;
    }

    q->buf[q->head] = data;
    q->head = next;
    return true;
}

bool Queue_Pop( volatile Queue_t *q, uint8_t *data)
{
    if (Queue_IsEmpty(q)) {
        return false;
    }

    *data = q->buf[q->tail];
    q->tail = (q->tail + 1) % q->size;
    return true;
}
