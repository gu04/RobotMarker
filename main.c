#include "graphics.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    north,
    east,
    south,
    west
} Direction;

typedef struct Robot {
    //x and y coordinates of the midpoint of robot's grid
    int x;
    int y;
    Direction dir;
    char movement[1000][15];
    int numberofMovements;
    int markerCount;
} Robot;

typedef struct Marker {
    //x and y coordinates of the midpoint of the marker's grid
    int x;
    int y;
} Marker;

typedef struct Home {
    //x and y coordinates of the midpoint of the home's grid
    int x;
    int y;
} Home;

//Draws the background grid
void drawBackground(){
  background();
  setColour(black);
  for (int row = 0; row <= 10; row++)
  {
    drawLine(100, ((row * 50) + 100), 600, ((row * 50) + 100));
  }
  for (int col = 0; col <= 10; col++)
  {
    drawLine(((col * 50) + 100), 100, ((col * 50) + 100), 600);
  }
}

void drawMarker(Marker* marker) {
    foreground();
        setColour(gray);
        fillRect(marker -> x - 25,marker -> y - 25,50,50);
}

void drawHome(Home* home) {
    foreground();
        setColour(blue);
        fillRect(home -> x - 25,home -> y - 25,50,50);
}

void drawRobot(Robot* robot) {
    foreground();
    setColour(green);
    //Draws the robot according to the direction in which it is facing
    if (robot -> dir == north)
    {
        int robot_x[3] = {robot -> x - 25 , robot -> x + 25, robot -> x};
        int robot_y[3] = {robot -> y + 25, robot -> y + 25, robot -> y - 25};
        fillPolygon(3, robot_x, robot_y);
    }
    else if (robot -> dir == east)
    {
        int robot_x[3] = {robot -> x - 25, robot -> x - 25, robot -> x + 25};
        int robot_y[3] = {robot -> y - 25, robot -> y + 25, robot -> y};
        fillPolygon(3, robot_x, robot_y);
    }
    else if (robot -> dir == west)
    {
        int robot_x[3] = {robot -> x + 25, robot -> x + 25, robot -> x - 25};
        int robot_y[3] = {robot -> y + 25, robot -> y - 25, robot -> y};
        fillPolygon(3, robot_x, robot_y);
    }
    else if (robot -> dir == south)
    {
        int robot_x[3] = {robot -> x - 25, robot -> x + 25, robot -> x};
        int robot_y[3] = {robot -> y - 25, robot -> y - 25, robot -> y + 25};
        fillPolygon(3, robot_x, robot_y);
    }
}

void forward(Robot* robot) {
    if (robot -> dir == north)
    {
        robot -> y -= 50;
    }
    else if (robot -> dir == east)
    {
        robot -> x += 50;
    }
    else if (robot -> dir == west)
    {
        robot -> x -= 50;
    }
    else if (robot -> dir == south)
    {
        robot -> y += 50;
    }
    strcpy(robot -> movement[robot -> numberofMovements], "forward");
    robot -> numberofMovements += 1;
}

//Changing directions of the robot when north is defined 0 and west 3
void left(Robot* robot){
    robot -> dir -= 1;
    robot -> dir %=4;
    strcpy(robot -> movement[robot -> numberofMovements], "left");
    robot -> numberofMovements += 1;
}

void right(Robot* robot){
    robot -> dir += 1;
    robot -> dir %=4;
    strcpy(robot -> movement[robot -> numberofMovements], "right");
    robot -> numberofMovements++;
}

int canMoveForward(Robot* robot) {
    //Specific conditions for the limits of robot's forward movements depending on its direction using its x and y coordinates
    if ((robot -> dir == north && robot -> y == 125) || (robot -> dir == east && robot -> x == 575) || (robot -> dir == west && robot -> x == 125) || (robot -> dir == south && robot -> y == 575))
    {
        return false;
    }
    else
    {
        return true;
    }
}

int atMarker(Robot* robot, Marker* marker) {
    if ((robot -> x == marker -> x) && (robot -> y == marker -> y))
    {
        return true;
    }
    else
    {
        return false;
    }
}

int atHome(Robot* robot, Home* home) {
    if ((robot -> x == home -> x) && (robot -> y == home -> y))
    {
        return true;
    }
    else
    {
        return false;
    }
}

void pickUpMarker(Marker* marker) {
    //Changes the marker's position to be outside the set window size
    marker -> x = 800;
    marker -> y = 800;
}

int isCarryingAMarker(Marker* marker) {
    if ((marker -> x == 800) && (marker -> y == 800)) //If the marker is picked up
    {
        return true;
    }
    else
    {
        return false;
    }
}

void dropMarker(Robot* robot, Marker* marker) {
    marker -> x = 850;
    marker -> y = 850;
    robot -> markerCount--;
}

void forwardReverse(Robot* robot) {
    if (robot -> dir == north)
    {
        robot -> y -= 50;
    }
    else if (robot -> dir == east)
    {
        robot -> x += 50;
    }
    else if (robot -> dir == west)
    {
        robot -> x -= 50;
    }
    else if (robot -> dir == south)
    {
        robot -> y += 50;
    }
}

void leftReverse(Robot* robot){
    robot -> dir -= 1;
    robot -> dir %=4;
}

void rightReverse(Robot* robot){
    robot -> dir += 1;
    robot -> dir %=4;
}

void reverseMoves(Robot* robot, Marker* marker, Home* home) {
    rightReverse(robot);
    rightReverse(robot);
    for (int i = robot -> numberofMovements; i >= 0; i--){
        clear();
        drawBackground();
        drawMarker(marker);
        drawHome(home);
        if (strcmp("left", robot -> movement[i]) == 0) {
            rightReverse(robot);
        }
        else if (strcmp("right", robot -> movement[i]) == 0) {
            leftReverse(robot);
        }
        else if (strcmp("forward", robot -> movement[i]) == 0) {
            forwardReverse(robot);
        }
        drawRobot(robot);
        sleep(200);
    }
}

void moveRobot(Robot* robot, Marker* marker, Home* home) {
    while (atMarker(robot, marker) == false && isCarryingAMarker(marker) == false)
    {
        clear();
        drawBackground();
        drawMarker(marker);
        drawHome(home);
            if (canMoveForward(robot) == true)
            {
                forward(robot);
            }
            else
            {
                left(robot);
            }
        drawRobot(robot);
        sleep(200);
    }
    if (atMarker(robot, marker) == true)
    {
        pickUpMarker(marker);
    }
    if (isCarryingAMarker(marker) == true)
    {
        reverseMoves(robot, marker, home);
    }
    if (atHome(robot, home) == true)
    {
        dropMarker(robot, marker);
    }
}

int main(void)
{
    Robot ownrobot = {275,375,east,{},0,1};
    Marker ownmarker = {475,125};
    Home ownhome = {275,375};
    setWindowSize(700, 700);
    drawBackground();
    drawMarker(&ownmarker);
    drawHome(&ownhome);
    drawRobot(&ownrobot);
    while (ownrobot.markerCount > 0) {
        moveRobot(&ownrobot, &ownmarker, &ownhome);
    }
    return 0;
}