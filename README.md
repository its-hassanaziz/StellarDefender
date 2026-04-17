# Stellar Defender

A 2D arcade-style space shooter built in C++ with SFML, designed to demonstrate practical Data Structures and Algorithms in a real-time game environment.

## Project Overview
Stellar Defender is a space shooter where the player controls a spaceship to survive enemy waves, collect power-ups, and climb the leaderboard. The game combines real-time mechanics with custom-built data structures for gameplay systems, persistence, and UI logic.

## Tech Stack
- Language: C++
- Graphics/Window Library: SFML
- IDE/Build: Visual Studio solution and project files included

## Core Architecture
- `GameEngine.h`: Main game loop, input handling, state management, rendering, and coordination.
- `GameSpaceShip.h`: Player movement, shooting, health, and power-up behavior.
- `GameEnemy.h`, `GameBullet.h`, `GameAddOn.h`: Dynamic entity systems for enemies, bullets, and add-ons.

## Data Structures Used
The game manually implements core DSA components (instead of depending only on STL) to match gameplay needs:

1. Singly Linked Lists
- Used for dynamic entities (bullets, enemies, add-ons).
- Efficient insertion/removal for frequently created and destroyed objects.

2. Binary Search Tree (BST)
- Leaderboard storage in sorted form (`GameBST.h`).
- Maintains high scores with traversal support for rankings.

3. Hash Table
- Player statistics and fast player lookup (`PlayerHashTable.h`).
- Uses a custom hash with chaining for collisions.

4. Queue (FIFO)
- Score buffering (`GameQueue.h`) after game-over events.
- Preserves order before persistence/processing.

5. Stack (LIFO)
- Session/event logs (`GameStack.h`).
- Shows recent events first in UI.

6. Graph + BFS
- Relationship/clustering logic (`GameGraph.h`).
- Uses adjacency lists and BFS traversal.

## Gameplay Features
- Dynamic enemy waves and different enemy behaviors.
- Multiple add-ons and power-up effects.
- Collision detection across bullets, enemies, player, and pickups.
- Persistent storage:
  - `highscores.txt`
  - `player_stats.txt`

## Build and Run
1. Open `StellarDefender.sln` in Visual Studio.
2. Select `Debug` or `Release` and target `x64`.
3. Build the solution.
4. Run the generated executable.

## Repository Structure
- `StellarDefender.cpp`: Program entry point.
- Header-based modules for gameplay systems and data structures.
- `Images/`: Game assets.
- `highscores.txt`, `player_stats.txt`: Runtime persistence files.

## Developer
Developed by Muhammad Hassan Aziz.
