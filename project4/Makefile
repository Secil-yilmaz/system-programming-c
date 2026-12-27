CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

TARGET = records
OBJS = main.o records.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp records.h
	$(CXX) $(CXXFLAGS) -c main.cpp

records.o: records.cpp records.h
	$(CXX) $(CXXFLAGS) -c records.cpp

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
