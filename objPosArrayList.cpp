#include "objPosArrayList.h"

// Check lecture contents on general purpose array list construction, 
// and modify it to support objPos array list construction.

objPosArrayList::objPosArrayList()
{
    arrayCapacity = ARRAY_MAX_CAP;
    listSize = 0;
    aList = new objPos[arrayCapacity];
}

objPosArrayList::~objPosArrayList()
{
    delete[] aList;
}

int objPosArrayList::getSize() const
{
    return listSize;
}

void objPosArrayList::insertHead(objPos thisPos)
{
    if(listSize >= arrayCapacity){
        return; // full list, ignore insert
    }

    // shift [0..listSize-1] -> [1..listSize]
    for (int i = listSize; i > 0; i--){
        aList[i] = aList[i - 1];
    }

    aList[0] = thisPos;
    listSize++;
}

void objPosArrayList::insertTail(objPos thisPos)
{
    if (listSize >= arrayCapacity){
        return; 
    }

    aList[listSize] = thisPos;
    listSize++;
}

void objPosArrayList::removeHead()
{
    if (listSize == 0)
        return;

    // shift [1..listSize-1] to [0..listSize-2]
    for (int i = 0; i < listSize - 1; i++){
        aList[i] = aList[i + 1];
    }

    listSize--;
}

void objPosArrayList::removeTail()
{
    if (listSize == 0)
        return;

    listSize--;
}

objPos objPosArrayList::getHeadElement() const
{
    if (listSize == 0){
        return objPos();
    }

    return aList[0];
}

objPos objPosArrayList::getTailElement() const
{
    if (listSize == 0){
        return objPos();
    }

    return aList[listSize - 1];
}

objPos objPosArrayList::getElement(int index) const
{
    if (index < 0 || index >= listSize){
        return objPos(); // out of range (default)
    }

    return aList[index];
}