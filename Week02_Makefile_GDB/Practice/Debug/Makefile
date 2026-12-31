CFLAGS ?= -std=c11 -Wall -Wextra -g -O0
OBJECTS = gdb1.o gdb2.o

.PHONY: all clean
all: gdb1 gdb2

gdb1: gdb1.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

gdb2: gdb2.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(OBJECTS:.o=.d)

clean:
	rm -f $(OBJECTS) $(OBJECTS:.o=.d) gdb1 gdb2
