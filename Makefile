# CMake kullanmak istemeyenler için basit Makefile.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET = library
SOURCES = src/main.cpp src/Book.cpp src/Member.cpp src/Library.cpp

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET)

.PHONY: clean
