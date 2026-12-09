CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

all: pokemon_manager

pokemon_manager: pokemon_manager.cpp
	$(CXX) $(CXXFLAGS) pokemon_manager.cpp -o pokemon_manager

test: pokemon_manager
	./pokemon_manager --test

demo: pokemon_manager
	./pokemon_manager --demo

clean:
	rm -f pokemon_manager
