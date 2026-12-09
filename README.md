# Pokémon Team and Battle Manager — Build Checkpoint

## Build and run

```bash
g++ -std=c++17 -Wall -Wextra -pedantic pokemon_manager.cpp -o pokemon_manager
./pokemon_manager --demo
./pokemon_manager --test
./pokemon_manager
```

## Completed work

- Added a Pokémon database with a custom chained hash table for name lookup.
- Added a linked-list team manager with add, remove, search, and display operations.
- Added a stack that records team and battle actions and supports undo.
- Added a queue to rotate turn order during battles.
- Added a type-advantage graph for Water/Fire, Fire/Grass, Grass/Water, and Electric/Water.
- Added an evolution tree for Charmander → Charmeleon → Charizard.
- Added a working turn-based battle simulation with damage and type effectiveness.
- Added automated assertions for database lookup, duplicate prevention, team removal, and type advantages.

## Remaining work

- Expand the Pokémon database and type chart.
- Add persistent save/load support.
- Improve battle rules with user-selected moves, more rounds, and fainting messages.
- Add a richer search-by-type command and a graphical interface if desired.

## Known issues

- The checkpoint uses a small built-in dataset.
- Team Pokémon are limited to names in that dataset.
- Battle health is local to each battle and does not permanently update team statistics.

## Sample test evidence

`./pokemon_manager --test` prints:

```text
Pikachu removed.
All tests passed.
```

`./pokemon_manager --demo` demonstrates adding three Pokémon, displaying the linked-list team, searching the hash table, running a queued battle, printing the evolution tree, and undoing the latest action.
