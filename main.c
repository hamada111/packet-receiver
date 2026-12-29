#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "ring_buffer.h"
#include "packet.h"

int main(void)
{
    RingBuf rb = {0};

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
            printf("受信: LEN=%u DATA=", rx.buf[1]);
            for (size_t j = 0; j < rx.buf[1]; j++) {
                printf("%02X ", rx.buf[j + 2]);
            }
            printf("\n");
        }
    }
    printf("received=%d\n", received);
    return 0;
}