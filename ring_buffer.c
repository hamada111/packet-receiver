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

int main(void)
{
    RingBuf rb = {0};

    for (uint8_t i = 1; i <= 17; i++) {
        printf("%u: %d\n", i, rb_push(&rb, i));
    }
    printf("head=%u count=%u\n", rb.head, rb.count);
    return 0;
}