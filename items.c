#pragma once

#include "raylib.h"
#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>

#include "game.h"
#include "map1_1.h"
#include "prototypes.h"
#include "gameState.h"

void applyItemPhysics(tiles map[MAP1_1_HEIGHT][MAP1_1_WIDTH], gameState *currentGame) {

    for (int k = 0; k < currentGame->activeItemsSize; k++) {
        if (currentGame->activeItems[k].alive == false) continue;


        float enPosX = (float)currentGame->activeItems[k].x;
        float enPosY = (float)currentGame->activeItems[k].y;

        float gravity = 1.75f; // Default gravity

        // Update X Position
        enPosX += currentGame->activeItems[k].xVelocity;

        // One camera position for everything: drawing and collision both use these
        // imma also use this technique to render enemies
        int camX = (int)currentGame->distance;
        int tileDistance = camX / tile_size; // using int tructuation to my advantage
        int offset = camX % tile_size;

        for (int i = 0; i < MAP1_1_HEIGHT; i++) {
            for (int j = 0; j <= VIEW_COLS; j++) {
                int mapCol = j + tileDistance;
                if (mapCol >= MAP1_1_WIDTH) continue;
                if (map[i][mapCol] == air || map[i][mapCol] == coin) continue; // enemies are just going to pass through coins, but ill try to make sure they dont ever overlap

                Rectangle tileRect = {
                    (float)(mapCol * tile_size),
                    (float)(i * tile_size),
                    (float)tile_size,
                    (float)tile_size
                };
                Rectangle itemRect = { enPosX, enPosY, 16.0f, 16.0f };

                if (CheckCollisionRecs(itemRect, tileRect)) {
                    if (currentGame->activeItems[k].xVelocity > 0) {
                        enPosX = tileRect.x - 16.0f; // Snap left of wall
                        currentGame->activeItems[k].xVelocity = -2; // if going right, they will turn left upon hitting a wall
                    }
                    else if (currentGame->activeItems[k].xVelocity < 0) {
                        enPosX = tileRect.x + tileRect.width; // Snap right of wall
                        currentGame->activeItems[k].xVelocity = 2; // inversed, if they were going left they will now go right
                    }
                }
            }
        }

        // Camera may have moved, so recompute before the vertical pass
        camX = (int)currentGame->distance;
        tileDistance = camX / tile_size;
        offset = camX % tile_size;

        // UPDATE Y POSITION & CHECK VERTICAL COLLISIONS
        enPosY += currentGame->activeItems[k].yVelocity;
        currentGame->activeItems[k].isGrounded = false; // Assume falling until a floor catches them

        for (int i = 0; i < MAP1_1_HEIGHT; i++) {
            for (int j = 0; j <= VIEW_COLS; j++) {
                int mapCol = j + tileDistance;
                if (mapCol >= MAP1_1_WIDTH) continue;
                if (map[i][mapCol] == air || map[i][mapCol] == coin) continue;

                Rectangle tileRect = {
                    (float)(mapCol * tile_size),
                    (float)(i * tile_size),
                    (float)tile_size,
                    (float)tile_size
                };
                Rectangle enemyRect = { enPosX, enPosY, 16.0f, 16.0f };
                if (CheckCollisionRecs(enemyRect, tileRect)) {
                    if (currentGame->activeItems[k].yVelocity > 0) {
                        enPosY = tileRect.y - 16.0f; // Land on floor
                        currentGame->activeItems[k].isGrounded = true;
                    }
                    currentGame->activeItems[k].yVelocity = 0;
                }
            }
        }

        // Apply the selected gravity to your Y velocity
        currentGame->activeItems[k].yVelocity += gravity;

        // Limit the top speed
        if (currentGame->activeItems[k].yVelocity > 8.0f) {
            currentGame->activeItems[k].yVelocity = 8.0f;
        }

        currentGame->activeItems[k].x = enPosX;   // copy for drawing (rounds down if these are ints, which is fine. This is fine.)
        currentGame->activeItems[k].y = enPosY;
    }
}

void doCollision(int row, int column, gameState *currentGame) {
    if (currentGame->map[row][column] == q_powerup) {
        currentGame->activeItems[currentGame->activeItemsSize].alive = true;
        currentGame->activeItems[currentGame->activeItemsSize].x = (column * tile_size);
        currentGame->activeItems[currentGame->activeItemsSize].y = (row * tile_size) - tile_size; // that way it spawns above the block
        currentGame->map[row][column] = used_q;
        if (currentGame->mario_level == 1) {
            currentGame->activeItems[currentGame->activeItemsSize].type = mushroom;
            currentGame->activeItems[currentGame->activeItemsSize].xVelocity = 2;
        }
        else {
            currentGame->activeItems[currentGame->activeItemsSize].type = flower;
        }
        currentGame->activeItemsSize++;
    }
    else if (currentGame->map[row][column] == q_coin) {
        currentGame->map[row][column] = used_q;
        currentGame->score += 200;
    }
    else if (currentGame->map[row][column] == bricks) {
        if (currentGame->mario_level > 1) {
            currentGame->map[row][column] = air;
            currentGame->score += 50;
        }
    }
    else if (currentGame->map[row][column] == flagpole) {
        finish(currentGame);
    }
}

void applyMarioItemCollisions(gameState *currentGame) {
    for (int i = 0; i < 10; i++) {
        if (currentGame->activeItems[i].alive == false) continue;
        Rectangle itemRect = { currentGame->activeItems[i].x - currentGame->distance, currentGame->activeItems[i].y, tile_size, tile_size };
        Rectangle marioRect = { currentGame->mario.x, currentGame->mario.y, tile_size, tile_size };
        if (currentGame->mario_level > 1) {
            marioRect.height = 32.0f;
        }
        if (CheckCollisionRecs(itemRect, marioRect) == true) {
            // collision happened, so just kill the enemy
            currentGame->activeItems[i].alive = false;
            if (currentGame->activeItems[i].type == mushroom) {
                currentGame->score += 1000;
                currentGame->mario.y -= 16;
            }
            else if (currentGame->activeItems[i].type == flower) {
                currentGame->score += 5000;
            }
            else {
                currentGame->score += 10000;
            }
            if (currentGame->mario_level < 3) {
                currentGame->mario_level++;
            }
        }
    }
}
