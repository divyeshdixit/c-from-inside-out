CC       = gcc
WARN     = -std=c17 -Wall -Wextra -Werror
DBGFLAGS = $(WARN) -g
SANFLAGS = $(DBGFLAGS) -fsanitize=address,undefined
RELFLAGS = $(WARN) -O2

TARGET   = canteen
OBJS     = main.o menu.o billing.o storage.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(DBGFLAGS) $(OBJS) -o $(TARGET)

main.o: main.c menu.h billing.h storage.h canteen_io.h
	$(CC) $(DBGFLAGS) -c main.c -o main.o

menu.o: menu.c menu.h
	$(CC) $(DBGFLAGS) -c menu.c -o menu.o

billing.o: billing.c billing.h
	$(CC) $(DBGFLAGS) -c billing.c -o billing.o

storage.o: storage.c storage.h menu.h
	$(CC) $(DBGFLAGS) -c storage.c -o storage.o

test: test_suite.c menu.c billing.c storage.c menu.h billing.h storage.h
	$(CC) $(SANFLAGS) test_suite.c menu.c billing.c storage.c -o test_runner
	./test_runner

release: main.c menu.c billing.c storage.c menu.h billing.h storage.h canteen_io.h
	$(CC) $(RELFLAGS) main.c menu.c billing.c storage.c -o $(TARGET)_release

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET)_release test_runner test_menu_tmp.txt

.PHONY: all test release clean
