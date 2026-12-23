CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

TARGET = studentgradecalculator
SOURCES = main.cpp person.cpp studentprocessor.cpp
HEADERS = person.h studentprocessor.h

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) benchmark containerbenchmark performance

.PHONY: all clean