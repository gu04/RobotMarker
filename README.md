# COMP0002-C-coursework

## Description of my program
This program displays a robot--represented by the green triangle--, a marker--represented by the grey rectangle--, and the robot's home--represented by the blue rectangle--on the 10x10 background grid. The program animates the robot to move along the grid until it reaches the marker, and reverses its moves to return to its home rectangle.

Each of the robot's moves is stored using array, a type of data structure, in order for them to be reversed when the robot picks up the marker and tries to reach the home rectangle again.

## The commands needed to compile and run the program
clang -o main main.c graphics.c

./main | java -jar drawapp-3.0.jar
