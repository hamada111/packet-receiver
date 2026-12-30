# packet-receiver

![test](https://github.com/hamada111/packet-receiver/actions/workflows/test.yml/badge.svg)

1バイトずつ届くデータに対してチェックサムで確認し、壊れたものを捨てて正しいものだけを取り出すC言語のライブラリです。

## 特徴

- 動的メモリ確保(malloc)を使わないので、使うメモリの量が最初から決まっている
- 使うのはC99の標準ヘッダーだけなので、OSや特定のマイコンに依存しない
- 壊れたパケットを受け取っても止まらず、捨てて次の受信を続ける

## パケットの形式

```
[0xAA] [LEN] [DATA × LEN個] [SUM]
```

| 項目 | バイト数 | 内容 |
|---|---|---|
| `0xAA` | 1 | 先頭の目印 |
| `LEN` | 1 | `DATA`のバイト数（0〜255） |
| `DATA` | `LEN` | データ本体 |
| `SUM` | 1 | `LEN`と全`DATA`の合計の下位8ビット |

## ビルドと実行

`gcc`と`make`が必要です。

```
make        # ビルド
make run    # サンプルを実行
make test   # テストを実行
make clean  # 生成したファイルを削除
```

`make run`の実行結果：

```
受信: LEN=3 DATA=10 20 30 
受信: LEN=2 DATA=FF 10 
受信: LEN=0 DATA=
受信: LEN=1 DATA=AA 
received=4
```

## 使い方

```c
#include "ring_buffer.h"
#include "packet.h"

RingBuf rb = {0};
PacketRx rx = {0};

/* 1バイト受信するたびに呼ぶ */
void on_receive(uint8_t data)
{
    rb_push(&rb, data);
}

/* たまったデータを処理する */
void process(void)
{
    uint8_t byte;

    while (rb_pop(&rb, &byte)) {
        if (packet_rx_feed(&rx, byte)) {
            /* rx.buf[1]がLEN、rx.buf[2]からがDATA */
        }
    }
}
```

## ファイル構成

| ファイル | 役割 |
|---|---|
| `ring_buffer.h` / `ring_buffer.c` | 受信したバイトをためるリングバッファ |
| `packet.h` / `packet.c` | パケットの組み立てとチェックサムの確認 |
| `main.c` | 使い方のサンプル |
| `test.c` | 自動テスト |

## 設計で考えたこと

- パケット処理をリングバッファに依存させない構造にし、保守性を向上。リングバッファを修正したとしても、パケット処理に影響がでないようにした。
- 受信処理は1バイトごとに呼び出されるため、どこまで受信したかを状態(先頭待ち、LEN待ち、DATAとSUM待ち)として覚えている。

## 制限

- 排他制御はしていません。割り込みとメイン処理から同時に使う場合は、呼び出し側で保護してください。
- `LEN`が壊れて実際より大きい値になると、後ろに続くパケットを巻き込んで捨てることがあります。

## ライセンス

MIT License
