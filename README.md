# Pokémon Team and Battle Manager

## Project description

The Pokémon Team and Battle Manager helps players organize a team, search Pokémon information, view evolution paths, check type advantages, and simulate a short battle.

This project is written in C++17 and implements the data structures from the project proposal in meaningful roles.

## Data structures used

- **Linked list:** stores the Pokémon currently on the player's team.
- **Stack:** stores recent actions so the latest action can be undone.
- **Queue:** controls the alternating battle turn order.
- **Custom hash table:** quickly searches the built-in Pokémon database by name.
- **Tree:** stores the evolution path Charmander → Charmeleon → Charizard.
- **Graph:** stores type advantages such as Water → Fire and Electric → Water.

## Features

- Add Pokémon to a team
- Remove Pokémon from a team
- Display the current team
- Search Pokémon by name
- Display Pokémon statistics
- Simulate a three-round battle
- Apply type advantages during battles
- Display an evolution tree
- Undo the most recent team or battle action
- Run automated tests

## Build instructions

You need a C++17 compiler and `make`.

```bash
make
```

The same build command without Make is:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic pokemon_manager.cpp -o pokemon_manager
```

## Run the program

Interactive menu:

```bash
./pokemon_manager
```

Automated tests:

```bash
make test
```

Demonstration of the main features:

```bash
make demo
```

## Interactive menu

```text
1 Add
2 Remove
3 Show team
4 Search
5 Battle
6 Evolutions
7 Undo
0 Exit
```

The built-in database contains:

```text
Pikachu, Charmander, Squirtle, Bulbasaur, Charmeleon, Charizard
```

## Sample test output

```text
That Pokémon is already on the team.
Pikachu removed.
All tests passed.
```

The tests verify database lookup, missing-Pokémon lookup, duplicate prevention, team insertion, team removal, and the type-advantage graph.

## Sample demonstration output

```text
Your team (3):
Charmander (Fire) HP=95 ATK=52 DEF=43
Squirtle (Water) HP=100 ATK=48 DEF=65
Pikachu (Electric) HP=100 ATK=55 DEF=40

Search result: Pikachu (Electric) HP=100 ATK=55 DEF=40

Battle: Pikachu vs Squirtle
Round 1: Pikachu deals 35 damage to Squirtle.
Round 2: Squirtle deals 28 damage to Pikachu.
Round 3: Pikachu deals 35 damage to Squirtle.
Result: Pikachu has the advantage

Evolution tree:
- Charmander
  - Charmeleon
    - Charizard
Undo: Battle: Pikachu vs Squirtle
```

## Completed work

- Implemented all six planned data structures.
- Added a working team manager.
- Added Pokémon search and statistics display.
- Added battle turns, damage calculations, and type advantages.
- Added an evolution tree.
- Added action history and undo.
- Added interactive mode, demo mode, and automated tests.
- Verified the project builds with C++17 and passes its tests.

## Remaining work

- Expand the Pokémon database.
- Add more complete type matchups.
- Add persistent save/load support.
- Add user-created Pokémon and custom moves.
- Add more battle rounds and detailed battle health tracking.

## Known limitations

- The current database contains six Pokémon.
- Battles last a maximum of three rounds.
- Battle health resets when a new battle begins.
- The program is currently terminal-based.

## Sources and collaboration

This project is based on the course project proposal and class material about lists, stacks, queues, hash tables, trees, and graphs. No outside code was used.
