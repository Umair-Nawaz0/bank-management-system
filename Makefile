CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = bank_management_system
SRC = src/bank_management_system.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o

.PHONY: all run clean
