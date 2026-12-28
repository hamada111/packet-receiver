#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "ring_buffer.h"
#include "packet.h"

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