# Start Wars Game

## Gameplay
- You have 5 lifes
- Do not get hit by the lasers
- Try to survive as long as possible (you move with arrows or w/a/s/d)
- If you die, the game closes
- make sure you do not have the audio too loud on


## Start Application

- try to run the binary in build
- if the above step is not possible: 
    - you need c++ and raylib installed
    - try to run "run.sh" (if it does not work run make and then execute the binary in the build folder)

## Library Requirements
g++ >= 7
raylib >= 4.5

## Used Library Versions 
g++: Red Hat 15.2.1-7
raylib: 5.5 

## Documentation
- ./assets --> includes all assets, such as icons and the background music
- ./build --> includes the copiled binary
- ./src --> includes the source code
    player --> includes the class player and the functions needed for the player
    enemy --> includes the class enemy, bullet and the functions needed for enemies and bullets
    config --> includes all global constants and variables needed for the code
- Makefile --> configurations for compiling the application
- run.sh --> shellscript that compiles the sourcecode and executes the binary