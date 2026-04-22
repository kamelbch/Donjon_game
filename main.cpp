
#include <iostream>
#include "Donjon.h"

using namespace std;

int main() {
    Donjon d;
    d.generer(21, 11); 

    char input;

    while(true) {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif

        // ✅ On utilise maintenant l'opérateur << (surcharge demandée par prof)
        cout << d;

        cout << "\nControles : z(haut) s(bas) q(gauche) d(droite)\n";
        cout << "Appuyer sur 'p' pour voir le chemin BFS\n";
        cout << "> ";
        cin >> input;

        if(input == 'p') {
            // ✅ On affiche la grille avec le chemin BFS marqué en '.'
            #ifdef _WIN32
                system("cls");
            #else
                system("clear");
            #endif
            d.afficher(true); // true = montrer le chemin
            cout << "\nAppuyer sur Entree pour continuer...";
            cin.ignore();
            cin.get();
        } else {
            d.deplacer(input);
        }
    }

    return 0;
}