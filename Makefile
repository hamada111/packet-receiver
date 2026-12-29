CC = gcc
# (1) いつも付けている警告のオプション2つ
CFLAGS = -Wall -Wextra
TARGET = packet_receiver
# (2) 残りの.oファイル2つ
OBJS = main.o ring_buffer.o packet.o
TEST_TARGET = test_runner
# (A) テストに必要な.oファイル3つ
TEST_OBJS = test.o ring_buffer.o packet.o

# .oをまとめて、実行ファイルを作る
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

# main.cから、main.oを作る（お手本）
main.o: main.c ring_buffer.h packet.h
	$(CC) $(CFLAGS) -c main.c

# (3) ring_buffer.oの材料と、作るコマンド
ring_buffer.o: ring_buffer.c ring_buffer.h
	$(CC) $(CFLAGS) -c ring_buffer.c

# (4) packet.oの材料と、作るコマンド
packet.o: packet.c packet.h
	$(CC) $(CFLAGS) -c packet.c

# (B) テスト用の実行ファイルの材料と、作るコマンド
$(TEST_TARGET): $(TEST_OBJS)
	$(CC) $(CFLAGS) $(TEST_OBJS) -o $(TEST_TARGET)

# (C) test.oの材料と、作るコマンド
test.o: test.c ring_buffer.h packet.h
	$(CC) $(CFLAGS) -c test.c

.PHONY: run test clean

# ビルドして実行する
run: $(TARGET)
	./$(TARGET)

# (D) テストをビルドして実行する
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# (5) ビルドでできたものを消す（実行ファイルと.o）
clean:
# (E) テスト用の.oと実行ファイルも消す
	rm -f $(OBJS) $(TARGET) $(TEST_OBJS) $(TEST_TARGET)
