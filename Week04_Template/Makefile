CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
OBJECTS = main.o

.PHONY: all clean
all: a.out

a.out: $(OBJECTS)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(OBJECTS:.o=.d)

clean:
	rm -f $(OBJECTS) $(OBJECTS:.o=.d) a.out
