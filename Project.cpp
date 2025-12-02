#include <iostream>
#include "MacUILib.h"
#include "objPos.h"
#include "GameMechs.h"
#include "Player.h"
#include <stdlib.h>
#include <time.h>

using namespace std;

#define DELAY_CONST 100000

#define BOARD_WIDTH  20
#define BOARD_HEIGHT 10

GameMechs* mainGameMechs;
Player* mainPlayer;

void Initialize(void);
void GetInput(void);
void RunLogic(void);
void DrawScreen(void);
void LoopDelay(void);
void CleanUp(void);



int main(void)
{

    Initialize();

    while(!mainGameMechs->getExitFlagStatus())  
    {
        GetInput();
        RunLogic();
        DrawScreen();
        LoopDelay();
    }

    CleanUp();

}


void Initialize(void)
{
    MacUILib_init();
    MacUILib_clearScreen();
    
    //seed time 
    srand((unsigned)time(NULL));

    mainGameMechs = new GameMechs(BOARD_WIDTH, BOARD_HEIGHT);
    mainPlayer = new Player(mainGameMechs);

    // Generate first food (avoid entire snake body)
    objPosArrayList* playerList = mainPlayer->getPlayerPosList();
    mainGameMechs->generateFood(*playerList);
}

void GetInput(void)
{
    if(MacUILib_hasChar())
    {
        char c = MacUILib_getChar();
        mainGameMechs->setInput(c);
    }
}

void RunLogic(void)
{
    char c = mainGameMechs->getInput();

    if (c == '.') {
        mainGameMechs->setExitTrue();
    }

    //Iteration 1B Debug keys (remove at the end)
    else if (c == 'f') {  // debug: regenerate food
        objPosArrayList* playerList = mainPlayer->getPlayerPosList();
        mainGameMechs->generateFood(*playerList);
    }
    else if (c == 'p') {  // debug: test score increment
        mainGameMechs->incrementScore(1);
    }
    else if (c == 'l') {  // debug: test lose flag
        mainGameMechs->setLoseFlag();
        mainGameMechs->setExitTrue();
    }

    mainPlayer->updatePlayerDir();
    mainPlayer->movePlayer();

    mainGameMechs->clearInput();

}

void DrawScreen(void)
{
    MacUILib_clearScreen();

    int width  = mainGameMechs->getBoardSizeX();
    int height = mainGameMechs->getBoardSizeY();

    const objPosArrayList* foodList = mainGameMechs->getFoodList();
    objPosArrayList* bodyList       = mainPlayer->getPlayerPosList();

    int bodySize  = bodyList->getSize();
    int foodCount = foodList->getSize();
    
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            char ch = ' ';

            // border
            if ((x == 0) || (x == width - 1) || (y == 0) || (y == height - 1)) {
                ch = '#';
            }

            // Food (normal 'O' and special '$')
            for (int i = 0; i < foodCount; i++) {
                objPos f = foodList->getElement(i);
                if (x == f.pos->x && y == f.pos->y) {
                    ch = f.symbol;
                    break;
                }
            }

            // Snake body
            for (int i = 0; i < bodySize; i++) {
                objPos seg = bodyList->getElement(i);
                if (seg.pos->x == x && seg.pos->y == y) {
                    ch = seg.symbol;
                    break;
                }
            }

            MacUILib_printf("%c", ch);
        }
        MacUILib_printf("\n");
    }

    MacUILib_printf("Score: %d\n", mainGameMechs->getScore());
    MacUILib_printf("Use WASD to move. '.' to exit. \n");
    MacUILib_printf("'$' = special food (+10, no growth)\n");

}

void LoopDelay(void)
{
    MacUILib_Delay(DELAY_CONST); // 0.1s delay
}


void CleanUp(void)
{
    int finalScore = mainGameMechs->getScore();
    bool lost      = mainGameMechs->getLoseFlagStatus();

    //MacUILib_clearScreen();

    if (lost) {
        MacUILib_printf("\nGAME OVER! You lost.\n");
    } else {
        MacUILib_printf("Game exited.\n");
    }

    MacUILib_printf("Final score: %d\n", finalScore);

    delete mainPlayer;
    delete mainGameMechs;

    MacUILib_uninit();
}
