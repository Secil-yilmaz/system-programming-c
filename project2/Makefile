CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

TARGET = textstat
OBJS = main.o textstat.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp textstat.h
	$(CXX) $(CXXFLAGS) -c main.cpp

textstat.o: textstat.cpp textstat.h
	$(CXX) $(CXXFLAGS) -c textstat.cpp

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
