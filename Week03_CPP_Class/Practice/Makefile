CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
OBJECTS = array.o main.o rangearray.o

.PHONY: all clean
all: main

main: $(OBJECTS)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(OBJECTS:.o=.d)

clean:
	rm -f $(OBJECTS) $(OBJECTS:.o=.d) main
