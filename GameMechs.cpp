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

void GameMechs::incrementScore()
{
    score++;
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
void GameMechs::generateFood(const objPos& blockOff)
{
    int xRange = boardSizeX;
    int yRange = boardSizeY;

    while(true)
    {
        //random position inside border
        int randX = (rand() % (xRange - 2)) + 1;
        int randY = (rand() % (yRange - 2)) + 1;

        // do not spawn on the blocked position (player head)
        if (blockOff.pos != nullptr &&
            randX == blockOff.pos->x &&
            randY == blockOff.pos->y)
        {
            continue;
        }

        // set food position and symbol
        food.setObjPos(randX, randY, 'O');  // or any symbol you like

        break;
    }
}

objPos GameMechs::getFoodPos() const
{
    return food;    // returns a copy
}