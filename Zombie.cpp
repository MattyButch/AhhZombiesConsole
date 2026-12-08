#include "Zombie.h"
#include "City.h"
#include <vector>
#include "GameSpecs.h"
#include "Human.h"

Zombie::Zombie(City* city)
{
    this->city = city;
    breedCounter = 0;
    starvationCounter = 0;
    symbol = ZOMBIE_CH;
    moved = false;

    // cout << "ZOMBIE CREATED!\n";
}

void Zombie::turn()
{
    int x = getX();
    int y = getY();

    vector<pair<int, int>> humans;
    vector<pair<int, int>> moves;

    //-------------Checks for humies
    //CHECK UP
    if(y > 0)
    {
        Organism* target = city->getOrganism(x, y - 1);

        if(target != nullptr)
        {
            if(target->getSymbol() == HUMAN_CH)
            {
                humans.push_back({x, y - 1});
            }
        }
        else
        {
            moves.push_back({x, y - 1});
        }
    }
    //CHECK DOWN
    if(y < GRIDSIZE - 1)
    {
        Organism* target = city->getOrganism(x, y + 1);

        if(target != nullptr)
        {
            if(target->getSymbol() == HUMAN_CH)
            {
                humans.push_back({x, y + 1});
            }
        }
        else
        {
            moves.push_back({x, y + 1});
        }
    }
    //CHECK LEFT
    if(x > 0)
    {
        Organism* target = city->getOrganism(x - 1, y);

        if(target != nullptr)
        {
            if(target->getSymbol() == HUMAN_CH)
            {
                humans.push_back({x - 1, y});
            }
        }
        else
        {
            moves.push_back({x - 1, y});
        }
    }
    //CHECK RIGHT
    if(x < GRIDSIZE - 1)
    {
        Organism* target = city->getOrganism(x + 1, y);

        if(target != nullptr)
        {
            if(target->getSymbol() == HUMAN_CH)
            {
                humans.push_back({x + 1, y});
            }
        }
        else
        {
            moves.push_back({x + 1, y});
        }
    }

    //IMPORTANT!! LOOK FOR HUMAN, EAT IF THERE, MOVE IF NOT!
    //EAT YUM
    if(!humans.empty())
    {
        int choice = rand() % humans.size();

        pair<int, int> target = humans[choice];

        //Memory clean up
        Organism* victim = city->getOrganism(target.first, target.second);
        delete victim;
        //end memory clean up


        city->setOrganism(nullptr, x, y);

        city->setOrganism(this,target.first,target.second);

        setX(target.first);
        setY(target.second);

        setMoved(true);


        starvationCounter = 0;
    }
    //Else if no humans nearby, keep walking bud
    else if(!moves.empty())
    {
        int choice = rand() % moves.size();

        pair<int, int> destination = moves[choice];

        city->setOrganism(nullptr, x, y);

        city->setOrganism(this,
                          destination.first,
                          destination.second);

        setX(destination.first);
        setY(destination.second);

        setMoved(true);
        //Counter to keep him hungry
        starvationCounter++;
    }
    //Starvation logic
    if(starvationCounter >= ZOMBIE_STARVE)
    {
        //CurrentX and Y set to variables to prevent memory leaks
        int currentX = getX();
        int currentY = getY();
        Human* human = new Human(city);

        human->setX(currentX);
        human->setY(currentY);

        city->setOrganism(human,
                          getX(),
                          getY());
        human->setMoved(true);

        delete this;
        //Return keeps zombie from breeding if it starves
        return;
    }
    x = getX();
    y = getY();
    breedCounter++;
    if(breedCounter >= ZOMBIE_BREED)
    {
        vector<pair<int, int>> breedSpaces;
        //Check for empty spaces for new zombie to go into
        //UP
        if(y > 0)
        {
            if(city->getOrganism(x, y - 1) == nullptr)
            {
                breedSpaces.push_back({x, y - 1});
            }
        }
        //DOWN
        if(y < GRIDSIZE - 1)
        {
            if(city->getOrganism(x, y + 1) == nullptr)
            {
                breedSpaces.push_back({x, y + 1});
            }
        }
        //LEFT
        if(x > 0)
        {
            if(city->getOrganism(x - 1, y) == nullptr)
            {
                breedSpaces.push_back({x - 1, y});
            }
        }
        //RIGHT
        if(x < GRIDSIZE - 1)
        {
            if(city->getOrganism(x + 1, y) == nullptr)
            {
                breedSpaces.push_back({x + 1, y});
            }
        }
        if(!breedSpaces.empty())
        {
            int choice = rand() % breedSpaces.size();

            pair<int, int> breedLocation = breedSpaces[choice];
            Zombie* child = new Zombie(city);

            child->setX(breedLocation.first);
            child->setY(breedLocation.second);

            city->setOrganism(child,
                              breedLocation.first,
                              breedLocation.second);

            breedCounter = 0;
        }
    }
}