#include <iostream>
#include "MacUILib.h"
#include "objPos.h"

using namespace std;

#define DELAY_CONST 100000

#define BOARD_WIDTH  20
#define BOARD_HEIGHT 10


bool exitFlag;

void Initialize(void);
void GetInput(void);
void RunLogic(void);
void DrawScreen(void);
void LoopDelay(void);
void CleanUp(void);



int main(void)
{

    Initialize();

    while(exitFlag == false)  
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

    exitFlag = false;
}

void GetInput(void)
{
   
}

void RunLogic(void)
{
    
}

void DrawScreen(void)
{
    MacUILib_clearScreen();

    // test objects
    objPos p1(BOARD_WIDTH / 2, BOARD_HEIGHT / 2, '@');
    objPos p2(3, 3, '$');
    objPos p3(BOARD_WIDTH - 3, BOARD_HEIGHT - 3, '&');

    for (int y = 0; y < BOARD_HEIGHT; y++)
    {
        for (int x = 0; x < BOARD_WIDTH; x++)
        {
            char ch = ' ';

            // border
            if ((x == 0) || (x == BOARD_WIDTH - 1) || (y == 0) || (y == BOARD_HEIGHT - 1)) {
                ch = '#';
            }

            // use objPos instead of your old struct
            if (x == p1.pos->x && y == p1.pos->y) ch = p1.symbol;
            if (x == p2.pos->x && y == p2.pos->y) ch = p2.symbol;
            if (x == p3.pos->x && y == p3.pos->y) ch = p3.symbol;

            MacUILib_printf("%c", ch);
        }
        MacUILib_printf("\n");
    }
}

void LoopDelay(void)
{
    MacUILib_Delay(DELAY_CONST); // 0.1s delay
}


void CleanUp(void)
{
    MacUILib_clearScreen();    

    MacUILib_uninit();
}
