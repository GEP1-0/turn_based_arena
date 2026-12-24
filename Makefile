CXX := /usr/bin/g++
CXXFLAGS := -std=c++26 -I. -Iinput_validation -pedantic-errors -Wall -Wextra \
            -Weffc++ -Wconversion -Wsign-conversion -Werror -Wshadow
SOURCES := $(wildcard *.cpp random/*.cpp input_validation/*.cpp character/*.cpp combat/*.cpp)

.PHONY: debug release clean  

debug:
	mkdir -p build/debug
	$(CXX) $(CXXFLAGS) -ggdb -O0 -D_GLIBCXX_ASSERTIONS $(SOURCES) -o build/debug/turn_based_arena

release:
	mkdir -p build/release
	$(CXX) $(CXXFLAGS) -O2 -DNDEBUG $(SOURCES) -o build/release/turn_based_arena

clean:
	rm -rf build
