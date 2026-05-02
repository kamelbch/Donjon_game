#ifndef PIEGE_H
#define PIEGE_H

#include "Case.h"

class Piege : public Case {
    
    private:
    int degats;

    public:
    Piege(int d=15){
        degats=d;
    }

    int getDegats(){
        return degats;
    }

    char afficher(){
        return 'T';
    }
};

#endif