CC ?= gcc
CPPFLAGS ?= -I.
CFLAGS ?= -std=c11 -Wall -Wextra -pedantic

TARGET := page
SRC := \
	main.c \
	FIFO/fifo.c \
	LRU/lru.c \
	MIN/min.c \
	utils/utils.c
OBJ := $(SRC:.c=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET) *.o FIFO/*.o LRU/*.o MIN/*.o utils/*.o
