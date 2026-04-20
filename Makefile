CXX = g++
SDK = $(shell xcrun --show-sdk-path)
CXXFLAGS = -std=c++17 -Wall -O2 -Iinclude \
  -I$(SDK)/usr/include/c++/v1 \
  -isysroot $(SDK)

all: main benchmark

main: src/main.cpp src/kvstore.cpp
	$(CXX) $(CXXFLAGS) -o main src/main.cpp src/kvstore.cpp

benchmark: benchmark/bench.cpp src/kvstore.cpp
	$(CXX) $(CXXFLAGS) -o benchmark_runner benchmark/bench.cpp src/kvstore.cpp

clean:
	rm -f main benchmark_runner *.o