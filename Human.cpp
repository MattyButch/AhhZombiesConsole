#include "Human.h"
#include "City.h"
#include "GameSpecs.h"
#include <vector>
#include <algorithm>
#include <cstdlib>

Human::Human(City* city)
{
    this->city = city;
    recruitCounter = 0;
    symbol = HUMAN_CH;
    moved = false;

    // cout << "HUMAN CREATED!\n";
}

//This simulates one human term (see City.cpp step())
//Moves the humans to a random adjacent empty location, tracks survival time for recruiting, and recruits a human every HUMAN_BREED turn
void Human::turn()
{
    //GETTERS grab current position
    int x = getX();
    int y = getY();

    //Creates a vector that contains every possible (valid) move
    vector<pair<int, int>> moves;

    //Checks to see if the square above is a valid move
    //UP
    if(y > 0)
    {
        if(city->getOrganism(x, y - 1) == nullptr)
        {
            moves.push_back({x, y - 1});
        }
    }
    //DOWN
    if(y < GRIDSIZE - 1)
    {
        if(city->getOrganism(x, y + 1) == nullptr)
        {
            moves.push_back({x, y + 1});
        }
    }
    //LEFT
    if(x > 0)
    {
        if(city->getOrganism(x - 1, y) == nullptr)
        {
            moves.push_back({x - 1, y});
        }
    }
    //RIGHT
    if(x < GRIDSIZE - 1)
    {
        if(city->getOrganism(x + 1, y) == nullptr)
        {
            moves.push_back({x + 1, y});
        }
    }


    //---------LOGIC TO MOVE HUMAN--------------------
    if (!moves.empty()) {
        //rand() is from <cstdlib>
        int choice = rand() % moves.size();
        pair<int, int> destination = moves[choice];

        //Removes human from old poistion
        city->setOrganism(nullptr, x, y);
        //Replaces human in new position
        city->setOrganism(this,destination.first, destination.second);

        //Updates human coordinates
        setX(destination.first);
        setY(destination.second);
        //Marks as moved
        setMoved(true);
    }
    //Recruit counter goes up every turn a human survives

    recruitCounter++;

    //logic for humans to recruit
    //Note to self: change HUMAN_BREED to something more palitable
    if(recruitCounter >= HUMAN_BREED) {
        //new vector to store possible locations for recruitment
        vector<pair<int, int>> recruitSpaces;
        //UP
        if(y > 0)
        {
            if(city->getOrganism(x, y - 1) == nullptr)
            {
                recruitSpaces.push_back({x, y - 1});
            }
        }
        //DOWN
        if(y < GRIDSIZE - 1)
        {
            if(city->getOrganism(x, y + 1) == nullptr)
            {
                recruitSpaces.push_back({x, y + 1});
            }
        }
        //LEFT
        if(x > 0)
        {
            if(city->getOrganism(x - 1, y) == nullptr)
            {
                recruitSpaces.push_back({x - 1, y});
            }
        }
        //RIGHT
        if(x < GRIDSIZE - 1)
        {
            if(city->getOrganism(x + 1, y) == nullptr)
            {
                recruitSpaces.push_back({x + 1, y});
            }
        }
        //Assigns a valid spot to recruit a human. Similar logic to movement

        if(!recruitSpaces.empty())
        {
            int choice = rand() % recruitSpaces.size();

            pair<int, int> recruitLocation = recruitSpaces[choice];
            Human* recruit = new Human(city);

            recruit->setX(recruitLocation.first);
            recruit->setY(recruitLocation.second);

            city->setOrganism(recruit,recruitLocation.first,recruitLocation.second);

            recruitCounter = 0;
        }
    }


}
