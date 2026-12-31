CFLAGS ?= -std=c11 -Wall -Wextra -O2
LDLIBS ?= -lncurses
OBJECTS = tetris.o

.PHONY: all clean
all: tetris

tetris: $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(OBJECTS:.o=.d)

clean:
	rm -f $(OBJECTS) $(OBJECTS:.o=.d) tetris
