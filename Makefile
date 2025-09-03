CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -pthread

SRC = src/main.cpp src/server.cpp
INC = src/server.h
BIN = server

all: $(BIN)

$(BIN): $(SRC) $(INC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(BIN)

run: $(BIN)
	./$(BIN) 8080 www 4

clean:
	rm -f $(BIN)

.PHONY: all run clean
