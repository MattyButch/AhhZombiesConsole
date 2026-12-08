//
// Created by Matth on 2026-12-02.
//

#ifndef ZOMBIE_H
#define ZOMBIE_H

#include "Organism.h"

//Another child class of Organism
class Zombie : public Organism {
    public:
        Zombie(City* city);
        void turn() override;

    //Counters for behaviour
    private:
        int breedCounter;
        int starvationCounter;


};


#endif //AHHZOMBIES_ZOMBIE_H
