#ifndef MONSTRE_H
#define MONSTRE_H

#include "Case.h"

class Monstre : public Case {
public:
    char afficher() {
        return 'M';
    }
};

#endif