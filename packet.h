#ifndef PACKET_H
#define PACKET_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define PACKET_HEADER 0xAAU
#define PACKET_OVERHEAD 3U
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

bool packet_check(const uint8_t *pkt, size_t size);
bool packet_rx_feed(PacketRx *rx, uint8_t byte);

#endif