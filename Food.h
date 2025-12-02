#ifndef FOOD_H
#define FOOD_H

#include "objPosArrayList.h"

class Food
{
private:
    objPosArrayList* foodList;   // Food bucket on the heap

public:
    Food();
    ~Food();

    // Generate multiple food items, with at least one special food
    void generateFood(const objPosArrayList& blockOffList, int boardX, int boardY, int numFood);
    const objPosArrayList* getFoodList() const;
};

#endif
