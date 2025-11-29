#include <iostream>
#include "MacUILib.h"
#include "objPos.h"
#include "GameMechs.h"
#include "Player.h"

using namespace std;

#define DELAY_CONST 100000

#define BOARD_WIDTH  20
#define BOARD_HEIGHT 10

GameMechs* mainGameMechs;
Player*    mainPlayer;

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
    
    mainGameMechs = new GameMechs(BOARD_WIDTH, BOARD_HEIGHT);
    mainPlayer = new Player(mainGameMechs);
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

    mainPlayer->updatePlayerDir();
    mainPlayer->movePlayer();

    mainGameMechs->clearInput();

}

void DrawScreen(void)
{
    MacUILib_clearScreen();

    int width  = mainGameMechs->getBoardSizeX();
    int height = mainGameMechs->getBoardSizeY();

    objPos p;
    mainPlayer->getPlayerPos(p);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            char ch = ' ';

            // border
            if ((x == 0) || (x == width - 1) || (y == 0) || (y == height - 1)) {
                ch = '#';
            }

            // player
            if (x == p.pos->x && y == p.pos->y) {
                ch = p.symbol;
            }

            MacUILib_printf("%c", ch);
        }
        MacUILib_printf("\n");
    }

    MacUILib_printf("Use WASD to move. '.' to exit.\n");
}

void LoopDelay(void)
{
    MacUILib_Delay(DELAY_CONST); // 0.1s delay
}


void CleanUp(void)
{
    delete mainPlayer;
    delete mainGameMechs;

    MacUILib_uninit();
}
