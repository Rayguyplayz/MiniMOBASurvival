# MiniMOBASurvival
Unreal Engine program

# MiniMOBA Survival

An endless survival game inspired by the MOBA genre, developed in Unreal Engine 5 using C++ and Blueprints.

## Project Overview

MiniMOBA Survival combines MOBA-style champion controls,
ability-based combat, and character progression with an
endless wave-based survival experience.

Players control a champion, fight incoming waves of monsters,
gain experience, level up, and improve their combat statistics
while surviving increasingly challenging encounters.

The project focuses on gameplay programming, combat system
design, modular architecture, and game balancing.

## Gameplay Features

- MOBA-style click-to-move controls
- Target-based automatic attacks
- Four champion abilities
- Enhanced basic attacks with attack timer reset
- Randomized monster spawning
- Endless wave-based survival
- Health and mana management
- Experience and character leveling
- Character attribute progression
- Ability cooldowns and resource costs
- Navigation-based enemy movement
- Real-time gameplay HUD

## Controls

| Input | Action |
| --- | --- |
| Right Mouse Button | Move / Select Attack Target |
| S | Stop Movement |
| Q | Power Strike |
| W | Second Wind |
| E | Phase Step |
| R | Starfall |

## Technical Design

The project uses C++ for core gameplay logic and Unreal Engine
Blueprints for gameplay configuration, visual integration,
and level design.

### Core Gameplay Systems

- Character attribute management
- Combat and damage calculation
- Ability execution and cooldown management
- Basic attack timing and attack resets
- Enemy spawning and wave management
- Experience and level progression
- AI navigation
- Gameplay interface

### Modular Architecture

The survival gameplay systems are organized into a separate
MiniSurvival C++ plugin to improve maintainability,
extensibility, and separation of gameplay logic.

## Technologies

- Unreal Engine 5.9
- C++
- Unreal Engine Blueprints
- Visual Studio 2022
- Unreal Engine Navigation System
- GitHub

## Project Structure

    MiniMOBASurvival/
    ├── Config/
    ├── Content/
    ├── Plugins/
    │   └── MiniSurvival/
    │       ├── Source/
    │       └── MiniSurvival.uplugin
    ├── Source/
    ├── MiniMOBA.uproject
    ├── .gitignore
    └── README.md

## Installation

1. Download or clone this repository.
2. Install Unreal Engine 5.9.
3. Install Visual Studio 2022 with C++ game development tools.
4. Open MiniMOBA.uproject.
5. Rebuild the required C++ modules when prompted.
6. Open the Lvl_TopDown level.
7. Allow navigation generation to complete.
8. Press Play to start the game.

## Development Roadmap

- [x] Core gameplay framework
- [x] Champion movement and targeting
- [x] Character attribute system
- [x] Survival gameplay plugin
- [x] Wave-based monster spawning
- [x] Initial champion ability system
- [x] GitHub download and rebuild test
- [ ] Combat animations and visual effects
- [ ] Additional enemy types
- [ ] Additional playable champions
- [ ] Advanced character progression
- [ ] Gameplay balance and difficulty scaling
- [ ] Improved environment and user interface
- [ ] Packaged Windows release

## Project Status

Current Version: v0.2 — Early Prototype

This project is under active development. Gameplay mechanics,
visuals, and balance are subject to change.

## Developer

Raymond Zhu

Computer Engineering — Florida International University

Areas of interest: Technical Game Design, Gameplay Programming,
Combat Systems, and Game Balancing.
