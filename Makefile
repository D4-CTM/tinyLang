CXX      := g++
CXXFLAGS := -Isrc -I/usr/local/include
CXXSANITIZER := # -fsanitize=address -fno-omit-frame-pointer
CXXWARNS := -Wall
LDFLAGS  := -L/usr/local/lib
VERSION  := -std=c++23
LDLIBS   := 

GRAPH ?= grammar/graph.png

.PHONY: build clean graph

build:
	mkdir -p build
	$(CXX) $(VERSION) $(CXXWARNS) $(CXXFLAGS) $(CXXSANITIZER) -o build/tinyLang main.cpp src/*.cpp src/**/*.cpp $(LDFLAGS) $(LDLIBS)

graph:
	reflex --graphs-file=grammar/grammar.dot grammar/grammar.l
	rm lex.yy.cpp
	mkdir -p $(dir $(GRAPH))
	dot -Tpng -o $(GRAPH) grammar/grammar.dot.gv

clean:
	rm -rf build
