CFLAGS ?= -std=c11 -Wall -Wextra -O2
OBJECTS = director.o film.o main.o

.PHONY: all clean
all: exefile2

exefile2: $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(OBJECTS:.o=.d)

clean:
	rm -f $(OBJECTS) $(OBJECTS:.o=.d) exefile2
