CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

TARGET = project1
OBJS = main.o analyzer.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp analyzer.h
	$(CXX) $(CXXFLAGS) -c main.cpp

analyzer.o: analyzer.cpp analyzer.h
	$(CXX) $(CXXFLAGS) -c analyzer.cpp

clean:
	rm -f $(OBJS) $(TARGET)