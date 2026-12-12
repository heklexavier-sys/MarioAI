# MarioAI
This is my first attempt at a neural network. The idea is that the network will play Super Mario.

The Mario game is made by me, specifically so that it uses less cpu power, and so that it is easier to pass values from the AI to the game and vice versa.
The AI is in itself pretty basic. It has weight sets (weight1, 2, 3, 4, and a bias, though if it is an entity there is 6 weights as I have to account for velocities) for each possible tile or entity, being bricks, q_blocks, etc.
Some things to not is that the AI can tell the difference between q blocks, and can see some things like the invisible 1up in 1-1, because I am feeding the data directly from the map data, not how the map is rendered.
Each of these weights is used in the calculation for an output, which is a float. Each output is added to the float, and if the float is past a certain threshold (which is also specific to each AI model) the AI will decide to do that action.
The AI runs through each input for each output (I.E. if there is 3 outputs, and 3 inputs, it will do 9 processes), which I feel is not the most efficient way to do things and will be looking into more efficient methods later.
The math behind each neuron for tiles is 
"((tile.x - mario.x) * w1) + (mario.xVelocity * w2)) + ((tile.y - mario.y) * w3) + (mario.yVelocity * w4) + bias"
And for entities it is 
"((entity.x - mario.x) * w1) + (mario.xVelocity * w2) + ((entity.y - mario.y) * w3) + (mario.yVelocity * w4) + (entity.xVelocity * w5) + (entity.yVelocity * w6) + bias"
I believe that everything should be relative to the Mario, because that is what the AI is controlling. However, you may have noticed that with this simple neural system, the AI is unable to think ahead, and is instead just working on reflexes.
Running the network, there is 32 of them running simultaneously, which does not seem to slow down the game to much of a degree even with one core. (I am actually capable of speeding the game up, I have a setup that can remove the time between frames so that the game can run at double the original speed, even with 32 networks running, on just one core)
The reason for the 32 running networks at once is that I am doing the evolutionary (or genetic) reinforcement for the training of the network. 
At the end of every network's run (from death, completion, or timing out) the best 8 are separated, and then they are used to repopulate the next 32
The fitness of the AI is determined by the score they get in the game, which has been modified to also give bonus score for the progress the Mario has mad in the level (I just add distance to score) so that the AI doesn't get stuck at the very beginning.
The actual repopulation is done with a lot of randomness, fist the program chooses 2 "parents" from the top 8 with a random number, with some weight being added to the better of the 8. Then, it combines each of the weights and adds the two parent's weights/bias'/thresholds together and divides by 2.
There is a chance of a mutation, it is a number that I will likely be changing quite a bit in the future so optimize the AI's learning, but it is currently a 1 in 15 chance for mutation. The mutation will then randomly generated to be between another changing number, but it is currently between 0.7 and 1.4, which is then applied to the weight as a multiplier.
A thing to note is how I have to had to change the mutation rate. It was originally mutating only 1 in 20 times, and the mutation strength was 0.9 to 1.1, and the network's weights ended up being all the same, and the learning rate repeatedly plateaued.
The AIs runs entirely on RAM, but after a generation is completed, I put it into stable storage, each folder has 32 of them, the population size, and the folders are put in a bigger folder that houses each generation that was run that time (the program automatically makes and runs a new generation)
