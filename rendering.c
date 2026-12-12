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

// block textures
static Texture2D block_txtr = { 0 };
static Texture2D bricks_txtr = { 0 };
static Texture2D q_block_txtr = { 0 };
static Texture2D used_q_block_txtr = { 0 };
static Texture2D tile_floor_txtr = { 0 };

static Texture2D pipe_bottom_left_txtr = { 0 };
static Texture2D pipe_bottom_right_txtr = { 0 };
static Texture2D pipe_top_left_txtr = { 0 };
static Texture2D pipe_top_right_txtr = { 0 };

static Texture2D flag_txtr = { 0 };
static Texture2D flag_pole_txtr = { 0 };

// mario textures
static Texture2D mario_standing_txtr = { 0 };
static Texture2D mario_running_left_1_txtr = { 0 };
static Texture2D mario_running_right_1_txtr = { 0 };

static Texture2D super_mario_standing_txtr = { 0 };
static Texture2D super_mario_running_left_1_txtr = { 0 };
static Texture2D super_mario_running_right_1_txtr = { 0 };

static Texture2D fire_mario_standing_txtr = { 0 };
static Texture2D fire_mario_running_left_1_txtr = { 0 };
static Texture2D fire_mario_running_right_1_txtr = { 0 };

static Texture2D fireball_1_txtr = { 0 };

// enemy textures
static Texture2D goomba1_txtr = { 0 };
static Texture2D koopa1_txtr = { 0 };

// item teextures
static Texture2D mushroom_txtr = { 0 };
static Texture2D flower_txtr = { 0 };

void loadTextures() {
    // block textures
    block_txtr = LoadTexture("textures/tiles/block.png"); // loads the texture
    bricks_txtr = LoadTexture("textures/tiles/bricks.png");
    q_block_txtr = LoadTexture("textures/tiles/q_block.png");
    tile_floor_txtr = LoadTexture("textures/tiles/tile_floor.png");
    used_q_block_txtr = LoadTexture("textures/tiles/used_q.png");

    pipe_top_left_txtr = LoadTexture("textures/tiles/pipe_top_left.png");
    pipe_top_right_txtr = LoadTexture("textures/tiles/pipe_top_right.png");
    pipe_bottom_left_txtr = LoadTexture("textures/tiles/pipe_bottom_left.png");
    pipe_bottom_right_txtr = LoadTexture("textures/tiles/pipe_bottom_right.png");

    flag_pole_txtr = LoadTexture("textures/tiles/flagPole.png");
    flag_txtr = LoadTexture("textures/tiles/flag.png");

    // mario textures
    mario_standing_txtr = LoadTexture("textures/mario/standing_mario.png");
    mario_running_left_1_txtr = LoadTexture("textures/mario/mario_running_left_1.png");
    mario_running_right_1_txtr = LoadTexture("textures/mario/mario_running_right_1.png");

    super_mario_standing_txtr = LoadTexture("textures/mario/super_mario_standing.png");
    super_mario_running_left_1_txtr = LoadTexture("textures/mario/super_mario_running_left_1.png");
    super_mario_running_right_1_txtr = LoadTexture("textures/mario/super_mario_running_right_1.png");

    fire_mario_standing_txtr = LoadTexture("textures/mario/fire_mario_standing.png");
    fire_mario_running_left_1_txtr = LoadTexture("textures/mario/fire_mario_running_left_1.png");
    fire_mario_running_right_1_txtr = LoadTexture("textures/mario/fire_mario_running_right_1.png");
     
    fireball_1_txtr = LoadTexture("textures/mario/fireball_1.png");

    // rendering enemy textures
    koopa1_txtr = LoadTexture("textures/enemies/koopa1.png");
    goomba1_txtr = LoadTexture("textures/enemies/goomba1.png");

    // rendering item textures
    mushroom_txtr = LoadTexture("textures/items/mushroom.png");
    flower_txtr = LoadTexture("textures/items/flower.png");
}

