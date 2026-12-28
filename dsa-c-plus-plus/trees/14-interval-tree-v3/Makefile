# Builds, runs and tests this project with the system C++ compiler. No libraries are used.
#
#   make run     compile and run the demo (src/demo.cpp)
#   make test    compile and run the tests, then check that the demo still prints exactly
#                tests/expected-output.txt (every number the docs quote comes from there)
#   make clean   remove build/
#
# -O0 keeps every function call a real call, so the recursion the recursive projects describe
# (and the stack overflow they show) is what the code says, not what an optimiser made of it.
# `ulimit -s 8192` runs the programs with the usual 8 MB call stack: some versions of make (the
# one macOS ships, for example) raise the limit for everything they run, and a recursion that
# should overflow would then quietly succeed.
CXX      ?= c++
CXXFLAGS ?= -std=c++20 -Wall -Wextra -Wpedantic -Werror -O0 -g
LIB     := $(filter-out src/demo.cpp, $(wildcard src/*.cpp))
HEADERS := $(wildcard src/*.hpp) $(wildcard tests/*.hpp)

.PHONY: all run test clean
all: build/demo build/tests

build/demo: src/demo.cpp $(LIB) $(HEADERS) | build
	$(CXX) $(CXXFLAGS) -Isrc -o $@ src/demo.cpp $(LIB)

build/tests: $(wildcard tests/*.cpp) $(LIB) $(HEADERS) | build
	$(CXX) $(CXXFLAGS) -Isrc -Itests -o $@ $(wildcard tests/*.cpp) $(LIB)

build:
	mkdir -p build

run: build/demo
	@ulimit -s 8192 && ./build/demo

test: build/tests build/demo
	@ulimit -s 8192 && ./build/tests
	@ulimit -s 8192 && ./build/demo | diff -u tests/expected-output.txt - \
		&& echo "demo output matches tests/expected-output.txt"

clean:
	rm -rf build
