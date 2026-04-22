#ifndef MUR_H
#define MUR_H

#include "Case.h"  

class Mur : public Case {  //héritage  car mur est une case 
public:
    char afficher() {  //on redéfinit la fonction
        return '#';
    }
};

#endif