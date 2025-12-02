#include "Player.h"


Player::Player(GameMechs* thisGMRef)
{
    mainGameMechsRef = thisGMRef;
    myDir = RIGHT;

    playerPosList = new objPosArrayList();

    int boardX = mainGameMechsRef->getBoardSizeX();
    int boardY = mainGameMechsRef->getBoardSizeY();

    objPos head(boardX / 2, boardY / 2, '*'); //
    playerPosList->insertHead(head);

    // more actions to be included
}


Player::~Player()
{
    // delete any heap members here
    delete playerPosList;
    playerPosList = nullptr;
}

void Player::getPlayerPos(objPos &returnPos) const
{
    // return the reference to the playerPos arrray list
    returnPos = playerPosList->getHeadElement();
}

objPosArrayList* Player::getPlayerPosList() const
{
    return playerPosList;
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
    //If stopped, do nothing
    if (myDir == STOP) return;

    // Get current head segment
    objPos head = playerPosList->getHeadElement();
    int newX = head.pos->x;
    int newY = head.pos->y;

    switch (myDir)
    {
    case UP:
        newY -= 1;
        break;
    case LEFT:
        newX -= 1;
        break;
    case DOWN:
        newY += 1;
        break;
    case RIGHT:
        newX += 1;
        break;
    case STOP:
    default:
        return;
    }

    int width  = mainGameMechsRef->getBoardSizeX();
    int height = mainGameMechsRef->getBoardSizeY();

    //Wraparound logic
    if (newX >= width - 1){
        newX = 1;
    } 
    else if (newX <= 0){
        newX = width - 2;
    }

    if (newY >= height - 1){
        newY = 1;
    } 
    else if (newY <= 0){
        newY = height - 2;
    }


    //Iteration 3 Feature 3 Self Collision Check
    bool hitBody = false;
    int size = playerPosList->getSize();

    for (int i = 0; i < size; i++)
    {
        objPos seg = playerPosList->getElement(i);
        if (seg.pos->x == newX && seg.pos->y == newY)
        {
            hitBody = true;
            break;
        }
    }

    if (hitBody)
    {
        //lost game exit loop
        mainGameMechsRef->setLoseFlag();
        mainGameMechsRef->setExitTrue();
        return;
    }    

    // --- Food collision (check all food items) ---
    const objPosArrayList* foodList = mainGameMechsRef->getFoodList();
    int foodCount = foodList->getSize();

    bool ateFood    = false;
    bool ateSpecial = false;

    for (int i = 0; i < foodCount; i++)
    {
        objPos f = foodList->getElement(i);
        if (f.pos->x == newX && f.pos->y == newY)
        {
            ateFood = true;
            if (f.getSymbol() == '$')   // special food
            {
                ateSpecial = true;
            }
            break;
        }
    }

    // Create new head segment
    objPos newHead(newX, newY, '*');
    playerPosList->insertHead(newHead);

    if (!ateFood)
    {
        // Normal move: keep length the same
        playerPosList->removeTail();
    }
    else
    {
        if (ateSpecial)
        {
            // Example special: +10 score, NO growth
            mainGameMechsRef->incrementScore(10);

            // Maintain length (remove tail)
            playerPosList->removeTail();
        }
        else
        {
            // Normal food: grow by 1 and +1 score
            mainGameMechsRef->incrementScore(1); // default by = 1
            // do NOT remove tail -> grow
        }

        // Generate a fresh batch of food around the board
        mainGameMechsRef->generateFood(*playerPosList);
    }


}

// More methods to be added