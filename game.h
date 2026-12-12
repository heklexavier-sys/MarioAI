#ifndef GAME_H
#define GAME_H

#pragma once

#include "raylib.h"

#include <stdio.h>
#include <time.h>
#include <stdbool.h>

typedef enum {
	air,
	coin,
	invis_1up,
	bricks,
	brick_many_coins,
	q_powerup,
	q_coin,
	q_star,
	wall,
	tile_floor,
	pipe,
	pipe_warp,
	flagpole,
	used_q,
} tiles;


typedef enum {
	player,
	flower,
	mushroom,
	oneUp,
	star,
	goomba,
	koopa_green,
	koopa_green_shell,
} entity_type;

typedef struct {
	entity_type type;
	int x;
	float xVelocity;
	int y;
	float yVelocity;
	bool alive;
	bool isGrounded;
} Entity; 

typedef struct {
	entity_type type;
	int xTiles;// measuring where the enemies start in tiles rather than pixels
	int yTiles;
	bool spawned;
} Enemy_startPoint;

static inline Rectangle getEntityRect(Entity e) {
    Rectangle rect;
    rect.x = (float)e.x;
    rect.y = (float)e.y;
    rect.width = 16.0f;
    rect.height = 16.0f;
    return rect; // Assuming a 16x16 sprite size
}

// all of my globals will be defined here, so they can be used everywhere by others
#define tile_size 16

#define VIEW_COLS 16   // visible screen width in tiles (16 * 16 = 256 px, like the NES)
#define SCROLL_X 120   // Mario stops here on screen and the world scrolls instead


typedef enum {
	left,
	right
} direction; // could be helpful, yea?
// if only I used it... more than once I mean...

#endif