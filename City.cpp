#include "City.h"
#include "Color.h"
#include "Human.h"
#include "Zombie.h"
#define WIN32_LEAN_AND_MEAN


City::City()
{
    generation = 0;

    for(int x = 0; x < GRIDSIZE; x++)
    {
        for(int y = 0; y < GRIDSIZE; y++)
        {
            grid[x][y] = nullptr;
            buildings[x][y] = false;
        }
    }
}

//City cleaner
City::~City()
{
    for(int y = 0; y < GRIDSIZE; y++)
    {
        for(int x = 0; x < GRIDSIZE; x++)
        {
            delete grid[x][y];
            grid[x][y] = nullptr;
        }
    }
}

Organism* City::getOrganism(int x, int y)
{
    return grid[x][y];
}

void City::setOrganism(Organism* organism, int x, int y)
{
    grid[x][y] = organism;
}

bool City::isBuilding(int x, int y)
{
    return buildings[x][y];
}

void City::setBuilding(int x, int y, bool value)
{
    buildings[x][y] = value;
}

//Creates the initial starting board by placing buildings, humans and zombies in random unoccupied spots
void City::populate()
{
    for(int i = 0; i < BUILDING_COUNT; i++)
    {
        int x = rand() % GRIDSIZE;
        int y = rand() % GRIDSIZE;
        // cout << "Buildings generated." << endl;

        buildings[x][y] = true;
    }
    int humansPlaced = 0;

    while(humansPlaced < HUMAN_STARTCOUNT)
    {
        int x = rand() % GRIDSIZE;
        int y = rand() % GRIDSIZE;

        if(!buildings[x][y] && grid[x][y] == nullptr)
        {
            Human* human = new Human(this);

            human->setX(x);
            human->setY(y);

            setOrganism(human, x, y);

            humansPlaced++;
        }
    }

    int zombiesPlaced = 0;

    while(zombiesPlaced < ZOMBIE_STARTCOUNT)
    {
        int x = rand() % GRIDSIZE;
        int y = rand() % GRIDSIZE;

        if(!buildings[x][y] && grid[x][y] == nullptr)
        {
            Zombie* zombie = new Zombie(this);

            zombie->setX(x);
            zombie->setY(y);

            setOrganism(zombie, x, y);

            zombiesPlaced++;
        }
    }
}

//OPerator for printing
ostream& operator<<(ostream &output, City &city)
{
    for(int y = 0; y < GRIDSIZE; y++)
    {
        for(int x = 0; x < GRIDSIZE; x++)
        {
            if(city.isBuilding(x, y))
            {
                if(city.getOrganism(x, y) != nullptr &&
                   city.getOrganism(x, y)->getSymbol() == HUMAN_CH)
                {
                    Col(10); // Green occupied building
                }
                else
                {
                    Col(3); // Blue empty building
                }

                output << BUILDING_CH << " ";

                Col(7);
            }
            else if(city.getOrganism(x, y) != nullptr)
            {
                char symbol = city.getOrganism(x, y)->getSymbol();

                if(symbol == HUMAN_CH)
                {
                    Col(10); // Green human
                }
                else if(symbol == ZOMBIE_CH)
                {
                    Col(12); // Red zombie
                }

                output << symbol << " ";

                Col(7);
            }
            else
            {
                output << SPACE_CH << " ";
            }
        }

        output << endl;
    }

    return output;
}

//STEP FUNCTION
//Each step is one generation of simulatoin
//Each critter gets one turn per generation
void City::step()
{
    for(int y = 0; y < GRIDSIZE; y++)
    {
        for(int x = 0; x < GRIDSIZE; x++)
        {
            if(grid[x][y] != nullptr)
            {
                if(!grid[x][y]->hasMoved())
                {
                    grid[x][y]->turn();
                }
            }
        }
    }
    generation++;
}

//Reset gives every organims permission to move again. It resets all humans moved to "false"
void City::reset()
{
    for(int y = 0; y < GRIDSIZE; y++)
    {
        for(int x = 0; x < GRIDSIZE; x++)
        {
            if(grid[x][y] != nullptr)
            {
                grid[x][y]->setMoved(false);
            }
        }
    }
}

//Count type just counts how many humans and zombies there are
int City::countType(char orgType)
{
    int count = 0;

    for(int y = 0; y < GRIDSIZE; y++)
    {
        for(int x = 0; x < GRIDSIZE; x++)
        {
            if(grid[x][y] != nullptr)
            {
                if(grid[x][y]->getSymbol() == orgType)
                {
                    count++;
                }
            }
        }
    }

    return count;
}

//Gen counter
int City::getGeneration()
{

    return generation;
}