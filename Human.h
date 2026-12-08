#ifndef HUMAN_H
#define HUMAN_H

#include "Organism.h"
 //NOTE: Subclass of Organism. Humans are organisms.

class Human: public Organism {
    private:
        int recruitCounter;

    public:
        Human(City* city);
        void turn() override;



};


#endif
