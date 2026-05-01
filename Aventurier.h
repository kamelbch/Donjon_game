#ifndef AVENTURIER_H
#define AVENTURIER_H

#include <iostream>
#include <map>       // demande par la prof : map pour l'inventaire
#include <string>
#include <ctime>     // pour time() : mesure du temps d'exploration
#include "Donjon.h"

using namespace std;

class Aventurier {
private:
    int x, y;                    // position du joueur dans la grille
    int pv;                      // points de vie actuels
    int pvMax;                   // points de vie maximum
    map<string, int> inventaire; // ex: inventaire["tresor"] = 3

    // --- Statistiques ---
    int    casesVisitees; // nombre de cases sur lesquelles le joueur a marche
    time_t tempsDebut;    // heure de debut de la partie (en secondes)

public:

    Aventurier(int startX, int startY) {
        x     = startX;
        y     = startY;
        pv    = 100;
        pvMax = 100;
        inventaire["tresor"] = 0;

        casesVisitees = 0;
        tempsDebut    = time(0); // on demarre le chrono a la creation du joueur
    }

    int getX() { return x; }
    int getY() { return y; }

    // Retourne true tant que les PV sont strictement positifs
    bool estVivant() {
        return pv > 0;
    }

    // Met a jour la position du joueur et incremente le compteur de cases
    // Precondition : la case cible n'est pas un mur (verifie dans boucleDeJeu)
    void deplacer(int nx, int ny) {
        x = nx;
        y = ny;
        casesVisitees++; // chaque deplacement reussi = une case de plus
    }

    // Affiche la position courante, les PV, l'inventaire et les stats
    void afficherStatut() {
        // Temps ecoule = heure actuelle - heure de debut (en secondes)
        int tempsEcoule = (int)(time(0) - tempsDebut);

        cout << "Position  : (" << x << ", " << y << ")\n";
        cout << "Sante     : " << pv << " / " << pvMax << "\n";
        cout << "Inventaire: " << inventaire["tresor"] << " tresor(s)\n";
        cout << "Cases visitees : " << casesVisitees << "\n";
        cout << "Temps      : " << tempsEcoule << " seconde(s)\n";
    }

    // Applique l'effet de la case sur laquelle le joueur arrive.
    // Retourne true si le joueur peut avancer, false s'il reste sur place.
    bool resoudreCase(Case* c, int nx, int ny, Donjon& d) {

        // On lit le caractere UNE SEULE FOIS ici, avant toute modification.
        // Si on appelait c->afficher() apres d.setCase(), c serait un
        // pointeur pendant (dangling pointer) -> comportement indefini.
        char type = c->afficher();

        if (type == '+') {
            // Tresor : ajout a l'inventaire, case remplacee par un passage
            inventaire["tresor"]++;
            cout << "\n  [+] Tresor ramasse ! Total : "
                 << inventaire["tresor"] << " tresor(s)\n";
            d.setCase(nx, ny, PASSAGE); // l'ancien Case* est delete ici
            return true;

        } else if (type == 'M') {
            // Monstre : le joueur choisit de combattre ou fuir
            // On boucle jusqu'a obtenir une reponse valide ('c' ou 'f')
            char choix = ' ';
            while (choix != 'c' && choix != 'f') {
                cout << "\n  [M] Un monstre ! (c)ombattre ou (f)uir ? ";
                cin >> choix;
                if (choix != 'c' && choix != 'f')
                    cout << "  Entree invalide, tapez 'c' ou 'f'.\n";
            }

            if (choix == 'c') {
                // 50/50 : 0 = victoire, 1 = defaite
                int resultat = rand() % 2;
                if (resultat == 0) {
                    cout << "  Vous gagnez le combat ! Aucun degat.\n";
                } else {
                    pv -= 20;
                    if (pv < 0) pv = 0;
                    cout << "  Vous perdez le combat ! -20 PV -> "
                         << pv << "/" << pvMax << "\n";
                }
                return true;
            } else {
                cout << "  Vous fuyez !\n";
                return false; // le joueur reste sur place
            }

        } else if (type == 'T') {
            // Piege : perte de PV automatique, pas de choix
            pv -= 15;
            if (pv < 0) pv = 0;
            cout << "\n  [T] Piege ! -15 PV -> " << pv << "/" << pvMax << "\n";
            return true;
        }

        // Passage ou Sortie : aucun effet
        return true;
    }

    // Affiche les statistiques finales de la partie
    void afficherStatsFinales() {
        int tempsEcoule = (int)(time(0) - tempsDebut);
        cout << "\n--- Statistiques de la partie ---\n";
        cout << "Temps d'exploration : " << tempsEcoule << " seconde(s)\n";
        cout << "Cases visitees      : " << casesVisitees << "\n";
        cout << "Tresors recoltes    : " << inventaire["tresor"] << "\n";
        cout << "PV restants         : " << pv << "/" << pvMax << "\n";
    }

    // Orchestre tout le jeu : affichage, lecture clavier,
    // deplacement, effets des cases, conditions de fin
    void boucleDeJeu(Donjon& d) {
        char input;

        while (estVivant()) {

            // Synchronise la position dans Donjon pour que @ s'affiche correctement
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
            cin >> input;

            // --- Affichage du chemin BFS ---
            if (input == 'p') {
                #ifdef _WIN32
                    system("cls");
                #else
                    system("clear");
                #endif
                d.afficher(true);
                cout << "\nAppuyez sur Entree pour continuer...";
                cin.ignore();
                cin.get();

            } else {
                // --- Calcul de la case cible ---
                int newX = x;
                int newY = y;
                if (input == 'z') newX--;
                if (input == 's') newX++;
                if (input == 'q') newY--;
                if (input == 'd') newY++;

                // --- Verification des bornes ---
                if (newX < 0 || newX >= d.getHauteur() ||
                    newY < 0 || newY >= d.getLargeur())
                    continue;

                // --- Mur : deplacement refuse ---
                if (d.getCase(newX, newY) == '#')
                    continue;

                // On recupere le pointeur de la case cible
                Case* casePtr = d.getCasePtr(newX, newY);

                // On applique l'effet AVANT de deplacer le joueur
                bool avance = resoudreCase(casePtr, newX, newY, d);

                if (avance) {
                    deplacer(newX, newY);
                }

                // Pause apres un effet visible (monstre ou piege)
                char typeCase = d.getCase(newX, newY);
                if (typeCase == 'M' || typeCase == 'T') {
                    cout << "\nAppuyez sur Entree pour continuer...";
                    cin.ignore();
                    cin.get();
                }

                // --- Condition de victoire ---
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

        // --- Condition de defaite ---
        cout << "\n*** GAME OVER. Vous etes mort. ***\n";
        afficherStatsFinales();
    }
};

#endif
