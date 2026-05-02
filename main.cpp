#include <iostream>
#include "Donjon.h"
#include "Aventurier.h"

using namespace std;

int main() {
    Donjon d;
    d.generer(21, 11);

    //sauvegarde du donjon dans un fichier .txt
    d.sauvegarder("donjon.txt");

    Aventurier joueur(d.getJoueurX(), d.getJoueurY());
    joueur.boucleDeJeu(d);

    return 0;
}
