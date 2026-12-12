#include "raylib.h"
#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>

#include "game.h"       
#define MAP1_1_IMPLEMENTATION
#include "map1_1.h"
#include "prototypes.h"
#include "gameState.h"
#include "aiStructs.h"

gameState games[32] = { 0 };


Entity activeEntities[17] = { 0 };
Entity activeItems[10] = { 0 };

int activeItemsSize = 0;

Entity mario = { player, 50, 0.0f, 192, 0.0f, true, true };

// okay, so the is 30 frames per second, adn there is supposed to be 160 seconds, so there is 30*160 (4800) frames until the end of the game
int timeRemaining = 4800;

float distance = 0.0f;
long score = 0;
bool paused = false;
bool finished = false;

//fucntion prototypes
outputWrapper getAIActions(Inputs input[32]);
InputWrapper getInputs(void);
// game logic
void applyMarioEnemyCollisions(gameState *currentGame);
void stateInit();
void endScreen();
void scoring();
void checkForDeath(gameState *currentGame);

int main(void)
{
    
    bool fileRecived = false;
    while (!fileRecived) {
        printf("Please input the folder path to the file you wish to access.\n");
        char filePath[256];
        fgets(filePath, sizeof(filePath), stdin);
        filePath[strcspn(filePath, "\n")] = '\0';
        if (filePath[0] == '\0') {
            populateFirstGeneration();
            fileRecived = true;
        }
        else {
            readAIFiles(filePath);
            fileRecived = true;
        }
    }
    initAiFiles();
    InitWindow(2048, 896, "MarioAI - - By Xavier Hekle");
    extern tiles map1_1[MAP1_1_HEIGHT][MAP1_1_WIDTH];

    loadTextures();
    stateInit();

    bool fastForward = false;
    bool headlessMode = false;

    while (!WindowShouldClose()) {

        if (IsKeyPressed(KEY_F)) {
            fastForward = !fastForward;
        }

        if (IsKeyPressed(KEY_H)) {
            headlessMode = !headlessMode;
        }

        if (!fastForward) {
            WaitTime(1.0 / 30.0);
        }

        for (int i = 0; i < 32; i++) {
            if (!games[i].paused) {
                InputWrapper inputs = getInputs();
                outputWrapper actions;
                actions = getAIActions(&inputs);
                games[i].timeRemaining--;

                applyMarioPhysics(map1_1, &games[i], actions.outputs[i]);
                applyEnemyPhysics(map1_1, &games[i]);
                applyItemPhysics(map1_1, &games[i]);
                applyMarioEnemyCollisions(&games[i]);
                applyMarioItemCollisions(&games[i]);
                fireBallMath(map1_1, &games[i], actions.outputs[i]);
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        for (int i = 0; i < 32; i++) {
            if (!headlessMode) {
                DrawRectangle(games[i].gameX, games[i].gameY, 256, 224, SKYBLUE);
                renderMap(&games[i]);
                renderMario(&games[i]);
                renderEnemies(&games[i]);
                renderItems(&games[i]);
                renderFireballs(&games[i]);
                scoring(games[i]);
            }
            checkForDeath(&games[i]);
            endScreen(games[i]);
        }

        EndDrawing();

        bool gameDone = true;
        for (int i = 0; i < 32; i++) {
            if (games[i].mario.alive == true) {
                gameDone = false;
            }
        }

        if (gameDone) {
            makeNewGeneration();
            memset(games, 0, sizeof(games));
            stateInit();
        }
    }

    CloseWindow();
    return 0;
}

void scoring(gameState currentGame) {
    DrawText(TextFormat("Score: %ld", currentGame.score), 10 + currentGame.gameX, 10 + currentGame.gameY, 10, WHITE);
    int secondsRemaining = (int)(currentGame.timeRemaining / 30.0);
    DrawText(TextFormat("Time remaining: %i", secondsRemaining), 10 + currentGame.gameX, 25 + currentGame.gameY, 10, WHITE);
}

void endScreen(gameState currentGame) {
    if (currentGame.finished) {
        DrawRectangle(currentGame.gameX, currentGame.gameY, 275, 275, BLACK);
        DrawText("Total Score:", 70 + currentGame.gameX, 110 + currentGame.gameY, 20, WHITE);
        DrawText(TextFormat("%ld", currentGame.score), 70 + currentGame.gameX, 135 + currentGame.gameY, 20, WHITE);
    }
    
}

void finish(gameState *currentGame) {
    currentGame->paused = true;
    if (currentGame->mario.y < 64) {
        currentGame->score += 5000;
    }
    else if (currentGame->mario.y < 96 || currentGame->mario.y > 64) {
        currentGame->score += 2000;
    }
    else if (currentGame->mario.y < 128 || currentGame->mario.y > 96) {
        currentGame->score += 800;
    }
    else if (currentGame->mario.y < 160 || currentGame->mario.y > 128) {
        currentGame->score += 400;
    }
    else {
        currentGame->score += 100;
    }
    
    currentGame->score += (currentGame->timeRemaining / 12) * 50;
    currentGame->finished = true;
}

void stateInit () {
    for (int i = 0; i < 32; i++) {
        games[i].timeRemaining = 4800;
        games[i].gameX = ((i % 8) * 256); // the location of the game's display
        games[i].gameY = (int)(i / 8) * 224;
        games[i].id = i;

        games[i].score = 0;
        games[i].paused = false;

        games[i].mario.type = player;
        games[i].mario.x = 50;
        games[i].mario.y = 192;
        games[i].mario.xVelocity = 0.0f;
        games[i].mario.yVelocity = 0.0f;
        games[i].mario.alive = true;
        games[i].mario.isGrounded = true;

        games[i].marioDirect = right;
        games[i].mario_level = 1;
        games[i].paused = false;
        games[i].finished = false;

        games[i].posX = 0.0f;
        games[i].posY = 0.0f;
        games[i].posReady = false;
        games[i].prevJump = false;     // jump has to be pressed again to jump again, like the original
        games[i].jumpCut = false;      // jump button was let go while rising
        games[i].runningSpeed = false; // set once mario is going fast enough to "run"
        games[i].runTimer = 0;         // run speed limit sticks around for a few frames after letting go of run
        games[i].holdGravity = 0.50f;  // gravity while rising and holding jump (depends on the jump)
        games[i].fallGravity = 1.75f;  // gravity when falling or when jump is let go (depends on the jump)
        // activeEntities, fireballs and activeItems should be automatically be empty
        for (int j = 0; j < 17; j++) {
            games[i].mapEnemies[j] = map1_1Enemies[j];
        }
        for (int j = 0; j < MAP1_1_HEIGHT; j++) {
            for (int k = 0; k < MAP1_1_WIDTH; k++) {
                games[i].map[j][k] = map1_1[j][k];
            }
        }
        
    }
}

InputWrapper getInputs(void) {
    InputWrapper allInputs;

    for (int i = 0; i < 32; i++) {
        int camX = (int)games[i].distance;
        int tileDistance = camX / tile_size;
        int offset = camX % tile_size;
        for (int j = 0; j < MAP1_1_HEIGHT; j++) {
            for (int k = 0; k <= VIEW_COLS; k++) {
                if (k + tileDistance > MAP1_1_WIDTH) continue;
                int mapCol = j + tileDistance;
                allInputs.inputs[i].visibleMap[j][k] = games[i].map[j][k + tileDistance];
            }
        }

        for (int j = 0; j < 17; j++) {
            allInputs.inputs[i].activeEntities[j] = games[i].activeEntities[j];
        }

        for (int j = 0; j < 10; j++) {
            allInputs.inputs[i].activeItems[j] = games[i].activeItems[j];
        }

        allInputs.inputs[i].distance = games[i].distance;
        allInputs.inputs[i].mario = games[i].mario;
    }

    return allInputs;
}
