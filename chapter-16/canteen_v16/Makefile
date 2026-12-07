CC      = gcc
CFLAGS  = -std=c17 -Wall -Wextra -Werror -g
TARGET  = canteen
OBJS    = main.o menu.o storage.o

all: $(TARGET)

# Stage 2: Link all object files into the final executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

# Stage 1: Separate compilation rules (with header dependencies!)
main.o: main.c menu.h storage.h canteen_io.h
	$(CC) $(CFLAGS) -c main.c -o main.o

menu.o: menu.c menu.h
	$(CC) $(CFLAGS) -c menu.c -o menu.o

storage.o: storage.c storage.h menu.h
	$(CC) $(CFLAGS) -c storage.c -o storage.o

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
