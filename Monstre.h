#ifndef MONSTRE_H
#define MONSTRE_H

#include "Case.h"

class Monstre : public Case {

    private:
    int pv;

    public:
    Monstre(int p=50){
        pv=p;
    }

    void setPv(int g){
        pv=g;
    }

    char afficher(){
        return 'M';
    }

};

#endif