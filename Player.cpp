#include "Player.h"


Player::Player(GameMechs* thisGMRef)
{
    mainGameMechsRef = thisGMRef;
    myDir = RIGHT;

    int boardX = mainGameMechsRef->getBoardSizeX();
    int boardY = mainGameMechsRef->getBoardSizeY();

    playerPos.setObjPos(boardX / 2, boardY / 2, '*'); // start in centre


    // more actions to be included
}


Player::~Player()
{
    // delete any heap members here
}

void Player::getPlayerPos(objPos &returnPos) const
{
    // return the reference to the playerPos arrray list
    returnPos = playerPos;
}

void Player::updatePlayerDir()
{
    // PPA3 input processing logic    
    char input = mainGameMechsRef->getInput();

    if (input != 0)
    {
        switch (input)
        {
        case 'W':
        case 'w':
            if (myDir != DOWN) myDir = UP;
            break;

        case 'A':
        case 'a':
            if (myDir != RIGHT) myDir = LEFT;
            break;

        case 'S':
        case 's':
            if (myDir != UP) myDir = DOWN;
            break;

        case 'D':
        case 'd':
            if (myDir != LEFT) myDir = RIGHT;
            break;

        default:
            break;
        }

        mainGameMechsRef->clearInput();
    }
}

void Player::movePlayer()
{
    // PPA3 Finite State Machine logic
    switch (myDir)
    {
    case UP:
        playerPos.pos->y -= 1;
        break;
    case LEFT:
        playerPos.pos->x -= 1;
        break;
    case DOWN:
        playerPos.pos->y += 1;
        break;
    case RIGHT:
        playerPos.pos->x += 1;
        break;
    case STOP:
    default:
        return;
    }

    int width  = mainGameMechsRef->getBoardSizeX();
    int height = mainGameMechsRef->getBoardSizeY();

    if (playerPos.pos->x >= width - 1){
        playerPos.pos->x = 1;
    } else if (playerPos.pos->x <= 0) {
        playerPos.pos->x = width - 2;
    } else if (playerPos.pos->y >= height - 1) {
        playerPos.pos->y = 1;
    } else if (playerPos.pos->y <= 0) {
        playerPos.pos->y = height - 2;
    }
}

// More methods to be added