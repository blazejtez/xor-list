# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -std=c++11

# List of object files
OBJS = main.o Kolejka.o Lista.o Wezel.o

# Target executable
TARGET = program

# Default rule to build the target
all: $(TARGET)

# Rule to create the executable
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

# Rule for compiling main.cpp
main.o: main.cpp Lista.h Wezel.h
	$(CXX) $(CXXFLAGS) -c main.cpp -o main.o

# Rule for compiling Kolejka.cpp
Kolejka.o: Kolejka.cpp Kolejka.h Lista.h
	$(CXX) $(CXXFLAGS) -c Kolejka.cpp -o Kolejka.o

# Rule for compiling Lista.cpp
Lista.o: Lista.cpp Lista.h Wezel.h
	$(CXX) $(CXXFLAGS) -c Lista.cpp -o Lista.o

# Rule for compiling Wezel.cpp
Wezel.o: Wezel.cpp Wezel.h
	$(CXX) $(CXXFLAGS) -c Wezel.cpp -o Wezel.o

# Clean up object files and the executable
clean:
	rm -f $(OBJS) $(TARGET)
