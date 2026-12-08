#include <iostream>
#include "Human.h"
#include "Zombie.h"
#include "Organism.h"
#include "City.h"
#include <chrono>
#include <thread>

int main()
{
     City city;

     city.populate();

     int generation = 0;

     while(true)
     {
          system("cls");

          cout << "Generation: "
               << generation
               << "\n\n";

          cout << city << endl;

          cout << "Humans: "
               << city.countType(HUMAN_CH)
               << endl;

          cout << "Zombies: "
               << city.countType(ZOMBIE_CH)
               << endl;

          if(city.countType(HUMAN_CH) == 0)
          {
               cout << "\nZOMBIES WIN!" << endl;
               break;
          }

          if(city.countType(ZOMBIE_CH) == 0)
          {
               cout << "\nHUMANS WIN!" << endl;
               break;
          }

          int buildingCount = 0;

          for(int y = 0; y < GRIDSIZE; y++)
          {
               for(int x = 0; x < GRIDSIZE; x++)
               {
                    if(city.isBuilding(x, y))
                    {
                         buildingCount++;
                    }
               }
          }

          cout << "Buildings: "
               << buildingCount
               << endl;

          city.step();
          city.reset();

          generation++;

          std::this_thread::sleep_for(
              std::chrono::milliseconds(250));
     }

     return 0;
}