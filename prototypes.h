#ifndef PROTOTYPES_H
#define PROTOTYPES_H

#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>

#include "game.h"
#include "map1_1.h"
#include "gameState.h"
#include "aiStructs.h"

#pragma once
// these are all of my prototypes

// mario matha
void checkForDeath(gameState *currentGame);
void applyMarioPhysics(tiles map[MAP1_1_HEIGHT][MAP1_1_WIDTH], gameState* currentGame, Output controls);
void fireBallMath(tiles map[MAP1_1_HEIGHT][MAP1_1_WIDTH], gameState *currentGame, Output controls);

// rendering
void renderItems(gameState *currentGame);
void renderMario(gameState *currentGame);
void renderMap(gameState *currentGame);
void renderFireballs(gameState *currentGame);
void renderEnemies(gameState *currentGame);

// enemy math
void applyMarioEnemyCollisions(gameState *currentGame);
void applyEnemyPhysics(tiles map[MAP1_1_HEIGHT][MAP1_1_WIDTH], gameState *currentGame);

// collision
void doCollision(int column, int row, gameState *currentGame);

// items
void applyItemPhysics(tiles map[MAP1_1_HEIGHT][MAP1_1_WIDTH], gameState *currentGame);
void applyMarioItemCollisions(gameState *currentGame);

#endif