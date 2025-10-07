CXX = g++
CXXFLAGS = -std=c++17 -O2 -pthread -Wall
TARGET = spsc_buffer_demo

all: $(TARGET)

$(TARGET): main.o
	$(CXX) $(CXXFLAGS) -o $(TARGET) main.o

main.o: main.cpp SpscCircularBuffer.hpp
	$(CXX) $(CXXFLAGS) -c main.cpp

clean:
	rm -f *.o $(TARGET)
