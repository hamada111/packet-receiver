#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define RB_SIZE 16
#define PACKET_OVERHEAD 3U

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

bool packet_check(const uint8_t *pkt, size_t size)
{
    if (pkt == NULL) { return false; }
    if (size < PACKET_OVERHEAD ) { return false; }
    if (size != pkt[1] + PACKET_OVERHEAD) { return false; }

    uint8_t calc_sum = 0;
    for (size_t i = 1; i < size - 1; i++) {
        calc_sum += pkt[i];
    }

    return calc_sum == pkt[size - 1];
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

    const uint8_t p1[] = {0xAA, 0x03, 0x10, 0x20, 0x30, 0x63};
    const uint8_t p2[] = {0xAA, 0x02, 0xFF, 0x10, 0x11};
    const uint8_t p3[] = {0xAA, 0x03, 0x10, 0x20, 0x30, 0x64};
    const uint8_t p4[] = {0xAA, 0x05, 0x10, 0x20, 0x30, 0x63};
    const uint8_t p5[] = {0xAA, 0x00, 0x00};

    printf("1: %d (1) 正常\n", packet_check(p1, sizeof(p1)));
    printf("2: %d (1) 合計が255を超える\n", packet_check(p2, sizeof(p2)));
    printf("3: %d (0) SUMが違う\n", packet_check(p3, sizeof(p3)));
    printf("4: %d (0) LENが大きすぎる\n", packet_check(p4, sizeof(p4)));
    printf("5: %d (1) DATAなし\n", packet_check(p5, sizeof(p5)));
    printf("6: %d (0) 短すぎる\n", packet_check(p1, 1));
    printf("7: %d (0) NULL\n", packet_check(NULL, 0));
    return 0;
}