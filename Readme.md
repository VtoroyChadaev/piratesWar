# PiratesWar game

## How to compile project

Clone repo

Go to project root directory
`cd your/abs/path/piratesWar`

Create build directory
`mkdir build`

Then run cmake
`cmake -B ./build/`

Go to build directory
`cd ./build/`

Finally, run make
`make`

Main program called `program` will appear in `build/src` directory.
Tests program will appear in `build/tests/` directory.

## How to run game

a JSON file named `config.json` is required to start game.

An example of a JSON file could be found in project root directory

**EXAMPLE**

you can simply run game with default config `./build/src/program`

or you can replace config.json file with your own

## Game rules

The game simulates a military convoy mission in which a cargo fleet must transport valuable cargo from Base A to Base B while being attacked by pirates along the route. The convoy must deliver at least the required percentage of cargo to the destination. Pirates, in turn, try to destroy enough cargo-carrying ships to prevent the mission from succeeding.

Before the mission starts, the player must assemble the convoy within the available budget. Ships, weapons, and ship loadouts all have a cost, so the total price of the mission cannot exceed the allocated funds. The convoy must also be capable of carrying the full cargo amount required for the mission.

Ships may be either transport ships, combat ships, or military transports. Transport ships carry cargo, and their speed decreases as load increases. The convoy speed is determined by the slowest ship in the convoy. Combat ships can mount weapons in one or more hardpoints: stern, bow, port side, and starboard side. Some cargo ships can also carry weapons if they are military transports.

Each weapon has limited ammunition. Once the ammo is depleted, the weapon can no longer fire. During combat, ships can attack enemy targets manually or automatically according to the chosen strategy. An automatic attack mode is supported for all ships in both groups.

Pirate ships appear from pirate bases located near the route. They behave as hostile combat ships with predefined ship-and-weapon configurations. Their goal is to intercept the convoy and destroy cargo ships, while the convoy’s goal is to survive, protect its ships, and deliver the cargo to Base B.

The mission ends successfully if the convoy delivers the required cargo amount to Base B. The mission fails if too much cargo is lost or enough cargo ships are destroyed to make delivery impossible.

## How to test

### 1. Compile executables 
(w. How to compile)

### 2. Run tests

Go to project root directory
`cd your/abs/path/piratesWar`

Run tests program
`./build/tests/tests_program`

### 3. Create coverage report

Create directory for report files
`mkdir tests/report`

Run gcovr
`gcovr -e build/CMakeFiles/ --html-details -o tests/report/coverage.html`
or
`gcovre -e build/CMakeFiles/ --txt` if you don't need a file

report files wil be in `./tests/report` directory

## How to compile documentation

Go to project doc directory
`cd your/abs/path/piratesWar/doc`

Run doxygen
'doxygen Doxyfile.in`

Compiled documentation will appear in `html` and `latex` directories
