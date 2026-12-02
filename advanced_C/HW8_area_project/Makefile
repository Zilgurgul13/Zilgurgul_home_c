CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -O2 -finput-charset=UTF-8 -fexec-charset=UTF-8
LDLIBS = -lm

OBJECTS = main.o functions.o numeric.o tests.o

ifeq ($(OS),Windows_NT)
  TARGET = area.exe
  CLEAN_COMMAND = del /Q $(TARGET) $(OBJECTS)
else
  TARGET = area
  CLEAN_COMMAND = rm -f $(TARGET) $(OBJECTS)
endif

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(OBJECTS) $(LDLIBS)

main.o: main.c functions.h numeric.h tests.h
	$(CC) $(CFLAGS) -c main.c -o $@

functions.o: functions.c functions.h
	$(CC) $(CFLAGS) -c functions.c -o $@

numeric.o: numeric.c numeric.h
	$(CC) $(CFLAGS) -c numeric.c -o $@

tests.o: tests.c tests.h numeric.h
	$(CC) $(CFLAGS) -c tests.c -o $@

clean:
	-$(CLEAN_COMMAND)
