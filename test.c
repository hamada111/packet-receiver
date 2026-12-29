#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "ring_buffer.h"
#include "packet.h"

static int total = 0;       /* 調べた件数 */
static int failed = 0;      /* 失敗した件数 */

/* condが正しければOK。違えば、ファイル名、行番号、式を表示する */
#define CHECK(cond)                                             \
    do {                                                        \
        total++;                                                \
        if (!(cond)) {                                          \
            failed++;                                           \
            printf("NG: %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        }                                                       \
    } while (0)

static void test_ring_buffer(void)
{
    RingBuf rb = {0};
    uint8_t d = 0;

    /* お手本：最初は空なので、読み出しは失敗する */
    CHECK(rb_pop(&rb, &d) == false);

    /* お手本：RB_SIZE個までは書き込める */
    for (uint8_t i = 1; i <= RB_SIZE; i++) {
        CHECK(rb_push(&rb, i) == true);
    }

    /* (1) 満杯なので、もう1個書き込むと失敗する */
    CHECK(rb_push(&rb, 17) == false);

    /* 入れた順に読み出せる */
    for (uint8_t i = 1; i <= RB_SIZE; i++) {
        /* (2) 読み出しが成功すること、dがiと同じことを、CHECK 2つで調べる */
        CHECK(rb_pop(&rb, &d) == true);
        CHECK(d == i);
    }

    /* (3) 全部読み出したので、もう1回読み出すと失敗する */
    CHECK(rb_pop(&rb, &d) == false);
}

static void test_packet_check(void)
{
    const uint8_t p1[] = {0xAA, 0x03, 0x10, 0x20, 0x30, 0x63};  /* 正常 */
    const uint8_t p2[] = {0xAA, 0x02, 0xFF, 0x10, 0x11};        /* 正常、合計が255を超える */
    const uint8_t p3[] = {0xAA, 0x03, 0x10, 0x20, 0x30, 0x64};  /* SUMが違う */
    const uint8_t p4[] = {0xAA, 0x05, 0x10, 0x20, 0x30, 0x63};  /* LENが大きすぎる */
    const uint8_t p5[] = {0xAA, 0x00, 0x00};                    /* 正常、DATAなし */

    /* お手本 */
    CHECK(packet_check(p1, sizeof(p1)) == true);

    /* (4) p2からp5までと、短すぎる場合（p1でsizeが1）、NULLの場合の6つ */
    CHECK(packet_check(p2, sizeof(p2)) == true);
    CHECK(packet_check(p3, sizeof(p3)) == false);
    CHECK(packet_check(p4, sizeof(p4)) == false);
    CHECK(packet_check(p5, sizeof(p5)) == true);

    CHECK(packet_check(p1, 1) == false);
    CHECK(packet_check(NULL, 0) == false);

}

static void test_packet_rx_feed(void)
{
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
        if (packet_rx_feed(&rx, stream[i])) {
            received++;
        }
    }

    /* (5) 正しいパケットの数だけ受信できている */
    CHECK(received == 4);
}

int main(void)
{
    test_ring_buffer();
    test_packet_check();
    test_packet_rx_feed();

    printf("%d件中 %d件 失敗\n", total, failed);

    /* (6) 失敗が0件なら0、1件でもあれば1を返すように直す */
    return failed == 0 ? 0 : 1;
}
