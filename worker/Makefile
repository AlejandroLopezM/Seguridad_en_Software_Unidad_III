CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O0 -g -fno-stack-protector
LDFLAGS  ?= -no-pie
LDLIBS   := -lcurl
FUENTES  := $(wildcard src/*.cpp)

robot: $(FUENTES) src/comun.h
	$(CXX) $(CXXFLAGS) $(FUENTES) -o $@ $(LDFLAGS) $(LDLIBS)

clean:
	rm -f robot

.PHONY: clean
