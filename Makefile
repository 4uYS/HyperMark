# HyperMark - Linux/Mac 编译脚本
# 使用方法：make

CC = gcc
CFLAGS = -O2 -Wall -std=c99
LDFLAGS = -lm

TARGET = hypermark
SRCDIR = src
SRCS = $(SRCDIR)/main.c $(SRCDIR)/hypermark.c
OBJS = $(SRCS:.c=.o)

.PHONY: all clean install test

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo ""
	@echo "✓ 编译成功！"
	@echo "  可执行文件：$(TARGET)"
	@echo ""

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)
	@echo "✓ 已清理"

install: $(TARGET)
	cp $(TARGET) /usr/local/bin/
	@echo "✓ 已安装到 /usr/local/bin/$(TARGET)"

test: $(TARGET)
	@echo "运行测试..."
	./$(TARGET) --version
	@echo ""
	@echo "测试示例文件..."
	./$(TARGET) examples/basic.md -o test_output.html
	@echo "✓ 测试完成，输出：test_output.html"
