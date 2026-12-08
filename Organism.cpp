#include "Organism.h"

Organism::Organism()
{
}

Organism::Organism(City* city, int size)
{
    this->city = city;
    this->size = size;
}

Organism::~Organism()
{
}

char Organism::getSymbol()
{
    return symbol;
}

//Getters and setters for grid locations so critters know where they are
int Organism::getX()
{
    return x;
}

int Organism::getY()
{
    return y;
}

void Organism::setX(int x)
{
    this->x = x;
}

void Organism::setY(int y)
{
    this->y = y;
}

//MOVE LOGIC
bool Organism::hasMoved()
{
    return moved;
}

void Organism::setMoved(bool moved)
{
    this->moved = moved;
}