#ifndef CITY_H
#define CITY_H

#include <iostream>
#include "GameSpecs.h"



class Organism;

class City
{
protected:
	// Main simulation grid.
	// Each cell may contain a Human, Zombie, or nullptr.
	Organism *grid[GRIDSIZE][GRIDSIZE];

	//Buildings make more sense to not be a class
	bool buildings[GRIDSIZE][GRIDSIZE];

	int generation;

public:
	City();
	virtual ~City();
	//getter for generation counter
	int getGeneration();

	Organism *getOrganism( int x, int y );
	void setOrganism( Organism *organism, int x, int y );
	//FOR BUILDING
	bool isBuilding(int x, int y);
	void setBuilding(int x, int y, bool value);


	void step(); //includes all actions except reset, counting, and printing in this solution.
	void reset();
	int countType(char);


	//friend ostream& operator<<( ostream &output, City &
	friend std::ostream& operator<<(std::ostream &output, City &city);


	void populate();//Places the critters in the city



};

#endif

