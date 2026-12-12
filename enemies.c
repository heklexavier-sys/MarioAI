// this is going to have all of my enemy functions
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

void applyEnemyPhysics(tiles map[MAP1_1_HEIGHT][MAP1_1_WIDTH], gameState *currentGame) {
    // check if new enemies need to be added
    int camX = (int)currentGame->distance;
    int tileDistance = camX / tile_size;
    int offset = camX % tile_size;

    // check if I have to initialize a new enemy
    for (int i = 0; i < MAP1_1_HEIGHT; i++) {
        for (int j = 0; j <= VIEW_COLS; j++) {
            int mapCol = j + tileDistance;
            if (mapCol >= MAP1_1_WIDTH) continue;
            if (map[i][mapCol] == air) {
                for (int k = 0; k < 17; k++) {
                    if (mapCol == currentGame->mapEnemies[k].xTiles && currentGame->mapEnemies[k].spawned == false) {
                        currentGame->activeEntities[k].type = currentGame->mapEnemies[k].type;
                        currentGame->activeEntities[k].alive = true;
                        currentGame->activeEntities[k].isGrounded = true;
                        currentGame->activeEntities[k].x = currentGame->mapEnemies[k].xTiles * tile_size;
                        currentGame->activeEntities[k].y = currentGame->mapEnemies[k].yTiles * tile_size;
                        currentGame->activeEntities[k].xVelocity = -1;
                        currentGame->mapEnemies[k].spawned = true;
                    }
                }
            }
        }
    }

    // do the physics for each enemy
    for (int k = 0; k < 17; k++) {
        if (currentGame->activeEntities[k].alive == false) continue;


        float enPosX = (float)currentGame->activeEntities[k].x;
        float enPosY = (float)currentGame->activeEntities[k].y;

        float gravity = 1.75f; // Default gravity

        // Update X Position
        enPosX += currentGame->activeEntities[k].xVelocity;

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
                Rectangle enemyRect = { enPosX, enPosY, 16.0f, 16.0f };

                if (CheckCollisionRecs(enemyRect, tileRect)) {
                    if (currentGame->activeEntities[k].xVelocity > 0) {
                        enPosX = tileRect.x - 16.0f; // Snap left of wall
                        currentGame->activeEntities[k].xVelocity = -1; // if the enemy is going right, they will turn left upon hitting a wall
                    }
                    else if (currentGame->activeEntities[k].xVelocity < 0) {
                        enPosX = tileRect.x + tileRect.width; // Snap right of wall
                        currentGame->activeEntities[k].xVelocity = 1; // inversed, if they were going left they will now go right
                    }
                }
            }
        }

        // Camera may have moved, so recompute before the vertical pass
        camX = (int)currentGame->distance;
        tileDistance = camX / tile_size;
        offset = camX % tile_size;

        // UPDATE Y POSITION & CHECK VERTICAL COLLISIONS
        enPosY += currentGame->activeEntities[k].yVelocity;
        currentGame->activeEntities[k].isGrounded = false; // Assume falling until a floor catches them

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
                    if (currentGame->activeEntities[k].yVelocity > 0) {
                        enPosY = tileRect.y - 16.0f; // Land on floor
                        currentGame->activeEntities[k].isGrounded = true;
                    }
                    currentGame->activeEntities[k].yVelocity = 0;
                }
            }
        }

        // Apply the selected gravity to your Y velocity
        currentGame->activeEntities[k].yVelocity += gravity;

        // Limit the top speed
        if (currentGame->activeEntities[k].yVelocity > 8.0f) {
            currentGame->activeEntities[k].yVelocity = 8.0f;
        }

        currentGame->activeEntities[k].x = enPosX;   // copy for drawing (rounds down if these are ints, which is fine. This is fine.)
        currentGame->activeEntities[k].y = enPosY;
    }
}

void applyMarioEnemyCollisions(gameState *currentGame) {
    for (int i = 0; i < 17; i++) {
        if (currentGame->activeEntities[i].alive == false) continue;
        Rectangle enemyRect = { currentGame->activeEntities[i].x - currentGame->distance, currentGame->activeEntities[i].y, tile_size, tile_size };
        
        Rectangle marioRect = { currentGame->mario.x, currentGame->mario.y, tile_size, tile_size };
        if (currentGame->mario_level > 1) {
            marioRect.height = 32.0f;
        }
        if (CheckCollisionRecs(enemyRect, marioRect) == true) {
            if (currentGame->mario_level > 1) {
                if (currentGame->mario.yVelocity > 0 && (currentGame->mario.y + 16) < enemyRect.y) {
                    // collision happened, so just kill the enemy
                    currentGame->activeEntities[i].alive = false;
                    // mario does a little jump too
                    currentGame->mario.yVelocity = -8;
                    currentGame->score += 200;
                }
                else {
                    currentGame->mario_level--;
                }
            }
            else {
                if (currentGame->mario.yVelocity > 0 && currentGame->mario.y < enemyRect.y) {
                    // collision happened, so just kill the enemy
                    currentGame->activeEntities[i].alive = false;
                    // mario does a little jump too
                    currentGame->mario.yVelocity = -8;
                    currentGame->score += 200;
                }
                else {
                    currentGame->mario_level--;
                }
            }
        }
    }
}