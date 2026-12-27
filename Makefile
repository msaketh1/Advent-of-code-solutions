CC       = gcc
CXX      = g++
CFLAGS   = -O2
CXXFLAGS = -O2 -std=c++20

SRC  = $(wildcard 20*/*.c 20*/*.cpp)
PROG = $(patsubst %,build/%,$(basename $(SRC)))

all: $(PROG)

build/%: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -o $@ -lm

build/%: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf build

.PHONY: all clean
