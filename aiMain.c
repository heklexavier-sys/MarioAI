#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>
#include <direct.h>
#include <stdlib.h>


#include "game.h"       
#include "map1_1.h"
#include "prototypes.h"
#include "gameState.h"

#include "aiStructs.h"

// want this outside the function so I can access the folder later.
char folder_name[64];

int generation = 0;

const int fileSignature = 20110202; // this is the byte sig I will be using for the file structuring
// also my birthday :)


// I want to save all of the 's weights so later i can make a program to replay the AIs
// and show off the best ones
void initAiFiles() {

    time_t now = time(NULL);
    struct tm* t = localtime(&now);

    if (t == NULL) {
        perror("Failed to get local time\n"); // do I need \n for perror?
        return 1;
    }

    // Format the timestamp (e.g., "2026-12-01_09-52-00")
    strftime(folder_name, sizeof(folder_name), "%Y-%m-%d_%H-%M-%S", t);

    // Create the folder
    if (_mkdir(folder_name) == 0) {
        printf("Created folder: %s\n", folder_name);
    }
    else {
        perror("Error creating folder\n");
        return 1;
    }

    return 0;
}

void writeAIFiles() {
    char folderName[12];
    snprintf(folderName, sizeof(folderName), "%d", generation);
    generation++;

    char full_path[256]; // The full file path
    snprintf(full_path, sizeof(full_path), "%s\\%s", folder_name, folderName);


    if (_mkdir(full_path) == 0) { // what kind of ARTOCIOUS naming is this? a folder called folderName inside of folder_name!?!?!

        printf("New folder made sucessfully\n");

        for (int i = 0; i < 32; i++) {
            char fileName[12]; // considering I can only go up to 32, I could probably do a smaller char array, but who cares, right?
            snprintf(fileName, sizeof(fileName), "%d", i);
            char full_file_path[256];
            snprintf(full_file_path, sizeof(full_file_path), "%s\\%s", full_path, fileName);

            // add the file extension
            size_t space_left = sizeof(full_path) - strlen(full_path) - 1;
            strncat(full_file_path, ".myAI", space_left);

            FILE* writeFile = fopen(full_file_path, "wb"); // TODO: fix this awful naming
            // folder_names aside, I can do whatever I want for the file extension, becasue I write and read the file at a binary level
            // you could say I made my own file type
            // I mean I did make my own byte sig for it...

            if (writeFile == NULL) {
                perror("Error opening file for writing\n");
                return; // I'd return 1, but this is isn't an int function. Hope I read error messages
            }
            // Syntax: fwrite(address_of_variable, size_in_bytes, count, file_pointer)
            fwrite(&fileSignature, sizeof(fileSignature), 1, writeFile);
            // now to write the actual AI to storage
            fwrite(&currentGeneration[i], sizeof(currentGeneration[i]), 1, writeFile);
            fclose(writeFile); // free the file, were done with it now
        }
        // okay, the AIs are written now.
    }
    else {
        printf("error making folder\n");
    }
}


char* addFilename(char* str, int id) {

    // okay, I first need to add the '\', so I can have it be a file path
    // then I need to add the file name, which is just it's number
    // then I add the file extension (.myAI)
    // and then I can return the string

    size_t len = strlen(str);
    str[len] = '\\';       // Overwrite the old '\0' with the new character
    // add the id
    if (id < 10) {
        str[len + 1] = (id % 10) + '0';
        // add the file ending
        str[len + 2] = '.';
        str[len + 3] = 'm';
        str[len + 4] = 'y';
        str[len + 5] = 'A';
        str[len + 6] = 'I';
        str[len + 7] = '\0'; // boy I hope there's no string overflow
    }
    else {


        str[len + 1] = (id / 10) + '0';
        str[len + 2] = (id % 10) + '0';
        // add the file ending
        str[len + 3] = '.';
        str[len + 4] = 'm';
        str[len + 5] = 'y';
        str[len + 6] = 'A';
        str[len + 7] = 'I';
        str[len + 8] = '\0'; // boy I hope there's no string overflow
    }
    return str;
}

