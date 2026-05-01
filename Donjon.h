#ifndef DONJON_H
#define DONJON_H

#include <cstdlib>
#include <ctime>
#include <vector>
#include <iostream>
#include <queue>
#include <utility>
#include <algorithm>
#include <fstream>   // pour sauvegarder le donjon dans un fichier .txt
#include <string>

#include "CaseFactory.h"

using namespace std;

class Donjon {
private:
    vector<vector<Case*>> grille;

    int joueurX = 0;
    int joueurY = 0;

    int sortieX = 1;
    int sortieY = 1;

public:

    // --- Getters ---
    int getJoueurX() { return joueurX; }
    int getJoueurY() { return joueurY; }
    int getSortieX() { return sortieX; }
    int getSortieY() { return sortieY; }
    int getHauteur() { return (int)grille.size(); }
    int getLargeur() { return (int)grille[0].size(); }
    char getCase(int i, int j) { return grille[i][j]->afficher(); }

    // Permet a Aventurier de synchroniser sa position dans Donjon
    // pour que l'affichage @ reste correct
    void setJoueurPos(int x, int y) {
        joueurX = x;
        joueurY = y;
    }

    // Retourne le pointeur brut Case* — necessaire pour resoudreCase()
    Case* getCasePtr(int i, int j) {
        return grille[i][j];
    }

    // Remplace une case par un nouveau type (ex: tresor -> passage apres ramassage)
    void setCase(int i, int j, TypeCase type) {
        delete grille[i][j];
        grille[i][j] = CaseFactory::creerCase(type);
    }

    // --- Destructeur : libere toute la memoire de la grille ---
    ~Donjon() {
        for (int i = 0; i < (int)grille.size(); i++) {
            for (int j = 0; j < (int)grille[i].size(); j++) {
                delete grille[i][j];
                grille[i][j] = nullptr;
            }
        }
    }

    // --- Genere le donjon complet ---
    void generer(int largeur, int hauteur) {
        srand(time(0));

        grille.resize(hauteur, vector<Case*>(largeur));

        for (int i = 0; i < hauteur; i++)
            for (int j = 0; j < largeur; j++)
                grille[i][j] = CaseFactory::creerCase(MUR);

        genererLabyrinthe(1, 1);

        joueurX = 1;
        joueurY = 1;

        // Sortie : derniere ligne praticable, derniere colonne libre
        sortieX = grille.size() - 2;
        for (int j = grille[0].size() - 2; j > 1; j--) {
            if (grille[sortieX][j]->afficher() != '#') {
                sortieY = j;
                break;
            }
        }
        delete grille[sortieX][sortieY];
        grille[sortieX][sortieY] = CaseFactory::creerCase(PASSAGE);

        placerElements();
    }

    // --- Place aleatoirement tresors, monstres et pieges sur les passages ---
    void placerElements() {
        for (int i = 0; i < (int)grille.size(); i++) {
            for (int j = 0; j < (int)grille[i].size(); j++) {

                if (i == joueurX && j == joueurY) continue;
                if (i == sortieX && j == sortieY) continue;
                if (grille[i][j]->afficher() != ' ')  continue;

                int r = rand() % 100;

                if (r < 5) {
                    delete grille[i][j];
                    grille[i][j] = CaseFactory::creerCase(TRESOR);
                } else if (r < 8) {
                    delete grille[i][j];
                    grille[i][j] = CaseFactory::creerCase(MONSTRE);
                } else if (r < 10) {
                    delete grille[i][j];
                    grille[i][j] = CaseFactory::creerCase(PIEGE);
                }
            }
        }
    }

    // --- Recursive Backtracking : creuse les passages ---
    void genererLabyrinthe(int x, int y) {
        delete grille[x][y];
        grille[x][y] = CaseFactory::creerCase(PASSAGE);

        int directions[4][2] = {
            {-2, 0}, {2, 0}, {0, -2}, {0, 2}
        };

        for (int i = 0; i < 4; i++) {
            int r = rand() % 4;
            swap(directions[i], directions[r]);
        }

        for (int i = 0; i < 4; i++) {
            int nx = x + directions[i][0];
            int ny = y + directions[i][1];

            if (nx > 0 && nx < (int)grille.size() - 1 &&
                ny > 0 && ny < (int)grille[0].size() - 1) {

                if (grille[nx][ny]->afficher() == '#') {
                    int mx = x + directions[i][0] / 2;
                    int my = y + directions[i][1] / 2;

                    delete grille[mx][my];
                    grille[mx][my] = CaseFactory::creerCase(PASSAGE);

                    genererLabyrinthe(nx, ny);
                }
            }
        }
    }

