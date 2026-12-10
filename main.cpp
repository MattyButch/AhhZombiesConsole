#include <iostream>
#include <chrono>
#include <thread>

#include "City.h"
#include "GameSpecs.h"

//Needed for the keypress function to end simulation.
#include <conio.h>

using namespace std;

int main()
{
     City city;

     city.populate();

     while(true)
     {
          system("cls");

          cout << "Generation: "
               << city.getGeneration()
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
               cout << "\nZombies have eaten humanity." << endl;
               break;
          }

          if(city.countType(ZOMBIE_CH) == 0)
          {
               cout << "\nThe zombie apocalypse is over. " << endl;
               break;
          }

          if(_kbhit())
          {
               char key = _getch();

               if(key == 'q' || key == 'Q')
               {
                    break;
               }
          }

          city.step();
          city.reset();

          this_thread::sleep_for(
              chrono::milliseconds(2000));
     }
     //Get number of generations
     cout << "\nSimulation Ended\n";
     cout << "Total Generations: " << city.getGeneration() << endl;

     return 0;
}