void renderMap(gameState *currentGame) {
    int camX = (int)currentGame->distance;
    int tileDistance = camX / tile_size;
    int offset = camX % tile_size;
    //void DrawRectangle(int posX, int posY, int width, int height, Color color);
    // genuinely dont like subpixels, but must use them, for smooth gameplay.

    for (int i = 0; i < MAP1_1_HEIGHT; i++) {
        for (int j = 0; j <= VIEW_COLS; j++) {
            int mapCol = j + tileDistance;
            if (mapCol >= MAP1_1_WIDTH) continue;

            Color colour = SKYBLUE;
            switch (currentGame->map[i][mapCol]) {
            case air:
                colour = BLANK;
                break;
            case invis_1up:
                colour = DARKBLUE;
                break;
            case bricks:
                DrawTexture(bricks_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                break;
            case brick_many_coins:
                DrawTexture(bricks_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                break;
            case q_powerup:
                DrawTexture(q_block_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                break;
            case q_coin:
                DrawTexture(q_block_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                break;
            case q_star:
                DrawTexture(q_block_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                break;
            case wall:
                DrawTexture(block_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                break;
            case tile_floor:
                DrawTexture(tile_floor_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                break;
            case pipe:
                if (currentGame->map[i - 1][mapCol] == pipe || currentGame->map[i - 1][mapCol] == pipe_warp) { // if there are pipe blocks above it, make it a pipe base
                    if (currentGame->map[i][mapCol + 1] == pipe || currentGame->map[i][mapCol + 1] == pipe_warp) { // if there is also a pipe to the right, this pipe is on the left side
                        DrawTexture(pipe_bottom_left_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                    }
                    else {
                        DrawTexture(pipe_bottom_right_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                    }
                }
                else {
                    if (currentGame->map[i][mapCol + 1] == pipe || currentGame->map[i][mapCol + 1] == pipe_warp) { // if there is also a pipe to the right, this pipe is on the left side
                        DrawTexture(pipe_top_left_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                    }
                    else {
                        DrawTexture(pipe_top_right_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                    }
                }
                break;
            case pipe_warp:
                if (currentGame->map[i - 1][mapCol] == pipe || currentGame->map[i - 1][mapCol] == pipe_warp) { // if there are pipe blocks above it, make it a pipe base
                    if (currentGame->map[i][mapCol + 1] == pipe || currentGame->map[i][mapCol + 1] == pipe_warp) { // if there is also a pipe to the right, this pipe is on the left side
                        DrawTexture(pipe_bottom_left_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                    }
                    else {
                        DrawTexture(pipe_bottom_right_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                    }
                }
                else {
                    if (currentGame->map[i][mapCol + 1] == pipe || currentGame->map[i][mapCol + 1] == pipe_warp) { // if there is also a pipe to the right, this pipe is on the left side
                        DrawTexture(pipe_top_left_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                    }
                    else {
                        DrawTexture(pipe_top_right_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                    }
                }
                break;
            case flagpole:
                if (currentGame->map[i - 1][mapCol] == flagpole) {
                    DrawTexture(flag_pole_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
                }
                else {
                    DrawTexture(flag_txtr, ((j * tile_size - offset) + currentGame->gameX) - 8, ((i * tile_size) + currentGame->gameY) - tile_size, WHITE);
                }
                break;
            case coin:
                colour = GRAY;
                break;
            case used_q:
                DrawTexture(used_q_block_txtr, (j * tile_size - offset) + currentGame->gameX, (i * tile_size) + currentGame->gameY, WHITE);
            }

            
            //void DrawRectangle(int posX, int posY, int width, int height, Color color);
            //DrawRectangle(j * tile_size - offset, i * tile_size, tile_size, tile_size, colour);
        }
    }
    // dehserve's gorht nothin
}

void renderMario(gameState *currentGame) {
    if (currentGame->mario_level == 1) {
        if (currentGame->mario.xVelocity == 0) {
            DrawTexture(mario_standing_txtr, currentGame->mario.x + currentGame->gameX, currentGame->mario.y + currentGame->gameY, WHITE);
        }
        else if (currentGame->mario.xVelocity > 0) {
            DrawTexture(mario_running_right_1_txtr, currentGame->mario.x + currentGame->gameX, currentGame->mario.y + currentGame->gameY, WHITE);
        }
        else {
            DrawTexture(mario_running_left_1_txtr, currentGame->mario.x + currentGame->gameX, currentGame->mario.y + currentGame->gameY, WHITE);
        }
    }
    else if (currentGame->mario_level == 2) {
        if (currentGame->mario.xVelocity == 0) {
            DrawTexture(super_mario_standing_txtr, currentGame->mario.x + currentGame->gameX, currentGame->mario.y + currentGame->gameY, WHITE);
        }
        else if (currentGame->mario.xVelocity > 0) {
            DrawTexture(super_mario_running_right_1_txtr, currentGame->mario.x + currentGame->gameX, currentGame->mario.y + currentGame->gameY, WHITE);
        }
        else {
            DrawTexture(super_mario_running_left_1_txtr, currentGame->mario.x + currentGame->gameX, currentGame->mario.y + currentGame->gameY, WHITE);
        }
    }
    else {
        if (currentGame->mario.xVelocity == 0) {
            DrawTexture(fire_mario_standing_txtr, currentGame->mario.x + currentGame->gameX, currentGame->mario.y + currentGame->gameY, WHITE);
        }
        else if (currentGame->mario.xVelocity > 0) {
            DrawTexture(fire_mario_running_right_1_txtr, currentGame->mario.x + currentGame->gameX, currentGame->mario.y + currentGame->gameY, WHITE);
        }
        else {
            DrawTexture(fire_mario_running_left_1_txtr, currentGame->mario.x + currentGame->gameX, currentGame->mario.y + currentGame->gameY, WHITE);
        }
    }
    
}

void renderEnemies(gameState *currentGame) {
    for (int i = 0; i < 17; i++) {
        if (currentGame->activeEntities[i].alive) {
            // Convert world X coordinate to screen X coordinate
            int screenX = (int)(currentGame->activeEntities[i].x - currentGame->distance);
            if (currentGame->activeEntities[i].type == goomba) {
                DrawTexture(goomba1_txtr, screenX + currentGame->gameX, currentGame->activeEntities[i].y + currentGame->gameY, WHITE);
            }
            else if (currentGame->activeEntities[i].type == koopa_green) {
                DrawTexture(koopa1_txtr, screenX + currentGame->gameX, (currentGame->activeEntities[i].y - 8) + currentGame->gameY, WHITE); // koopas are a bit tall
            }
        }
    }
}

void renderItems(gameState *currentGame) {
    for (int i = 0; i < currentGame->activeItemsSize; i++) {
        if (!currentGame->activeItems[i].alive) continue; // Skip collected/dead items

        int screenX = (int)(currentGame->activeItems[i].x - currentGame->distance);
        if (currentGame->activeItems[i].type == mushroom) {
            DrawTexture(mushroom_txtr, screenX + currentGame->gameX, currentGame->activeItems[i].y + currentGame->gameY, WHITE);
        }
        else if (currentGame->activeItems[i].type == flower) {
            DrawTexture(flower_txtr, screenX + currentGame->gameX, currentGame->activeItems[i].y + currentGame->gameY, WHITE);
        }
    }
}

void renderFireballs(gameState *currentGame) {
    for (int i = 0; i < 2; i++) {
        if (currentGame->fireBalls[i].alive == false) continue;
        int screenX = (int)(currentGame->fireBalls[i].x - currentGame->distance);
        DrawTexture(fireball_1_txtr, screenX + currentGame->gameX, currentGame->fireBalls[i].y + currentGame->gameY, WHITE);
      
    }
}
