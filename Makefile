all: calculator

calculator: main.cpp
	g++ -std=c++17 -o calculator main.cpp

clean:
	rm -f calculator
