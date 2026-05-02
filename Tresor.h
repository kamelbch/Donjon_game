#ifndef TRESOR_H
#define TRESOR_H

#include "Case.h"

class Tresor : public Case {

    private:
    int valeur;

    public :
    Tresor(int v=10){
        valeur=v;
    }
    int getvaleur(){
        return valeur;

    }
    char afficher(){
        return '+';
    }

};

#endif