#include <iostream>
#include "Donjon.h"
#include "Aventurier.h"

using namespace std;

int main() {
    Donjon d;
    d.generer(21, 11);

    // Sauvegarde le donjon genere dans un fichier .txt
    // avant que le joueur ne modifie les cases (tresors ramasses, etc.)
    d.sauvegarder("donjon.txt");

    Aventurier joueur(d.getJoueurX(), d.getJoueurY());
    joueur.boucleDeJeu(d);

    return 0;
}
