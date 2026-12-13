CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
TARGET = railway_schedule.exe

all: $(TARGET)

$(TARGET): main.cpp
 $(CXX) $(CXXFLAGS) main.cpp -o $(TARGET)

clean:
 rm -f $(TARGET)