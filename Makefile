CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -g
TARGET = build/krasts
SRC = src/main.cpp

.PHONY: all run clean rebuild help
all: $(TARGET)

$(TARGET): $(SRC)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build

rebuild: clean all

help:
	@echo "make         - build krasts"
	@echo "make run     - build and run"
	@echo "make clean   - delete build/"
	@echo "make rebuild - delete build/ and build"
	@echo "make help    - prints this message"
