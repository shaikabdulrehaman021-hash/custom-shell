CXX = g++
CXXFLAGS = -Wall -std=c++17
TARGET = myshell

all: $(TARGET)

$(TARGET): src/main.cpp
	$(CXX) $(CXXFLAGS) src/main.cpp -o $(TARGET)

clean:
	rm -f $(TARGET)
