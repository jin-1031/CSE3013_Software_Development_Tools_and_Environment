CFLAGS ?= -std=c11 -Wall -Wextra -O2
OBJECTS = Output.o String_Manipulation.o main.o

.PHONY: all clean
all: main

main: $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(OBJECTS:.o=.d)

clean:
	rm -f $(OBJECTS) $(OBJECTS:.o=.d) main