// this will read the files written above /\ and then transfer it to RAM as CurrentGeneration
void readAIFiles(char *filepath) {
    // okay, I will be reciving the address of the file, through the terminal
    for (int i = 0; i < 32; i++) {
        char* file_path = malloc(strlen(filepath) + 10); // not this again...
        strcpy(file_path, filepath);
        addFilename(file_path, i); // append the file with the ID of the current AI's ID
        FILE* file = fopen(file_path, "rb");
        if (file == NULL) {
            perror("Error opening file\n");
            return;
        }

        // do some signature checking
        int buffer = 0;
        fread(&buffer, sizeof(int), 1, file);
        if (buffer != fileSignature) {
            perror("File type is incompatable\n");
        }
        else {
            // receive the AI model from the file
            AImodel tempStorage = { 0 };
            fread(&tempStorage, sizeof(tempStorage), 1, file);
            currentGeneration[i] = tempStorage;
            printf("File %d opended and loaded successfully\n", i);
        }

        
        free(file_path);
        // close the file, we're done with it now
        fclose(file);
    }
}
    

// likely ill do for map the x and y of tile ( in tiles ) but it will have to be relative to mario's position.
// also include the type, but have differnet formaula for eachI think, it should use a different set of weights
// then, it will factor in mario's velocity

// will skip if the block is air, adn coin because I have not coded coins yet.
//((((tile.x - mario.x) * tiletype.w1) + (mario.xVelocity * tiletype.w2)) + (((tile.y - mario.y) * tiletype.w3) + (mario.yVelocity * tiletype.w4))) + bias
// so i will need four heights per input.
// I need 240 of these neurons
// I can use the same weights for every tile of the same type, so I only need 12 sets of 4 weights and a bias, or 48 weights and 12 bias'
//typedef enum {
//	air, this will be excluded
//  coin, excluded
//	invis_1up, 1    I guess I clould exclude it, but whatever.
//	bricks,2
//	brick_many_coins,3
//	q_powerup,4
//	q_coin,5
//	q_star,6
//	wall,7
//	tile_floor,8
//	pipe,9
//	pipe_warp,10
//	flagpole,11
//	used_q,12
//} tiles;


// and i will needa seperate formula for the enemies. they all have the same weights because the koopa don't work yet.
//((enemy.x - mario.x) * w1) + (mario.xVelocity * w2) + ((enemy.y - mario.y) * w3) + (mario.yVelocity * w4) + (enemy.xVelocity * w5) + (enemy.yVelocity * w6) + bias
// I only need 27 of these neurons, and i will have different types, but that's for the items, all enemies will still be treated the same
// that is 18 total weights and bias'
// okay, has to take te inputs of the visible map, mario's coordinates, and then all entities (enemies + items)
// then it will produce the 4 outputs a,d,n,m (left, right, jump, sprint). left and right will be exclusive, but the rest will work fine together.
// {204 998 1355} instructors number I guess. IDK man, IDK // ignore this pls do not call
// so i only need 66 weights and  15 bias' per output.
// there is only 4 outputs, so, there is only needed  264 weights and 60 bias'

// whoah, so much comments for like nothing
// I like to use comments to think stuff out though

