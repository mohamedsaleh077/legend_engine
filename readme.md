# Legend Engine
A lightweight Engine made using [C](https://en.wikipedia.org/wiki/C_(programming_language)) and [SDL3](https://wiki.libsdl.org/SDL3/FrontPage). This Engine made for [RPG Games](https://en.wikipedia.org/wiki/Role-playing_game) and [Action Adventure](https://en.wikipedia.org/wiki/Action-adventure_game) later with [Tile Map style](https://en.wikipedia.org/wiki/Tile-based_video_game) and [Turn based fights](https://en.wikipedia.org/wiki/Turn-based_role-playing_game). This Game  Engine inspired by **Nintendo's Classic Library** like [The Legend of Zelda](https://en.wikipedia.org/wiki/The_Legend_of_Zelda), [Pokemon](https://en.wikipedia.org/wiki/Pok%C3%A9mon) and [Final Fantsy I](https://en.wikipedia.org/wiki/Pok%C3%A9mon)

This Engine Relay on Data-Driven Approche, the engine is a binary files to read the assets, but the info of the game wont be just json, this json will be parsed into a "format". this way will make the loading quick and might be hard for modding, unless you know how the parser is working :)

**To learn more about the Engine you can read the [Documentation](./docs/readme.md)**

Do not forget to join our discord server! https://discord.gg/gXJZXGCbX

This engine is made for educational purposes, But I want to make it easy to build a game on small and week devices or even microcontrollers and old consoles, also support scripting using lua instead of writing the game in C!

## Components
- **Game Engine (ALPHA)**: the core of the game.
- **Game Editor (not yet)**: design the game and assits.
- **Parser (not yet)**: convert *JSON* files from the **Game Editor** into *binary files* that **Game Engine** can read. 

## TODO
- [ ] Fix naming and files structures
- [ ] Save changes in map
- [ ] Use a save file parser instead of loading a raw struct from and into the memory, or even just cancel the padding
- [ ] Load the large sound files based on priority and load them as chunks from the disk instead of loading all of them into the memory
- [ ] complete the fighting logic
- [ ] fix race conditions with dialogs, when you render a dialog you need to call it again in the main loop or make a listener to wait until its done rendering which make it painful in development
- [ ] getting red of MAGIC VALUES everywhere
- [ ] completing documentation and providing an API that allows you to make a game without any need to work around with a good abstractions to speed up the development
- [ ] adding lua scripting support
- [ ] using hashmap instead of relaying on the index number of arrays
- [ ] use a pre-defined array of the tiles of the game then assigning them to its entity
- [ ] start working on the parser and the game editor parallel with the engine
- [ ] fix warnings and update cmake to make a better automated building flow

## Project Description 
- This project is following the latest SDL code structure, `main.c` is separated into:
  - `SDL_AppInit` for initial values and run once the code starts
  - `SDL_AppEvent` Handling System Event loop interruptions
  - `SDL_AppIterate` Main loop, this function is being called to build each frame
  - `SDL_AppQuit` Called when program is terminated
- You may need to know how SDL works to understand what is going in its code.
- This engine is dealing with each entity as an object with its properties and you need to declare them when working on a game.
- Before listing entities and their properties, each entity have an initial function that allocates memory for an array of entities and you can work with them using its index from your code, it should load the files from the parser but in development stage I am relaying
on hardcoded values.
- Each entity list have an allocated memory, its pointer is stored in a global variable, be carful with race conditions!
  - `player` this is the logic behind the player, this engine is made for one character as a player (not a party yet, you can
  work around it to make parties). all properties for the player is described in its struct
  - `npc` this is for npc obviously.
  - `items` here is the items that player can have, player can find them on the ground or get them after a fight, dialog or any callback that you create
  - `entity` any entity on the map (ex: wall, water, rocks, etc...)
  - `boss` here you store the bosses that will get into a fight with the player and the fighting logic
- `map` and `camera` handles everything around rendering the map or the camera viewport
- `physics` is responsible for everything related to the physics, I have velocity since that is all I needed till now.
- `global` [TODO] its naming is not correct, this directory is handling global variable and events
- `mem` handles everything related to memory, it is cleaning the memory before quitting nothing else
- `dialogs` handle dialog rendering and dialog indexing
- `docs` for how to use the engine and game logic in fighting that should be supported, needs update
- `game` for the game logic, actions handling and callbacks, also what function to call based on a global status stores in `Menu_t current_screen;` where it is the `GAME`, `INVENTORY` ,`FIGHT` or whatever.

The engine looks for the current screen to decide what the function to call in the main loop to build the frame to render.

Unfortunately I am such a busy student and I can't work on this project and finish it alone so I am working slowly, I would review the PRs if I got anyone, soo I may be active in vacations since it is a side project :)

## How parser and game editor should be?
### Game Editor
- Game Editor I suggest to be written in ReactJs or any easy to use GUI framework
- results should be `json` files describes the game

### Parser
Turn `json` tree's into a structs that can be loaded into the memory in the runtime

## How to build
- Install dependencies: 
    - C Compiler (GCC, Clang, MSVC)
    - CMake
    - Git
    - Build Essentials (make, ninja, etc...)
    - gcc-mingw-w64-x86-64 for cross-compiler for windows
- clone this project and run cmake in the repo's directory
```sh
cmake -S . -B build && cmake --build build
```
- *for windows uses:*
```cmd
cmake -S . -B build-windows \
  -DCMAKE_TOOLCHAIN_FILE=toolchain-windows.cmake \
  -DCMAKE_BUILD_TYPE=Release

cmake --build build-windows
```
- you can find the build in `build/Debug/main` or `build-windows`

## resources
- map srpitesheet: I really forgot where I got them but I appreciat these artists work, they did really greate! I pulled them from itcho.io and another one I can not remember XD
- Music: https://boris-sandor.itch.io/kings-and-heroes-rpg-themes-1
- sfx: https://leohpaz.itch.io/rpg-essentials-sfx-free

## Licensing & Assets
* **Engine License:** The engine source code is licensed under the **GNU General Public License v3.0 (GPL-3.0)**. Any modifications to the engine code must remain open-source under GPL-3.0.
* **Game Assets & Ownership:** Games, textures, audio, and custom game logic created using this engine are the **sole property of their respective creators**. Using this engine to create games does not force your game assets to be open-source.

## Contributions
By submitting this PR, you agree that your contribution is licensed under GPL-3.0 and that you are the original author (or properly declaring AI assistance if used).

## Dependancies
- SDL3
- SDL3_ttf