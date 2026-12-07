CC       = gcc
CFLAGS   = -std=c17 -Wall -Wextra -Werror -g
SANFLAGS = -fsanitize=address,undefined
TARGET   = canteen
OBJS     = main.o menu.o storage.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

main.o: main.c menu.h storage.h canteen_io.h
	$(CC) $(CFLAGS) -c main.c -o main.o

menu.o: menu.c menu.h
	$(CC) $(CFLAGS) -c menu.c -o menu.o

storage.o: storage.c storage.h menu.h
	$(CC) $(CFLAGS) -c storage.c -o storage.o

# Automated unit test build with AddressSanitizer + UBSan enabled!
test: test_menu.c menu.c storage.c menu.h storage.h
	$(CC) $(CFLAGS) $(SANFLAGS) test_menu.c menu.c storage.c -o test_runner
	./test_runner

clean:
	rm -f $(OBJS) $(TARGET) test_runner test_menu_tmp.txt

.PHONY: all test clean
