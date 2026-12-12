#ifndef GAMESTATE_H
#define GAMESTATE_H

#pragma once

#include "raylib.h"

#include <stdio.h>
#include <time.h>
#include <stdbool.h>

#include "game.h"
#include "map1_1.h"




typedef struct {
	int id;
	// the location of the actual game's display
	int gameX;
	int gameY;

	int score;
	Entity mario;
	Entity activeEntities[17];
	Entity activeItems[10];
	int activeItemsSize; // the amount of items I will need will change,
	// just going to use this to keep track of how many there are
	Entity fireBalls[2];
	int mario_level;
	direction marioDirect;
	float distance;
	bool paused;
	bool finished;
	int timeRemaining;

	// mario variables
	float posX;
	float posY;
	bool  posReady;
	bool  prevJump;     // jump has to be pressed again to jump again, like the original
	bool  jumpCut;      // jump button was let go while rising
	bool  runningSpeed; // set once mario is going fast enough to "run"
	int   runTimer;         // run speed limit sticks around for a few frames after letting go of run
	float holdGravity;  // gravity while rising and holding jump (depends on the jump)
	float fallGravity;

	Enemy_startPoint mapEnemies[17];
	tiles map[MAP1_1_HEIGHT][MAP1_1_WIDTH];
} gameState;

gameState games[32];

#endif