CC = gcc
CFLAGS = -Wall -Wextra -O2 -fstack-protector-strong -D_FORTIFY_SOURCE=2 -fPIE -Isrc
LDFLAGS = -pie -ldl

SRCS = src/main.c src/utils/safe_string.c src/utils/cli.c
OBJS = $(SRCS:.c=.o)
TARGET = nomenclature

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
