CXX = g++
CXXFLAGS = -std=c++17 -O2
OPENCV = `pkg-config --cflags --libs opencv4`

all: Principal.cpp
	$(CXX) $(CXXFLAGS) Principal.cpp -o programa $(OPENCV)

clean:
	rm -f programa salida_*.png
