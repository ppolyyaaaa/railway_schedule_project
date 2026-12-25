CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

main: main.cpp
	g++ main.cpp -o main -Wall -Wextra -std=c++17

clean:
	del main.exe