#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define RB_SIZE 16

typedef struct {
    uint8_t buf[RB_SIZE];   /* データをためる箱 */
    uint8_t head;           /* 次に書く位置 */
    uint8_t tail;           /* 次に読む位置 */
    uint8_t count;          /* たまっている個数 */
} RingBuf;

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

int main(void)
{
    RingBuf rb = {0};

    for (uint8_t i = 1; i <= 17; i++) {
        printf("%u: %d\n", i, rb_push(&rb, i));
    }
    printf("head=%u count=%u\n", rb.head, rb.count);

    uint8_t d = 0;
    for (int i = 1; i <= 17; i++) {
        bool ok = rb_pop(&rb, &d);
        printf("%d: ok=%d data=%u\n", i, ok, d);
    }
    printf("tail=%u count=%u\n", rb.tail, rb.count);
    return 0;
}