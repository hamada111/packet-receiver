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

#define PACKET_HEADER 0xAAU
#define PACKET_MAX (255U + PACKET_OVERHEAD)   /* LENが最大のときの全体のバイト数 */

/* 今、何を待っているか */
typedef enum {
    RX_WAIT_HEADER,         /* 先頭の0xAA待ち */
    RX_WAIT_LEN,            /* LEN待ち */
    RX_WAIT_BODY            /* DATAとSUM待ち */
} RxState;

typedef struct {
    RxState state;
    uint8_t buf[PACKET_MAX];    /* 組み立て中のパケット */
    size_t pos;                 /* 次に書く位置（＝ためたバイト数） */
} PacketRx;

/* 1バイト受け取る。正しいパケットが完成したときだけ true */
bool packet_rx_feed(PacketRx *rx, uint8_t byte)
{
    if (rx == NULL) { return false; }

    switch (rx->state) {
    case RX_WAIT_HEADER:
        /* (1) byteがPACKET_HEADERなら、bufの先頭に入れてposを1にし、LEN待ちへ。
               違えば何もしない */
        if (byte == PACKET_HEADER) {
            rx->buf[0] = byte;
            rx->pos = 1;
            rx->state = RX_WAIT_LEN;
        }
        break;

    case RX_WAIT_LEN:
        /* (2) byteをbufに入れてposを進め、DATAとSUM待ちへ */
        rx->buf[rx->pos] = byte;
        rx->pos++;
        rx->state = RX_WAIT_BODY;
        break;

    case RX_WAIT_BODY:
        /* (3) byteをbufに入れてposを進める */
        rx->buf[rx->pos] = byte;
        rx->pos++;
        /* (4) 全部そろったら、先頭待ちに戻して、packet_checkの結果を返す */
        if (rx->buf[1] == rx->pos - PACKET_OVERHEAD) {
            rx->state = RX_WAIT_HEADER;

            return packet_check(rx->buf, rx->pos);
        }
        break;
    }
    return false;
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

    const uint8_t stream[] = {
        0x00, 0x55,                             /* ゴミ */
        0xAA, 0x03, 0x10, 0x20, 0x30, 0x63,     /* 正常 LEN=3 */
        0xAA, 0x03, 0x10, 0x20, 0x30, 0x64,     /* SUMが違う */
        0xAA, 0x02, 0xFF, 0x10, 0x11,           /* 正常 LEN=2 */
        0xAA, 0x00, 0x00,                       /* 正常 LEN=0 */
        0xAA, 0x01, 0xAA, 0xAB                  /* 正常 LEN=1、DATAが0xAA */
    };
    PacketRx rx = {0};
    int received = 0;

    for (size_t i = 0; i < sizeof(stream); i++) {
        uint8_t byte = 0;
        rb_push(&rb, stream[i]);
        if (rb_pop(&rb, &byte) && packet_rx_feed(&rx, byte)) {
            received++;
            printf("受信: LEN=%u\n", rx.buf[1]);
        }
    }
    printf("received=%d (4)\n", received);
    return 0;
}