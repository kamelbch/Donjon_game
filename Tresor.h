#ifndef TRESOR_H
#define TRESOR_H

#include "Case.h"

class Tresor : public Case {
public:
    char afficher() {
        return '+';
    }
};

#endif