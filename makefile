##
# LinderMayer
#
# @file
# @version 0.1

CC := gcc

CFLAGS := -std=c2x -Wall -Wno-unused-function 
LDFLAGS := -L/usr/local/lib
LDLIBS := -lraylib -lm

TARGET := bin/lindenmayer
ARGS := 3 3 ./input

.PHONY: run clean

$(TARGET): lindenmayer.c | bin
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

bin:
	mkdir -p bin

run: $(TARGET)
	./$(TARGET) $(ARGS)

debug:
	$(CC) -g -O0 lindenmayer.c $< $(LDFLAGS) $(LDLIBS) -o $(TARGET)

clean:
	rm -rf bin
# end
