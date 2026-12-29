CC = gcc
CFLAGS = -Wall -Wextra
TARGET = packet_receiver
OBJS = main.o ring_buffer.o packet.o
TEST_TARGET = test_runner
TEST_OBJS = test.o ring_buffer.o packet.o

# .oをまとめて、実行ファイルを作る
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

# .cごとに.oを作る
main.o: main.c ring_buffer.h packet.h
	$(CC) $(CFLAGS) -c main.c

ring_buffer.o: ring_buffer.c ring_buffer.h
	$(CC) $(CFLAGS) -c ring_buffer.c

packet.o: packet.c packet.h
	$(CC) $(CFLAGS) -c packet.c

# テスト用の実行ファイルを作る
$(TEST_TARGET): $(TEST_OBJS)
	$(CC) $(CFLAGS) $(TEST_OBJS) -o $(TEST_TARGET)

test.o: test.c ring_buffer.h packet.h
	$(CC) $(CFLAGS) -c test.c

.PHONY: run test clean

# ビルドして実行する
run: $(TARGET)
	./$(TARGET)

# テストをビルドして実行する
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# ビルドでできたものを消す（実行ファイルと.o）
clean:
	rm -f $(OBJS) $(TARGET) $(TEST_OBJS) $(TEST_TARGET)
