#ifndef AISTRUCTS_H
#define AISTRUCTS_H

#pragma once

#include "game.h"
#include "map1_1.h"

typedef struct {
	tiles visibleMap[VIEW_COLS][MAP1_1_HEIGHT]; // 16 by 15
	Entity activeEntities[17];
	Entity activeItems[10];
	Entity mario;
	float distance;
} Inputs; // total of 437 inputs. yeesh.

typedef struct {
	Inputs inputs[32];
} InputWrapper;

typedef struct {
	direction direction;
	bool jumping;
	bool sprinting;
	bool throwingFireball;
} Output;

typedef struct {
	float weight1;
	float weight2;
	float weight3;
	float weight4;
	float bias;
} tile_weights;

typedef struct {
	float weight1;
	float weight2;
	float weight3;
	float weight4;
	float weight5;
	float weight6;
	float bias;
} entity_weights;

typedef struct {
	tile_weights tile_weights[12];// one for each tile type (air and coin excluded), ordered in the same way as the enum I made.
	entity_weights entity_weights[3]; // one for each entity
	
} weightSet;

typedef struct {
	weightSet weights[5];
	float thresholds[5]; // the thresholds required for each output
	int fitness; // this is just the score they get in the mario game
} AImodel;

AImodel currentGeneration[32];

typedef struct {
	Output outputs[32];
} outputWrapper;

typedef struct {
	int score;
	int id;
} scoreAIholder;

extern int generation; // keeps track of what generation this is

// I would do #define for this, but I need a mem adress for the number to work with fwrite
extern const int fileSignature; // this is the byte sig I will be using for the file structuring
// also my birthday :)
#endif

