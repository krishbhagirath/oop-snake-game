#include "GameMechs.h"

GameMechs::GameMechs()
{
    input     = 0;
    exitFlag  = false;
    loseFlag  = false;
    score     = 0;

    boardSizeX = 20;
    boardSizeY = 10; 
}

GameMechs::GameMechs(int boardX, int boardY)
{
    input     = 0;
    exitFlag  = false;
    loseFlag  = false;
    score     = 0;

    boardSizeX = boardX;
    boardSizeY = boardY;
}

// do you need a destructor?

bool GameMechs::getExitFlagStatus() const
{
    return exitFlag;
}

bool GameMechs::getLoseFlagStatus() const
{
    return loseFlag;
}
    

char GameMechs::getInput() const
{
    return input;
}

int GameMechs::getScore() const
{
    return score;
}

void GameMechs::incrementScore(int amount)
{
    score += amount;
}
int GameMechs::getBoardSizeX() const
{
    return boardSizeX;
}

int GameMechs::getBoardSizeY() const
{
    return boardSizeY;
}


void GameMechs::setExitTrue()
{
    exitFlag = true;
}

void GameMechs::setLoseFlag()
{
    loseFlag = true;
}

void GameMechs::setInput(char this_input)
{
    input = this_input;
}

void GameMechs::clearInput()
{
    input = 0;
}

// More methods should be added here

//Food methods (Iteration 2B)

// bonus: Multi-food generation
void GameMechs::generateFood(const objPosArrayList& blockOffList)
{
    const int NUM_FOOD = 5; // or any >= 2
    food.generateFood(blockOffList, boardSizeX, boardSizeY, NUM_FOOD);
}

const objPosArrayList* GameMechs::getFoodList() const
{
    return food.getFoodList();
}
