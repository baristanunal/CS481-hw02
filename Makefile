CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O3
LDFLAGS =

SRCS = pattern_matching.cpp suffix_tree.cpp suffix_array.cpp
OBJS = $(SRCS:.cpp=.o)
DEPS = $(SRCS:.cpp=.d)
EXEC = pattern_matching

.PHONY: all clean

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CXX) $(LDFLAGS) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	$(RM) $(OBJS) $(DEPS) $(EXEC)

-include $(DEPS)