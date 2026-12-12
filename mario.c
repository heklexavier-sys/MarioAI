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
#include "aiStructs.h"



// this is supposed to have the Original Super Mario Bros. physics, converted for 30 FPS.
// The NES runs at 60 FPS, and one of our frames is two of its frames, so:
//   speeds (pixels per frame)           are doubled
//   accelerations (pixels per frame^2)  are quadrupled (doubled, then squared)
// Every number below is the original ROM value times 2 or times 4.
// oh, and bx my y/x vals for mario are ints, I got to do math here in floats to hold subpixels (which is what the origional mario used)
// not the MOST accurate, but whatever

// this does all the math for mario himself, jumping, skidding, button inputs.
void applyMarioPhysics(tiles map[MAP1_1_HEIGHT][MAP1_1_WIDTH], gameState *currentGame, Output controls) {
    if (currentGame->posReady == false) { currentGame->posX = (float)currentGame->mario.x; currentGame->posY = (float)currentGame->mario.y; currentGame->posReady = true; }

    bool jumpHeld = controls.jumping;
    bool justJumped = false;
    if (jumpHeld) {
        // also, the whole tihng is running at 30fps (saving cpu) so most physics have been squared/doubled
        // I still tried my best to make this canon to the origional super mario's physics, so there is plenty of magic numbers
        if (currentGame->mario.isGrounded && currentGame->prevJump == false) {
            // doesn't matter what direction mario is funning in, so FASBF it!
            float abs_vx = fabsf(currentGame->mario.xVelocity);

            // There are 3 kinds of jump, picked by how fast mario is moving when he leaves the ground,
            // and the kind stays the same for the whole jump. (The original picks one of these
            // with its speed thresholds 16 and 25, doubled here for 30fps)
            // I KNOW, these numbers are awful. But, mario has some awful magic numbers in them.
            float jump_speed;
            if (abs_vx >= 3.125f) { // sprinting jump
                jump_speed = 10.0f; currentGame->holdGravity = 0.625f;   currentGame->fallGravity = 2.25f;
            }
            else if (abs_vx >= 2.0f) { // walking jump
                jump_speed = 8.0f;  currentGame->holdGravity = 0.46875f; currentGame->fallGravity = 1.5f;
            }
            else { // standing jump
                jump_speed = 8.0f;  currentGame->holdGravity = 0.50f;    currentGame->fallGravity = 1.75f;
            }

            // Raylib screen coordinates point DOWN, so upward velocity must be negative
            currentGame->mario.yVelocity = -jump_speed;
            currentGame->mario.isGrounded = false;
            currentGame->jumpCut = false;
            justJumped = true;
        }


    }
    currentGame->prevJump = jumpHeld;
    if (!justJumped && currentGame->mario.isGrounded) {
        // walking off a ledge always uses the standard fall gravity
        currentGame->holdGravity = 0.50f;
        currentGame->fallGravity = 1.75f;
    }
    float gravity = currentGame->fallGravity; // Default to the heavy "Not Hold / Falling" gravity

    // If Mario is still rising (velocity is negative)
    if (currentGame->mario.yVelocity < 0.0f) {

        // Check if the player is actively holding the jump button
        if (controls.jumping && currentGame->jumpCut == false) {

            // Select the holding gravity based on Mario's horizontal velocity
            // (it was picked when the jump started, see above)
            gravity = currentGame->holdGravity;
        }
        else {
            // If they let go of the button early, it skips this and stays at the fall gravity!
            // and, like the original, it stays that way for the rest of the jump
            currentGame->jumpCut = true;
        }
    }

    // wow! I did all the y-gravity stuff! now i just have to do the x-position physics! 
    // This will be much easier, I'm almost done!
    // Huh?
    // What do you mean skidding?
    // Oh boy...

    // yay funny constants
    bool runHeld = controls.sprinting; // run key is m
    if (runHeld) currentGame->runTimer = 5;       // 10 frames in the original
    else if (currentGame->runTimer > 0) currentGame->runTimer--;
    float max_speed = (currentGame->runTimer > 0) ? 5.00f : 3.00f;
    float accel_rate = (currentGame->runTimer > 0) ? 0.2227f : 0.1484f;
    //  got to do such funny math to everything cuz i cut the frame rate in half
    // (the ROM stores acceleration as 0x98 = 152/256 of a subpixel, which is 0.0371 pixels per frame^2.
    //  Times 4 for 30fps that is 0.1484
    // my god these numbers are awful
    float friction = currentGame->runningSpeed ? 0.2031f : 0.1484f;
    //  it's 0xD0 doubled, times 4. Skidding doubles the acceleration.
    //  A slow skid is 0x98 doubled instead, which is 0.2969
    float skid_brake = currentGame->runningSpeed ? 0.40625f : 0.2969f;

    // Read Player Directions
    // What do i do if they're pressing both? I dont know
    // actually, on close inpection, moving right will overpower moving left
    // thats an if statement a little further down
    
    bool pressing_left;
    bool pressing_right;
    if (controls.direction == right) {
        pressing_right = true;
        pressing_left = false;
    }
    else {
        pressing_right = false;
        pressing_left = true;
    }

    // In the air, acceleration depends on how fast mario already is, and there is no friction
    if (!currentGame->mario.isGrounded) {
        accel_rate = (fabsf(currentGame->mario.xVelocity) < 3.125f) ? (currentGame->runningSpeed ? 0.2031f : 0.1484f) : 0.2227f;
        skid_brake = accel_rate * 2.0f;
    }

    if (pressing_right) {
        if (currentGame->mario.xVelocity < 0.0f) {
            // Mario is sliding to a halt to change directions
            currentGame->mario.xVelocity += skid_brake;
        }
        else {
            // Normal acceleration
            currentGame->mario.xVelocity += accel_rate;
        }
    }
    else if (pressing_left) {
        if (currentGame->mario.xVelocity > 0.0f) {
            // Mario is sliding to a halt to change directions
            currentGame->mario.xVelocity -= skid_brake;
        }
        else {
            // Normal acceleration
            currentGame->mario.xVelocity -= accel_rate;
        }
    }
    else if (currentGame->mario.isGrounded) {
        // Decelerate smoothly when no keys are pressed
        if (currentGame->mario.xVelocity > 0.0f) {
            currentGame->mario.xVelocity -= friction;
            if (currentGame->mario.xVelocity < 0.0f) currentGame->mario.xVelocity = 0.0f; // Prevent overshooting zero
        }
        else if (currentGame->mario.xVelocity < 0.0f) {
            currentGame->mario.xVelocity += friction;
            if (currentGame->mario.xVelocity > 0.0f) currentGame->mario.xVelocity = 0.0f;
        }
    }
    else {
        if (currentGame->mario.xVelocity > 0.0f) {
            currentGame->mario.xVelocity -= friction / 2;
            if (currentGame->mario.xVelocity < 0.0f) currentGame->mario.xVelocity = 0.0f; // Prevent overshooting zero
        }
        else if (currentGame->mario.xVelocity < 0.0f) {
            currentGame->mario.xVelocity += friction / 2;
            if (currentGame->mario.xVelocity > 0.0f) currentGame->mario.xVelocity = 0.0f;
        }
    }

    // Hard clamp horizontal velocity
    // (only while run is held, otherwise the walking limit can be coasted past, like the original)
    if (currentGame->runTimer > 0 || pressing_right) { if (currentGame->mario.xVelocity > max_speed)  currentGame->mario.xVelocity = max_speed; }
    if (currentGame->runTimer > 0 || pressing_left) { if (currentGame->mario.xVelocity < -max_speed) currentGame->mario.xVelocity = -max_speed; }

    // running speed is 28 subpixels per frame in the original, doubled for 30fps
    if (fabsf(currentGame->mario.xVelocity) >= 3.5f) currentGame->runningSpeed = true;
    else if ((pressing_right && currentGame->mario.xVelocity > 0.0f) || (pressing_left && currentGame->mario.xVelocity < 0.0f)) currentGame->runningSpeed = false;

    // Update X Position
    currentGame->posX += currentGame->mario.xVelocity;
    if (currentGame->posX < 0) {                  // can't walk back off the left of the screen
        currentGame->posX = 0;
        currentGame->mario.xVelocity = 0;
    }

    // One camera position for everything: drawing and collision both use these
    // imma also use this technique to render enemies
    int camX = (int)currentGame->distance;
    int tileDistance = camX / tile_size;
    int offset = camX % tile_size;

    for (int i = 0; i < MAP1_1_HEIGHT; i++) {
        for (int j = 0; j <= VIEW_COLS; j++) {
            int mapCol = j + tileDistance;
            if (mapCol >= MAP1_1_WIDTH) continue;
            if (currentGame->map[i][mapCol] == air || currentGame->map[i][mapCol] == coin) continue;

            Rectangle tileRect = { (float)(j * tile_size - offset), (float)(i * tile_size),
                                   (float)tile_size, (float)tile_size };

            Rectangle marioRect = { currentGame->posX, currentGame->posY, 16.0f, 16.0f };
            if (currentGame->mario_level > 1) {
                marioRect.height = 32.0f;
            }
            
            if (CheckCollisionRecs(marioRect, tileRect)) {
                if (currentGame->mario.xVelocity > 0) {
                    currentGame->posX = tileRect.x - 16.0f; // Snap left of wall
                }
                else if (currentGame->mario.xVelocity < 0) {
                    currentGame->posX = tileRect.x + tileRect.width; // Snap right of wall
                }
                if (currentGame->map[i][mapCol] == flagpole) {
                    finish(currentGame);
                }
                currentGame->mario.xVelocity = 0;
            }
        }
    }

    // Scroll the world here (not in the draw code) so the map, hitboxes and Mario
    // are all updated together. Mario keeps his world position: he moves back by
    // exactly as much as the camera moves forward.
    if (currentGame->posX > SCROLL_X) {
        float shift = currentGame->posX - SCROLL_X;
        float max_distance = (float)((MAP1_1_WIDTH - VIEW_COLS) * tile_size);
        if (currentGame->distance + shift > max_distance) shift = max_distance - currentGame->distance;
        currentGame->distance += shift;
        currentGame->score += shift; // this way score is always distance
        currentGame->posX -= shift;
    }

    // Camera may have moved, so recompute before the vertical pass
    camX = (int)currentGame->distance;
    tileDistance = camX / tile_size;
    offset = camX % tile_size;

    // UPDATE Y POSITION & CHECK VERTICAL COLLISIONS
    currentGame->posY += currentGame->mario.yVelocity;
    currentGame->mario.isGrounded = false; // Assume falling until a floor catches us

    for (int i = 0; i < MAP1_1_HEIGHT; i++) {
        for (int j = 0; j <= VIEW_COLS; j++) {
            int mapCol = j + tileDistance;
            if (mapCol >= MAP1_1_WIDTH) continue;
            if (currentGame->map[i][mapCol] == air || currentGame->map[i][mapCol] == coin) continue;

            Rectangle tileRect = { (float)(j * tile_size - offset), (float)(i * tile_size),
                                   (float)tile_size, (float)tile_size };
            Rectangle marioRect = { currentGame->posX, currentGame->posY, 16.0f, 16.0f };
            if (currentGame->mario_level > 1) {
                marioRect.height = 32.0f;
            }
            // yay raylib has it's own collision check
            if (CheckCollisionRecs(marioRect, tileRect)) {
                if (currentGame->mario.yVelocity > 0) {
                    if (currentGame->mario_level == 1) {
                        currentGame->posY = tileRect.y - 16.0f; // Land on floor
                    }
                    else {
                        currentGame->posY = tileRect.y - 32.0f;
                    }
                    currentGame->mario.isGrounded = true;
                    currentGame->mario.yVelocity = 0;
                }
                else { // Clipping the LEFT edge of the block
                    if (currentGame->mario.x + 16 > tileRect.x && currentGame->mario.x + 16 <= tileRect.x + 4) {
                        // because I want the nudging the original super mario has,
                        // I have to do all of the collision checks myself, which sucks
                        currentGame->posX = tileRect.x - 16; // Nudge Mario left
                    }
                    //  Clipping the RIGHT edge of the block
                    else if (currentGame->mario.x < tileRect.x + 16 && currentGame->mario.x >= tileRect.x + 16 - 4) {
                        currentGame->posX = tileRect.x + 16; // Nudge Mario right
                    }
                    // 3. Solid head-on hit (more than 4 pixels into the block)
                    else if (currentGame->mario.x < tileRect.x + 16 && currentGame->mario.x >= tileRect.x || currentGame->mario.x + 16 < tileRect.x + 16 && currentGame->mario.x + 16 >= tileRect.x) {
                        currentGame->posY = tileRect.y + tileRect.height; // Stop at ceiling
                        currentGame->mario.yVelocity = 0; // Reset upward velocity
                        doCollision(i, mapCol, currentGame);
                    }
                }
            }
        }
    }

    // Apply the selected gravity to your Y velocity
    currentGame->mario.yVelocity += gravity;

    // Make sure mario cant fall too fast so he dont glitch through stuff
    // I mean, I can still totally glitch through stuff in super mario, but whatever
    if (currentGame->mario.yVelocity > 8.0f) {
        currentGame->mario.yVelocity = 8.0f;
    }

    currentGame->mario.x = currentGame->posX;   // copy for drawing (rounds down if these are ints, which is fine. This is fine.)
    currentGame->mario.y = currentGame->posY;

    if (currentGame->mario.xVelocity > 0) {
        currentGame->marioDirect = right;
    }
    else if (currentGame->mario.xVelocity < 0) {
        currentGame->marioDirect = left;
    }
}