void populateFirstGeneration() {
    srand((unsigned int)time(NULL)); // seed the random number generator
    for (int i = 0; i < 32; i++) {
        // fill tile weights
        for (int k = 0; k < 5; k++) {
            for (int j = 0; j < 12; j++) {
                currentGeneration[i].weights[k].tile_weights[j].weight1 = (float)rand();
                currentGeneration[i].weights[k].tile_weights[j].weight2 = (float)rand();
                currentGeneration[i].weights[k].tile_weights[j].weight3 = (float)rand();
                currentGeneration[i].weights[k].tile_weights[j].weight4 = (float)rand();
                currentGeneration[i].weights[k].tile_weights[j].bias = (float)rand();
            }

            for (int j = 0; j < 3; j++) {
                currentGeneration[i].weights[k].entity_weights[j].weight1 = (float)rand();
                currentGeneration[i].weights[k].entity_weights[j].weight2 = (float)rand();
                currentGeneration[i].weights[k].entity_weights[j].weight3 = (float)rand();
                currentGeneration[i].weights[k].entity_weights[j].weight4 = (float)rand();
                currentGeneration[i].weights[k].entity_weights[j].weight5 = (float)rand();
                currentGeneration[i].weights[k].entity_weights[j].weight6 = (float)rand();
                currentGeneration[i].weights[k].entity_weights[j].bias = (float)rand();
            }

            for (int j = 0; j < 5; j++) {
                currentGeneration[i].thresholds[j] = (float)rand();
            }
        }
        
    }
}
// this is the AI actually thinking
Output thinkOnInputs(Inputs input, int induvidualID) { // need to know which AI is thinking here.
    float outputLeft = 0.0f;
    float outputRight = 0.0f;
    float outputJump = 0.0f;
    float outputSprint = 0.0f;
    float outputFireball = 0.0f;


    for (int k = 0; k < 5; k++) {
        for (int i = 0; i < MAP1_1_HEIGHT; i++) {
            for (int j = 0; j < VIEW_COLS; j++) {
                if (input.visibleMap[j][i] == air || input.visibleMap[j][i] == coin) continue;
                float weight1 = 0.0f;
                float weight2 = 0.0f;
                float weight3 = 0.0f;
                float weight4 = 0.0f;
                float bias = 0.0f;

                switch (input.visibleMap[j][i]) {
                case air:
                    continue;
                case coin:
                    continue;
                    break;
                case invis_1up:
                    weight1 = currentGeneration[induvidualID].weights[k].tile_weights[0].weight1;
                    weight2 = currentGeneration[induvidualID].weights[k].tile_weights[0].weight2;
                    weight3 = currentGeneration[induvidualID].weights[k].tile_weights[0].weight3;
                    weight4 = currentGeneration[induvidualID].weights[k].tile_weights[0].weight4;
                    bias = currentGeneration[induvidualID].weights[k].tile_weights[0].bias;
                    break;
                case bricks:
                    weight1 = currentGeneration[induvidualID].weights[k].tile_weights[1].weight1;
                    weight2 = currentGeneration[induvidualID].weights[k].tile_weights[1].weight2;
                    weight3 = currentGeneration[induvidualID].weights[k].tile_weights[1].weight3;
                    weight4 = currentGeneration[induvidualID].weights[k].tile_weights[1].weight4;
                    bias = currentGeneration[induvidualID].weights[k].tile_weights[1].bias;
                    break;
                case brick_many_coins:
                    weight1 = currentGeneration[induvidualID].weights[k].tile_weights[2].weight1;
                    weight2 = currentGeneration[induvidualID].weights[k].tile_weights[2].weight2;
                    weight3 = currentGeneration[induvidualID].weights[k].tile_weights[2].weight3;
                    weight4 = currentGeneration[induvidualID].weights[k].tile_weights[2].weight4;
                    bias = currentGeneration[induvidualID].weights[k].tile_weights[2].bias;
                    break;
                case q_powerup:
                    weight1 = currentGeneration[induvidualID].weights[k].tile_weights[3].weight1;
                    weight2 = currentGeneration[induvidualID].weights[k].tile_weights[3].weight2;
                    weight3 = currentGeneration[induvidualID].weights[k].tile_weights[3].weight3;
                    weight4 = currentGeneration[induvidualID].weights[k].tile_weights[3].weight4;
                    bias = currentGeneration[induvidualID].weights[k].tile_weights[3].bias;
                    break;
                case q_coin:
                    weight1 = currentGeneration[induvidualID].weights[k].tile_weights[4].weight1;
                    weight2 = currentGeneration[induvidualID].weights[k].tile_weights[4].weight2;
                    weight3 = currentGeneration[induvidualID].weights[k].tile_weights[4].weight3;
                    weight4 = currentGeneration[induvidualID].weights[k].tile_weights[4].weight4;
                    bias = currentGeneration[induvidualID].weights[k].tile_weights[4].bias;
                    break;
                case q_star:
                    weight1 = currentGeneration[induvidualID].weights[k].tile_weights[5].weight1;
                    weight2 = currentGeneration[induvidualID].weights[k].tile_weights[5].weight2;
                    weight3 = currentGeneration[induvidualID].weights[k].tile_weights[5].weight3;
                    weight4 = currentGeneration[induvidualID].weights[k].tile_weights[5].weight4;
                    bias = currentGeneration[induvidualID].weights[k].tile_weights[5].bias;
                    break;
                case wall:
                    weight1 = currentGeneration[induvidualID].weights[k].tile_weights[6].weight1;
                    weight2 = currentGeneration[induvidualID].weights[k].tile_weights[6].weight2;
                    weight3 = currentGeneration[induvidualID].weights[k].tile_weights[6].weight3;
                    weight4 = currentGeneration[induvidualID].weights[k].tile_weights[6].weight4;
                    bias = currentGeneration[induvidualID].weights[k].tile_weights[6].bias;
                    break;
                case tile_floor:
                    weight1 = currentGeneration[induvidualID].weights[k].tile_weights[7].weight1;
                    weight2 = currentGeneration[induvidualID].weights[k].tile_weights[7].weight2;
                    weight3 = currentGeneration[induvidualID].weights[k].tile_weights[7].weight3;
                    weight4 = currentGeneration[induvidualID].weights[k].tile_weights[7].weight4;
                    bias = currentGeneration[induvidualID].weights[k].tile_weights[7].bias;
                    break;
                case pipe:
                    weight1 = currentGeneration[induvidualID].weights[k].tile_weights[8].weight1;
                    weight2 = currentGeneration[induvidualID].weights[k].tile_weights[8].weight2;
                    weight3 = currentGeneration[induvidualID].weights[k].tile_weights[8].weight3;
                    weight4 = currentGeneration[induvidualID].weights[k].tile_weights[8].weight4;
                    bias = currentGeneration[induvidualID].weights[k].tile_weights[8].bias;
                    break;
                case pipe_warp:
                    weight1 = currentGeneration[induvidualID].weights[k].tile_weights[9].weight1;
                    weight2 = currentGeneration[induvidualID].weights[k].tile_weights[9].weight2;
                    weight3 = currentGeneration[induvidualID].weights[k].tile_weights[9].weight3;
                    weight4 = currentGeneration[induvidualID].weights[k].tile_weights[9].weight4;
                    bias = currentGeneration[induvidualID].weights[k].tile_weights[9].bias;
                    break;
                case flagpole:
                    weight1 = currentGeneration[induvidualID].weights[k].tile_weights[10].weight1;
                    weight2 = currentGeneration[induvidualID].weights[k].tile_weights[10].weight2;
                    weight3 = currentGeneration[induvidualID].weights[k].tile_weights[10].weight3;
                    weight4 = currentGeneration[induvidualID].weights[k].tile_weights[10].weight4;
                    bias = currentGeneration[induvidualID].weights[k].tile_weights[10].bias;
                    break;
                case used_q:
                    weight1 = currentGeneration[induvidualID].weights[k].tile_weights[11].weight1;
                    weight2 = currentGeneration[induvidualID].weights[k].tile_weights[11].weight2;
                    weight3 = currentGeneration[induvidualID].weights[k].tile_weights[11].weight3;
                    weight4 = currentGeneration[induvidualID].weights[k].tile_weights[11].weight4;
                    bias = currentGeneration[induvidualID].weights[k].tile_weights[11].bias;
                    break;
                }

                int camX = (int)input.distance;
                int tileDistance = camX / tile_size;
                int offset = camX % tile_size;
                Rectangle tile = { (float)(j * tile_size - offset), (float)(i * tile_size),
                                       (float)tile_size, (float)tile_size };

                float output = ((tile.x - input.mario.x) * weight1) + (input.mario.xVelocity * weight2) + ((tile.y - input.mario.y) * weight3) + (input.mario.yVelocity * weight4) + bias;

                if (k == 0) {
                    outputLeft += output;
                }
                else if (k == 1) {
                    outputRight += output;
                }
                else if (k == 2) {
                    outputJump += output;
                }
                else if (k == 3) {
                    outputSprint += output;
                }
                else if (k == 4) {
                    outputFireball += output;
                }
                
            }
        }

        // now I have to go through the enemies and items
        for (int i = 0; i < 17; i++) {
            if (input.activeEntities[i].alive == false) continue;

            float output = (((input.activeEntities[i].x - input.distance) - input.mario.x) * currentGeneration[induvidualID].weights[k].entity_weights[0].weight1)
                + (input.mario.xVelocity * currentGeneration[induvidualID].weights[k].entity_weights[0].weight2)
                + ((input.activeEntities[i].y - input.mario.y) * currentGeneration[induvidualID].weights[k].entity_weights[0].weight3)
                + (input.mario.yVelocity * currentGeneration[induvidualID].weights[k].entity_weights[0].weight4)
                + (input.activeEntities[i].xVelocity * currentGeneration[induvidualID].weights[k].entity_weights[0].weight5)
                + (input.activeEntities[i].yVelocity * currentGeneration[induvidualID].weights[k].entity_weights[0].weight6)
                + currentGeneration[induvidualID].weights[k].entity_weights[0].bias;

            if (k == 0) {
                outputLeft += output;
            }
            else if (k == 1) {
                outputRight += output;
            }
            else if (k == 2) {
                outputJump += output;
            }
            else if (k == 3) {
                outputSprint += output;
            }
            else if (k == 4) {
                outputFireball += output;
            }
        }

        for (int i = 0; i < 10; i++) {
            if (input.activeItems[i].alive == false) continue;
            int type;
            if (input.activeItems[i].type == mushroom) type = 1;
            if (input.activeItems[i].type == flower) type = 2;

            float output = (((input.activeItems[i].x - input.distance) - input.mario.x) * currentGeneration[induvidualID].weights[k].entity_weights[type].weight1)
                + (input.mario.xVelocity * currentGeneration[induvidualID].weights[k].entity_weights[type].weight2)
                + ((input.activeItems[i].y - input.mario.y) * currentGeneration[induvidualID].weights[k].entity_weights[type].weight3)
                + (input.mario.yVelocity * currentGeneration[induvidualID].weights[k].entity_weights[type].weight4)
                + (input.activeItems[i].xVelocity * currentGeneration[induvidualID].weights[k].entity_weights[type].weight5)
                + (input.activeItems[i].yVelocity * currentGeneration[induvidualID].weights[k].entity_weights[type].weight6)
                + currentGeneration[induvidualID].weights[k].entity_weights[type].bias;

            if (k == 0) {
                outputLeft += output;
            }
            else if (k == 1) {
                outputRight += output;
            }
            else if (k == 2) {
                outputJump += output;
            }
            else if (k == 3) {
                outputSprint += output;
            }
            else if (k == 4) {
                outputFireball += output;
            }
        }
    }
    Output output = { 0 };
    bool wantsLeft = outputLeft >= currentGeneration[induvidualID].thresholds[0];
    bool wantsRight = outputRight >= currentGeneration[induvidualID].thresholds[1];

    if (wantsLeft || wantsRight) {
        output.direction = outputLeft >= outputRight ? left : right;
    }
        
    if (outputJump >= currentGeneration[induvidualID].thresholds[2]) {
        output.jumping = true;
    }

    if (outputSprint >= currentGeneration[induvidualID].thresholds[3]) {
        output.sprinting = true;
    }
    if (outputFireball >= currentGeneration[induvidualID].thresholds[4]) {
        output.throwingFireball = true;
    }


    return output;
}

