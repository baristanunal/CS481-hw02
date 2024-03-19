CXX = g++
CXXFLAGS = -std=c++11 -Wall

SRC = pattern_matching.cpp
OBJ = $(SRC:.cpp=.o)
EXEC = pm

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(EXEC) $(OBJ)