// I'm going to need a proper death function later, but for now this works
void checkForDeath(gameState *currentGame) {
    if (currentGame->mario.y > 256 || currentGame->mario_level < 1) {
        currentGame->mario.alive = false;
    }
    if (currentGame->timeRemaining <= 0) {
        currentGame->mario.alive = false;
    }
    if (currentGame->mario_level <= 0) {
        currentGame->mario.alive = false;
    }
    if (currentGame->mario.alive == false) {
        currentGame->score;
        currentGame->paused = true;
        DrawRectangle(currentGame->gameX, currentGame->gameY, 256, 224, BLACK);
        DrawText("Game Over", currentGame->gameX + 70, currentGame->gameY + 110, 20, WHITE);
        DrawText("Total Score:", currentGame->gameX + 70, currentGame->gameY + 135, 20, WHITE);
        DrawText(TextFormat("%ld", currentGame->score), currentGame->gameX + 70, currentGame->gameY + 160, 20, WHITE);
    }
}

// this covers everything fireball
// incuding collisions, so I need the map passed
void fireBallMath(tiles map[MAP1_1_HEIGHT][MAP1_1_WIDTH], gameState *currentGame, Output controls) {
    if (controls.throwingFireball) {
        // I have to spawn a fireball, at mario's position
        if (currentGame->mario_level == 3) {
            for (int i = 0; i < 2; i++) {
                if (currentGame->fireBalls[i].alive == true) {
                    continue;
                }

                currentGame->fireBalls[i].alive = true;
                currentGame->fireBalls[i].x = currentGame->mario.x + currentGame->distance; // assign it the world position
                if (currentGame->marioDirect == left) {
                    currentGame->fireBalls[i].xVelocity = -3;
                }
                else {
                    currentGame->fireBalls[i].xVelocity = 3;
                }
                
                currentGame->fireBalls[i].y = currentGame->mario.y + tile_size;
                currentGame->fireBalls[i].yVelocity = 0.0f;
                break;
            }
        }
    }

    static int fireball_spawn_frame[2] = { 0, 0 };

    // I got to move the fireball. It's never going to be still, if it hits a wall it's done
    for (int k = 0; k < 2; k++) {
        if (currentGame->fireBalls[k].alive != true) continue;
        // physics and ground collisions
        currentGame->fireBalls[k].x += currentGame->fireBalls[k].xVelocity;
        currentGame->fireBalls[k].y += currentGame->fireBalls[k].yVelocity;

        if (currentGame->fireBalls[k].y > 300) {
            currentGame->fireBalls[k].alive = false;
            continue;
        }

        currentGame->fireBalls[k].yVelocity += 1.5; // gravity
        if (currentGame->fireBalls[k].yVelocity > 8) {
            currentGame->fireBalls[k].yVelocity = 8;
        }


        int camX = (int)currentGame->distance;
        int tileDistance = camX / tile_size;
        int offset = camX % tile_size;

        Rectangle fireBallRect = { currentGame->fireBalls[k].x - currentGame->distance, currentGame->fireBalls[k].y, 8, 8 };

        for (int i = 0; i < MAP1_1_HEIGHT; i++) {
            for (int j = 0; j <= VIEW_COLS; j++) {
                int mapCol = j + tileDistance;
                if (mapCol >= MAP1_1_WIDTH) continue;
                if (map[i][mapCol] == air || map[i][mapCol] == coin) continue;

                Rectangle tileRect = { (float)(j * tile_size - offset), (float)(i * tile_size), (float)tile_size, (float)tile_size };

                if (CheckCollisionRecs(fireBallRect, tileRect)) {
                    // Only bounce once - after bouncing, die on next collision
                    if (currentGame->fireBalls[k].yVelocity > 0) {
                        currentGame->fireBalls[k].y = tileRect.y - 8.0f;
                        currentGame->fireBalls[k].yVelocity = -6;
                    } else {
                        // Any other collision kills it
                        currentGame->fireBalls[k].alive = false;
                    }
                    break;
                }
            }
            if (!currentGame->fireBalls[k].alive) break;
        }

        if (!currentGame->fireBalls[k].alive) continue;

        // enemy to fireball collisions
        for (int i = 0; i < 17; i++) {
            if (currentGame->activeEntities[i].alive != true) continue;
            Rectangle enemyRect = { (float)currentGame->activeEntities[i].x - currentGame->distance, (float)currentGame->activeEntities[i].y, tile_size, tile_size };

            if (CheckCollisionRecs(fireBallRect, enemyRect)) {
                currentGame->fireBalls[k].alive = false;
                currentGame->activeEntities[i].alive = false;
                break;
            }
        }
    }
}