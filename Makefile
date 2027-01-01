# 1. CC 填 gcc.exe 的完整路径
CC = E:/mingw/bin/gcc.exe

CFLAGS = -std=c99 -Wall -Iinclude

# 2. TARGET 填最终生成的程序名
TARGET = test.exe

SRC = src/ds.c test/main.c

all: $(TARGET)

# 3. 配方行开头必须是 TAB，不是空格
$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean

rebuild:
	$(CC) $(CFLAGS) src/ds_rebuild.c test/main.c -o test/rebuild.exe
	./test/rebuild.exe