    // --- BFS : reconstruction du chemin depuis le tableau parent ---
    vector<pair<int,int>> reconstruireChemin(
        vector<vector<pair<int,int>>>& parent,
        pair<int,int> depart,
        pair<int,int> arrivee)
    {
        vector<pair<int,int>> chemin;
        pair<int,int> courant = arrivee;

        while (courant != depart) {
            chemin.push_back(courant);
            courant = parent[courant.first][courant.second];
        }
        chemin.push_back(depart);
        reverse(chemin.begin(), chemin.end());
        return chemin;
    }

    // --- BFS : trouve le chemin le plus court vers la sortie ---
    vector<pair<int,int>> trouverChemin() {
        pair<int,int> depart  = {joueurX, joueurY};
        pair<int,int> arrivee = {sortieX, sortieY};

        int hauteur = grille.size();
        int largeur = grille[0].size();

        queue<pair<int,int>> file;
        vector<vector<bool>> visite(hauteur, vector<bool>(largeur, false));
        vector<vector<pair<int,int>>> parent(
            hauteur, vector<pair<int,int>>(largeur, {-1, -1}));

        file.push(depart);
        visite[depart.first][depart.second] = true;

        int dx[4] = {-1, 1,  0, 0};
        int dy[4] = { 0, 0, -1, 1};

        while (!file.empty()) {
            pair<int,int> courant = file.front();
            file.pop();

            if (courant == arrivee)
                return reconstruireChemin(parent, depart, arrivee);

            for (int i = 0; i < 4; i++) {
                int nx = courant.first  + dx[i];
                int ny = courant.second + dy[i];

                bool dansLaGrille = (nx >= 0 && nx < hauteur &&
                                     ny >= 0 && ny < largeur);

                if (dansLaGrille && !visite[nx][ny]
                && grille[nx][ny]->afficher() != '#')
                {
                    visite[nx][ny] = true;
                    parent[nx][ny] = courant;
                    file.push({nx, ny});
                }
            }
        }
        return {};
    }

    // --- Affichage ASCII avec option chemin BFS ---
    void afficher(bool montrerChemin = false) {
        vector<pair<int,int>> chemin;
        if (montrerChemin)
            chemin = trouverChemin();

        for (int i = 0; i < (int)grille.size(); i++) {
            for (int j = 0; j < (int)grille[i].size(); j++) {

                if (i == joueurX && j == joueurY) {
                    cout << "@";
                } else if (i == sortieX && j == sortieY) {
                    cout << "S";
                } else if (montrerChemin) {
                    bool surChemin = false;
                    for (pair<int,int>& p : chemin)
                        if (p.first == i && p.second == j) { surChemin = true; break; }
                    cout << (surChemin ? '.' : grille[i][j]->afficher());
                } else {
                    cout << grille[i][j]->afficher();
                }
            }
            cout << "\n";
        }

        if (montrerChemin) {
            if (chemin.empty())
                cout << "\n  Aucun chemin vers la sortie !\n";
            else
                cout << "\nDistance jusqu'a la sortie : "
                     << chemin.size() - 1 << " cases\n";
        }
    }

    // -----------------------------------------------------------
    // sauvegarder(nomFichier)
    // Ecrit l'etat actuel du donjon dans un fichier .txt
    // ofstream = output file stream : fonctionne comme cout
    // mais ecrit dans un fichier au lieu de la console
    // -----------------------------------------------------------
    void sauvegarder(string nomFichier) {
        ofstream fichier(nomFichier); // ouvre ou cree le fichier

        if (!fichier) {
            cout << "Erreur : impossible d'ouvrir " << nomFichier << "\n";
            return;
        }

        for (int i = 0; i < (int)grille.size(); i++) {
            for (int j = 0; j < (int)grille[i].size(); j++) {
                if (i == joueurX && j == joueurY)
                    fichier << '@';
                else if (i == sortieX && j == sortieY)
                    fichier << 'S';
                else
                    fichier << grille[i][j]->afficher();
            }
            fichier << "\n";
        }

        fichier.close();
        cout << "Donjon sauvegarde dans \"" << nomFichier << "\"\n";
    }
};

// --- Surcharge operator<< ---
ostream& operator<<(ostream& os, Donjon& donjon) {
    for (int i = 0; i < donjon.getHauteur(); i++) {
        for (int j = 0; j < donjon.getLargeur(); j++) {
            if (i == donjon.getJoueurX() && j == donjon.getJoueurY())
                os << "@";
            else if (i == donjon.getSortieX() && j == donjon.getSortieY())
                os << "S";
            else
                os << donjon.getCase(i, j);
        }
        os << "\n";
    }
    return os;
}

#endif
