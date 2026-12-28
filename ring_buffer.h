#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stdbool.h>

#define RB_SIZE 16

typedef struct {
    uint8_t buf[RB_SIZE];   /* データをためる箱 */
    uint8_t head;           /* 次に書く位置 */
    uint8_t tail;           /* 次に読む位置 */
    uint8_t count;          /* たまっている個数 */
} RingBuf;

bool rb_push(RingBuf *rb, uint8_t data);
bool rb_pop(RingBuf *rb, uint8_t *data);

#endif