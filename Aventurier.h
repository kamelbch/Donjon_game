#ifndef AVENTURIER_H
#define AVENTURIER_H

#include <iostream>
#include <map>       
#include <string>
#include <ctime>     
#include <limits>    // pour numeric_limits, utilise pour vider le buffer
#include "Donjon.h"

using namespace std;

class Aventurier {
private:
    int x, y;
    int pv;
    int pvMax;
    map<string, int> inventaire;

    // BONUS: Statistiques 
    int    casesVisitees;
    time_t tempsDebut;

    // Attend uniquement une pression sur Entree.
    // Si l'utilisateur tape autre chose, on redemande.
    void attendreEntree() {
        char c;
        cout << "\nAppuyez sur Entree pour continuer...";
        // on lit caractere par caractere jusqu'a obtenir '\n'
        while (cin.get(c) && c != '\n') {
            // tant que c n'est pas Entree, on ignore et on redemande
        }
    }

public:

    Aventurier(int startX, int startY) {
        x     = startX;
        y     = startY;
        pv    = 100;
        pvMax = 100;
        inventaire["tresor"] = 0;
        casesVisitees = 0;
        tempsDebut    = time(0);
    }

    int getX() { return x; }
    int getY() { return y; }

    bool estVivant() {
        return pv > 0;
    }

    void deplacer(int nx, int ny) {
        x = nx;
        y = ny;
        casesVisitees++;
    }

    void afficherStatut() {
        int tempsEcoule = (int)(time(0) - tempsDebut);
        cout << "Position  : (" << x << ", " << y << ")\n";
        cout << "Sante     : " << pv << " / " << pvMax << "\n";
        cout << "Inventaire: " << inventaire["tresor"] << " tresor(s)\n";
        cout << "Cases visitees : " << casesVisitees << "\n";
        cout << "Temps      : " << tempsEcoule << " seconde(s)\n";
    }

    bool resoudreCase(Case* c, int nx, int ny, Donjon& d) {

        char type = c->afficher();

        if (type == '+') {
            inventaire["tresor"]++;
            cout << "\n  [+] Tresor ramasse ! Total : "
                 << inventaire["tresor"] << " tresor(s)\n";
            d.setCase(nx, ny, PASSAGE);
            return true;

        } else if (type == 'M') {
            // validation : uniquement 'c' ou 'f'
            char choix = ' ';
            while (choix != 'c' && choix != 'f') {
                cout << "\n  [M] Un monstre ! (c)ombattre ou (f)uir ? ";
                cin >> choix;
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // vide le reste de la ligne
                if (choix != 'c' && choix != 'f')
                    cout << "  Entree invalide, tapez 'c' ou 'f'.\n";
            }

            if (choix == 'c') {
                int resultat = rand() % 2;
                if (resultat == 0) {
                    cout << "  Combat gagne ! Aucun degat.\n";
                } else {
                    pv -= 20;
                    if (pv < 0) pv = 0;
                    cout << "  Combat perdu ! -20 PV -> "
                         << pv << "/" << pvMax << "\n";
                }
                return true;
            } else {
                cout << "  Vous fuyez !\n";
                return false;
            }

        } else if (type == 'T') {
            pv -= 15;
            if (pv < 0) pv = 0;
            cout << "\n  [T] Piege ! -15 PV -> " << pv << "/" << pvMax << "\n";
            return true;
        }

        return true;
    }

    void afficherStatsFinales() {
        int tempsEcoule = (int)(time(0) - tempsDebut);
        cout << "\n--- Statistiques de la partie ---\n";
        cout << "Temps d'exploration : " << tempsEcoule << " seconde(s)\n";
        cout << "Cases visitees      : " << casesVisitees << "\n";
        cout << "Tresors recoltes    : " << inventaire["tresor"] << "\n";
        cout << "PV restants         : " << pv << "/" << pvMax << "\n";
    }

    void boucleDeJeu(Donjon& d) {
        char input;

        while (estVivant()) {

            d.setJoueurPos(x, y);

            #ifdef _WIN32
                system("cls");
            #else
                system("clear");
            #endif

            cout << d;
            cout << "\n";
            afficherStatut();
            cout << "\nControles : z(haut) s(bas) q(gauche) d(droite)";
            cout << "  |  p = chemin BFS\n> ";

            // Validation du deplacement :
            // on boucle jusqu'a obtenir uniquement z, q, s, d ou p
            input = ' ';
            while (input != 'z' && input != 's' &&
                   input != 'q' && input != 'd' && input != 'p') {
                cin >> input;
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // vide le reste de la ligne
                if (input != 'z' && input != 's' &&
                    input != 'q' && input != 'd' && input != 'p')
                    cout << "  Touche invalide. Utilisez z/q/s/d ou p.\n> ";
            }

            if (input == 'p') {
                #ifdef _WIN32
                    system("cls");
                #else
                    system("clear");
                #endif
                d.afficher(true);
                attendreEntree();

            } else {
                int newX = x;
                int newY = y;
                if (input == 'z') newX--;
                if (input == 's') newX++;
                if (input == 'q') newY--;
                if (input == 'd') newY++;

                if (newX < 0 || newX >= d.getHauteur() ||
                    newY < 0 || newY >= d.getLargeur())
                    continue;

                if (d.getCase(newX, newY) == '#')
                    continue;

                Case* casePtr = d.getCasePtr(newX, newY);
                bool avance = resoudreCase(casePtr, newX, newY, d);

                if (avance) {
                    deplacer(newX, newY);
                }

                // pause apres effet visible — attend uniquement Entree
                char typeCase = d.getCase(newX, newY);
                if (typeCase == 'M' || typeCase == 'T' || typeCase == '+') {
                    attendreEntree();
                }

                if (x == d.getSortieX() && y == d.getSortieY()) {
                    d.setJoueurPos(x, y);
                    #ifdef _WIN32
                        system("cls");
                    #else
                        system("clear");
                    #endif
                    cout << d;
                    cout << "\n*** VICTOIRE ! Vous avez atteint la sortie ! ***\n";
                    afficherStatsFinales();
                    return;
                }
            }
        }

        cout << "\n*** GAME OVER. Vous etes mort. ***\n";
        afficherStatsFinales();
    }
};

#endif
