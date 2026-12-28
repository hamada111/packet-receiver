#include <stdint.h>
#include <stddef.h>
#include "ring_buffer.h"

/* 1バイト書き込む。失敗したら false */
bool rb_push(RingBuf *rb, uint8_t data)
{
    if (rb == NULL) { return false; }
    if (rb->count == RB_SIZE) { return false; }

    rb->buf[rb->head] = data;
    rb->head = (rb->head + 1) % RB_SIZE;
    rb->count = rb->count + 1;
    return true;
}

/* 1バイト読み出す。失敗したら false */
bool rb_pop(RingBuf *rb, uint8_t *data)
{
    if (rb == NULL || data == NULL) { return false; }
    if (rb->count == 0) { return false; }              /* (1) 空なら失敗 */

    *data = rb->buf[rb->tail];                    /* (2) 渡す先  (3) 読む位置 */
    rb->tail = (rb->tail + 1) % RB_SIZE;                         /* (4) 次の位置へ進める */
    rb->count = rb->count - 1;                        /* (5) 個数を更新 */
    return true;
}