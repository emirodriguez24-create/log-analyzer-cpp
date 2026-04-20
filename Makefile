CXX = g++
CXXFLAGS = -Iinclude

SRC = src/main.cc src/Arreglo.cc
OUT = programa

all:
	$(CXX) $(SRC) $(CXXFLAGS) -o $(OUT)