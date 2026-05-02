#ifndef CASEFACTORY_H
#define CASEFACTORY_H

#include "Mur.h"
#include "Passage.h"
#include "Tresor.h"
#include "Monstre.h"
#include "Piege.h"

enum TypeCase {  //liste de types possibles ça remplace les strings
    MUR,
    PASSAGE,  //avec enum aulieu de faire creeCase("mur") on fait creeCAse(MUR)
    TRESOR,
    MONSTRE,
    PIEGE
};

class CaseFactory {
public:
    static Case* creerCase(TypeCase type) {   //ici puisque static donc pas besoin de cree d'objet quand on appel
        if (type == MUR){
            return new Mur();   //si type == mur on cree un mur
        }
        else if (type == PASSAGE){
            return new Passage(); //si type == passage on cree un passage
        }
        else if (type == TRESOR){
            return new Tresor();  //si type == tresor on cree un tresor
        }
        else if (type == MONSTRE){
            return new Monstre();  //si type == monstre on cree un monstre
        }
        else if (type == PIEGE){
            return new Piege(); //si type == piege on cree un piege
        }

        return nullptr;
    }

    //quand on est dans grille[i][j]= casefactory:: creecase(MUR); alors elle revient vers if (type ==MUR){
    //return new Mur()}   le mur est stocké dans la grille  car le mur herite de case
};

#endif