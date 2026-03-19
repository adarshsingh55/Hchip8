CXX = g++
CXXFLAGS = -std=c++17 -Wall

SRC = src/main.cpp src/chip8.cpp
EXAMPLE=./example/CUBE8.ch8
TARGET = chip8

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET) ./$(EXAMPLE)

clean:
	rm -f $(TARGET)