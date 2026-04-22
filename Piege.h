#ifndef PIEGE_H
#define PIEGE_H

#include "Case.h"

class Piege : public Case {
public:
    char afficher() {
        return 'T';
    }
};

#endif