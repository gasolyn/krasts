CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -g
TARGET = build/krasts

SRC = $(wildcard src/*.cpp)
HDR = $(wildcard src/*.h)

WM = river-window-management-v1
BIND = river-xkb-bindings-v1

.PHONY: all run clean rebuild help
all: $(TARGET)

build/%-client-protocol.h: protocols/%.xml
	mkdir -p build
	wayland-scanner client-header $< $@

build/%-client-protocol.c: protocols/%.xml
	mkdir -p build
	wayland-scanner private-code $< $@

build/%-client-protocol.o: build/%-client-protocol.c
	gcc -c $< -o $@


$(TARGET): $(SRC) $(HDR) build/$(WM)-client-protocol.h build/$(WM)-client-protocol.o build/$(BIND)-client-protocol.h build/$(BIND)-client-protocol.o
	mkdir -p build
	$(CXX) $(CXXFLAGS) -Ibuild $(SRC) build/$(WM)-client-protocol.o  build/$(BIND)-client-protocol.o -o $(TARGET) $(shell pkg-config  --cflags --libs wayland-client)

run: $(TARGET)
	river -c ./$(TARGET)


clean:
	rm -rf build

rebuild: clean all

help:
	@echo "make         - build krasts"
	@echo "make run     - build and run inside River"
	@echo "make clean   - delete build/"
	@echo "make rebuild - delete build/ and build"
	@echo "make help    - prints this message"
