#include <stdint.h>
#include <stddef.h>
#include "packet.h"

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