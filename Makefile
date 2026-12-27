CXX = g++
CXXFLAGS = -O2 -std=c++17 -Wall -Wextra

all: tp2

tp2: tp2.cpp
	$(CXX) $(CXXFLAGS) tp2.cpp -o tp2

clean:
	rm -f tp2 tp2.exe