outputWrapper getAIActions(InputWrapper inputs) {
    outputWrapper outputs;
    for (int i = 0; i < 32; i++) {
        outputs.outputs[i] = thinkOnInputs(inputs.inputs[i], i);
    }
    return outputs;
}

void makeNewGeneration() {
    scoreAIholder scores[32] = { 0 };
    for (int i = 0; i < 32; i++) {
        scores[i].score = games[i].score;
        scores[i].id = i;
        currentGeneration[i].fitness = scores[i].score;
    }

    writeAIFiles();

    bool done = false;
    while (done == false) { // basic bubble sort to organize the AIs in order of fitness
        done = true;
        for (int i = 0; i < 31; i++) {
            if (scores[i].score < scores[i + 1].score) {
                scoreAIholder buffer = scores[i];
                scores[i] = scores[i + 1];
                scores[i + 1] = buffer;
                done = false;
            }
        }
    }
    long totalScore = 0;
    AImodel bestAIs[8] = { 0 };
    for (int i = 0; i < 8; i++) { // this puts the best 8 in an array for me to work with
        bestAIs[i] = currentGeneration[scores[i].id];
        bestAIs[i].fitness = scores[i].score;
        totalScore += scores[i].score;
    }

    srand((unsigned int)time(NULL)); // seed the random number generator
    int high = totalScore;
    int low = 0;

    for (int j = 0; j < 32; j++) {
        // generates a random number within the total scores gotten by the top 8;
        long parentSeed1 = ((int)rand() % (high - low + 1)) + low;
        long parentSeed2 = ((int)rand() % (high - low + 1)) + low;

        int parent1 = 0;
        int parent2 = 0;

        for (int i = 0; i < 8; i++) {
            parentSeed1 -= bestAIs[i].fitness;
            if (parentSeed1 <= 0) {
                parent1 = i;
                break;
            }
        }

        for (int i = 0; i < 8; i++) {
            parentSeed2 -= bestAIs[i].fitness;
            if (parentSeed2 <= 0) {
                parent2 = i;
                break;
            }
        }
        int mutateHigh = 15; // the chance of a mutation will be 1 in 15, or 5%
        int mutateLow = 0;
            
        int shouldMutate = 0;

        float randomLow = 0.7;
        float randomHigh = 1.4;

        // this is where the new AI will be placed, it will be moved to the currentGeneration array when it is finished 
        AImodel child = { 0 };

        for (int i = 0; i < 5; i++) {
            
            child.thresholds[i] = ((bestAIs[parent1].thresholds[i] +bestAIs[parent2].thresholds[i]) / 2);

            int shouldMutate = ((int)rand() % (mutateHigh - mutateLow + 1)) + mutateLow; 

            // this code generates a random multiplier between 0.9 and 1.1 to mutate the weight/threshhold
            if (shouldMutate == 1) { 
                float scale = (float)rand() / (float)RAND_MAX; // Produces a float from 0.0 to 1.0
                float random_num = randomLow + scale * (randomHigh - randomLow);
                child.thresholds[i] *= random_num; // mutates the number
            }
        }

        for (int i = 0; i < 5; i++) { // iterates through each weight set

            for (int k = 0; k < 12; k++) { // iterates through each of the tile weight sets
                child.weights[i].tile_weights[k].weight1 = (
                    (bestAIs[parent1].weights[i].tile_weights[k].weight1 
                    + bestAIs[parent2].weights[i].tile_weights[k].weight1) / 2);

                int shouldMutate = ((int)rand() % (mutateHigh - mutateLow + 1)) + mutateLow;

                // this code generates a random multiplier between 0.9 and 1.1 to mutate the weight/threshhold
                if (shouldMutate == 1) {
                    float scale = (float)rand() / (float)RAND_MAX; // Produces a float from 0.0 to 1.0
                    float random_num = randomLow + scale * (randomHigh - randomLow);
                    child.weights[i].tile_weights[k].weight1 *= random_num; // mutates the number
                }
            }

            for (int k = 0; k < 12; k++) { // iterates through each of the tile weight sets
                child.weights[i].tile_weights[k].weight2 = (
                    (bestAIs[parent1].weights[i].tile_weights[k].weight2
                        + bestAIs[parent2].weights[i].tile_weights[k].weight2) / 2);

                int shouldMutate = ((int)rand() % (mutateHigh - mutateLow + 1)) + mutateLow;

                // this code generates a random multiplier between 0.9 and 1.1 to mutate the weight/threshhold
                if (shouldMutate == 1) {
                    float scale = (float)rand() / (float)RAND_MAX; // Produces a float from 0.0 to 1.0
                    float random_num = randomLow + scale * (randomHigh - randomLow);
                    child.weights[i].tile_weights[k].weight2 *= random_num; // mutates the number
                }
            }

            for (int k = 0; k < 12; k++) { // iterates through each of the tile weight sets
                child.weights[i].tile_weights[k].weight3 = (
                    (bestAIs[parent1].weights[i].tile_weights[k].weight3
                        + bestAIs[parent2].weights[i].tile_weights[k].weight3) / 2);

                int shouldMutate = ((int)rand() % (mutateHigh - mutateLow + 1)) + mutateLow;

                // this code generates a random multiplier between 0.9 and 1.1 to mutate the weight/threshhold
                if (shouldMutate == 1) {
                    float scale = (float)rand() / (float)RAND_MAX; // Produces a float from 0.0 to 1.0
                    float random_num = randomLow + scale * (randomHigh - randomLow);
                    child.weights[i].tile_weights[k].weight3 *= random_num; // mutates the number
                }
            }

            for (int k = 0; k < 12; k++) { // iterates through each of the tile weight sets
                child.weights[i].tile_weights[k].weight4 = (
                    (bestAIs[parent1].weights[i].tile_weights[k].weight4
                        + bestAIs[parent2].weights[i].tile_weights[k].weight4) / 2);

                int shouldMutate = ((int)rand() % (mutateHigh - mutateLow + 1)) + mutateLow;

                // this code generates a random multiplier between 0.9 and 1.1 to mutate the weight/threshhold
                if (shouldMutate == 1) {
                    float scale = (float)rand() / (float)RAND_MAX; // Produces a float from 0.0 to 1.0
                    float random_num = randomLow + scale * (randomHigh - randomLow);
                    child.weights[i].tile_weights[k].weight4 *= random_num; // mutates the number
                }
            }

            for (int k = 0; k < 12; k++) { // iterates through each of the tile weight sets
                child.weights[i].tile_weights[k].bias = (
                    (bestAIs[parent1].weights[i].tile_weights[k].bias
                        + bestAIs[parent2].weights[i].tile_weights[k].bias) / 2);

                int shouldMutate = ((int)rand() % (mutateHigh - mutateLow + 1)) + mutateLow;

                // this code generates a random multiplier between 0.9 and 1.1 to mutate the weight/threshhold
                if (shouldMutate == 1) {
                    float scale = (float)rand() / (float)RAND_MAX; // Produces a float from 0.0 to 1.0
                    float random_num = randomLow + scale * (randomHigh - randomLow);
                    child.weights[i].tile_weights[k].bias *= random_num; // mutates the number
                }
            }

            // putting a lot of space herer just so i can find the different section


            for (int k = 0; k < 3; k++) { // iterates through each of the entity weight sets

                child.weights[i].entity_weights[k].weight1 = (
                    (bestAIs[parent1].weights[i].entity_weights[k].weight1
                        + bestAIs[parent2].weights[i].entity_weights[k].weight1) / 2);

                int shouldMutate = ((int)rand() % (mutateHigh - mutateLow + 1)) + mutateLow;

                // this code generates a random multiplier between 0.9 and 1.1 to mutate the weight/threshhold
                if (shouldMutate == 1) {
                    float scale = (float)rand() / (float)RAND_MAX; // Produces a float from 0.0 to 1.0
                    float random_num = randomLow + scale * (randomHigh - randomLow);
                    child.weights[i].entity_weights[k].weight1 *= random_num; // mutates the number
                }

                child.weights[i].entity_weights[k].weight2 = (
                    (bestAIs[parent1].weights[i].entity_weights[k].weight2
                        + bestAIs[parent2].weights[i].entity_weights[k].weight2) / 2);

                shouldMutate = ((int)rand() % (mutateHigh - mutateLow + 1)) + mutateLow;

                // this code generates a random multiplier between 0.9 and 1.1 to mutate the weight/threshhold
                if (shouldMutate == 1) {
                    float scale = (float)rand() / (float)RAND_MAX; // Produces a float from 0.0 to 1.0
                    float random_num = randomLow + scale * (randomHigh - randomLow);
                    child.weights[i].entity_weights[k].weight2 *= random_num; // mutates the number
                }

                child.weights[i].entity_weights[k].weight3 = (
                    (bestAIs[parent1].weights[i].entity_weights[k].weight3
                        + bestAIs[parent2].weights[i].entity_weights[k].weight3) / 2);

                shouldMutate = ((int)rand() % (mutateHigh - mutateLow + 1)) + mutateLow;

                // this code generates a random multiplier between 0.9 and 1.1 to mutate the weight/threshhold
                if (shouldMutate == 1) {
                    float scale = (float)rand() / (float)RAND_MAX; // Produces a float from 0.0 to 1.0
                    float random_num = randomLow + scale * (randomHigh - randomLow);
                    child.weights[i].entity_weights[k].weight3 *= random_num; // mutates the number
                }

                child.weights[i].entity_weights[k].weight4 = (
                    (bestAIs[parent1].weights[i].entity_weights[k].weight4
                        + bestAIs[parent2].weights[i].entity_weights[k].weight4) / 2);

                shouldMutate = ((int)rand() % (mutateHigh - mutateLow + 1)) + mutateLow;

                // this code generates a random multiplier between 0.9 and 1.1 to mutate the weight/threshhold
                if (shouldMutate == 1) {
                    float scale = (float)rand() / (float)RAND_MAX; // Produces a float from 0.0 to 1.0
                    float random_num = randomLow + scale * (randomHigh - randomLow);
                    child.weights[i].entity_weights[k].weight4 *= random_num; // mutates the number
                }

                child.weights[i].entity_weights[k].weight5 = (
                    (bestAIs[parent1].weights[i].entity_weights[k].weight5
                        + bestAIs[parent2].weights[i].entity_weights[k].weight5) / 2);

                shouldMutate = ((int)rand() % (mutateHigh - mutateLow + 1)) + mutateLow;

                // this code generates a random multiplier between 0.9 and 1.1 to mutate the weight/threshhold
                if (shouldMutate == 1) {
                    float scale = (float)rand() / (float)RAND_MAX; // Produces a float from 0.0 to 1.0
                    float random_num = randomLow + scale * (randomHigh - randomLow);
                    child.weights[i].entity_weights[k].weight5 *= random_num; // mutates the number
                }

                child.weights[i].entity_weights[k].weight6 = (
                    (bestAIs[parent1].weights[i].entity_weights[k].weight6
                        + bestAIs[parent2].weights[i].entity_weights[k].weight6) / 2);

                shouldMutate = ((int)rand() % (mutateHigh - mutateLow + 1)) + mutateLow;

                // this code generates a random multiplier between 0.9 and 1.1 to mutate the weight/threshhold
                if (shouldMutate == 1) {
                    float scale = (float)rand() / (float)RAND_MAX; // Produces a float from 0.0 to 1.0
                    float random_num = randomLow + scale * (randomHigh - randomLow);
                    child.weights[i].entity_weights[k].weight6 *= random_num; // mutates the number
                }

                child.weights[i].entity_weights[k].bias = (
                    (bestAIs[parent1].weights[i].entity_weights[k].bias
                        + bestAIs[parent2].weights[i].entity_weights[k].bias) / 2);

                shouldMutate = ((int)rand() % (mutateHigh - mutateLow + 1)) + mutateLow;

                // this code generates a random multiplier between 0.9 and 1.1 to mutate the weight/threshhold
                if (shouldMutate == 1) {
                    float scale = (float)rand() / (float)RAND_MAX; // Produces a float from 0.0 to 1.0
                    float random_num = randomLow + scale * (randomHigh - randomLow);
                    child.weights[i].entity_weights[k].bias *= random_num; // mutates the number
                }
            }
        }

        currentGeneration[j] = child;
    }
}