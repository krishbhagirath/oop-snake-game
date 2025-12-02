#include "Food.h"
#include <stdlib.h> // rand()

Food::Food()
{
    foodList = new objPosArrayList();
}

Food::~Food()
{
    delete foodList;
    foodList = nullptr;
}

const objPosArrayList* Food::getFoodList() const
{
    return foodList;
}

void Food::generateFood(const objPosArrayList& blockOffList,
                        int boardX, int boardY,
                        int numFood)
{
    // Clear existing food
    while (foodList->getSize() > 0)
    {
        foodList->removeHead();
    }

    bool specialPlaced = false;

    while (foodList->getSize() < numFood)
    {
        // random position inside border
        int randX = (rand() % (boardX - 2)) + 1;
        int randY = (rand() % (boardY - 2)) + 1;

        bool conflict = false;

        // do not spawn on the snake
        int snakeSize = blockOffList.getSize();
        for (int i = 0; i < snakeSize; i++)
        {
            objPos seg = blockOffList.getElement(i);
            if (seg.pos->x == randX && seg.pos->y == randY)
            {
                conflict = true;
                break;
            }
        }

        // do not spawn on existing food
        if (!conflict)
        {
            int currentFood = foodList->getSize();
            for (int i = 0; i < currentFood; i++)
            {
                objPos f = foodList->getElement(i);
                if (f.pos->x == randX && f.pos->y == randY)
                {
                    conflict = true;
                    break;
                }
            }
        }

        if (conflict) continue;

        // 'O' normal, '$' special
        char sym = 'O';

        int currentFood   = foodList->getSize();
        int remainingSlot = numFood - currentFood;

        // 20% chance for special, but guarantee at least one
        if (!specialPlaced && (remainingSlot == 1 || (rand() % 5 == 0))) {
            sym = '$';      // special food symbol
            specialPlaced = true;
        }

        objPos newFood(randX, randY, sym);
        foodList->insertHead(newFood);
    }
}
