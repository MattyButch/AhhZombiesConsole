#ifndef ORGANISM_H
#define ORGANISM_H

#include <iostream>


//Organism is the abstract base class for zombies and humans
using namespace std;

class City;

class Organism
{
protected:
	int x;
	int y;
	int size;
	bool moved;
	City *city;

	//ASCII Character
	char symbol;

public:
	Organism();
	Organism( City *city, int size);
	virtual ~Organism();
	virtual void turn() = 0;
	char getSymbol();

	friend ostream& operator<<( ostream &output, Organism *organism );

	void setX(int x);
	void setY(int y);

	int getX();
	int getY();

	bool hasMoved();
	void setMoved(bool moved);
};

#endif
