#ifndef DONJON_H
#define DONJON_H

#include <cstdlib> //rand et srand
#include <ctime>
#include <vector>
#include <iostream>
#include <queue>  //pour la queue utilisé dans bfs
#include <utility>
#include <algorithm>  //pour reverse et swap
#include <fstream>   //pour sauvegarder le donjon dans un fichier .txt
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

    //getter
    int getJoueurX() { return joueurX; } //ligne 
    int getJoueurY() { return joueurY; }  //colonne
    int getSortieX() { return sortieX; }
    int getSortieY() { return sortieY; }
    int getHauteur() { return (int)grille.size(); }  //retourne le nb de ligne
    int getLargeur() { return (int)grille[0].size(); }  //retourne le nb de colonne
    char getCase(int i, int j) { return grille[i][j]->afficher(); }

    
    //ici on cherche a mettre a jour la position du joueur dans le donjon
    void setJoueurPos(int x, int y) {
        joueurX = x;
        joueurY = y;
    }

    //retourne le pointeur case*
    Case* getCasePtr(int i, int j) {
        return grille[i][j];
    }

    //ici on cherche a remplacer la case (i,j) par un nouveau type
    void setCase(int i, int j, TypeCase type) {
        delete grille[i][j];
        grille[i][j] = CaseFactory::creerCase(type);
    }

    //destructeur pour liberer la memeoir 
    ~Donjon() {
        for (int i = 0; i < (int)grille.size(); i++) {
            for (int j = 0; j < (int)grille[i].size(); j++) {
                delete grille[i][j];
                grille[i][j] = nullptr;
            }
        }
    }

    /** 
     * cette fonction generer() cree un donjon en plusieur etapes:
     * remplit toute la grille avec des murs
     * puis cruse les passage avec le recursive backtraking
     * on a choisi de placer la sortie en bas a droite 
     * puis placer aleatoirement des tresors, monstres et pieges
     * puis appel casserMursAleatoires pour cree des chemin alternatifs
    */

    void generer(int largeur, int hauteur) {
        srand(time(0));

        grille.resize(hauteur, vector<Case*>(largeur));

        //on cherche a rmplir toutes la grille de murs
        for (int i = 0; i < hauteur; i++)
            for (int j = 0; j < largeur; j++)
                grille[i][j] = CaseFactory::creerCase(MUR); //chaque case est un mur

        genererLabyrinthe(1, 1); //appele la fonction pour commencer a creuser les passages par back tracking

        //placement du joueur
        joueurX = 1;
        joueurY = 1;

        //ici on cherche la sortie 
        sortieX = grille.size() - 2; //avant derniere ligne car la derniere est un murs

        //ici on cherche a parcourir les colonnes de droite a gauche
        //et si la case n'est pas un mur alors on place la sortie
        for (int j = grille[0].size() - 2; j > 1; j--) {
            if (grille[sortieX][j]->afficher() != '#') {
                sortieY = j;
                break; //pour arreter la recherche
            }
        }

        //ici on supprime l'ancinne case et on la remplace par un passage
        delete grille[sortieX][sortieY];  
        grille[sortieX][sortieY] = CaseFactory::creerCase(PASSAGE);  



        placerElements();
        casserMursAleatoires(10); //casse aleatoirement 10 murs
    }

    

    /**
     * cette fonction place aleatoirement des tresors, monstres et pieges
     * probabilites: 5% tresor, 3% monstres, 2% pieges, 90% passages 
     * evite la case du joueur et de la sortie
     */

    
    void placerElements() {

        for (int i = 0; i < (int)grille.size(); i++) {
            for (int j = 0; j < (int)grille[i].size(); j++) {

                if (i == joueurX && j == joueurY) continue;
                if (i == sortieX && j == sortieY) continue;
                if (grille[i][j]->afficher() != ' ')  continue;

                int r = rand() % 100;  //nombre aleatoir entre 0 et 99

                if (r < 5) { //5%de chance
                    delete grille[i][j];
                    grille[i][j] = CaseFactory::creerCase(TRESOR);
                } else if (r < 8) { //3%
                    delete grille[i][j];
                    grille[i][j] = CaseFactory::creerCase(MONSTRE);
                } else if (r < 10) { //2%
                    delete grille[i][j];
                    grille[i][j] = CaseFactory::creerCase(PIEGE);
                }
            }
        }
    }


    /**
     * cette fonction sert d'algorithm de generation du labyrinth par recursive backtracking
     * depuis la case (x,y) creuse des passages dans 4 direction melangees aleatoirement
     */
    
    void genererLabyrinthe(int x, int y) {

        delete grille[x][y]; //pour liberer la case actuelle (mure)
        grille[x][y] = CaseFactory::creerCase(PASSAGE); //on remplace cette case par un passage 

        int directions[4][2] = {
            {-2, 0},  //monte de 2 ligne
            {2, 0},  //descend de 2 ligne
            {0, -2},  //pour aller a gauche de 2 colonne
            {0, 2}   //pour aller a droite de 2 colonne
        };

        //2 ligne/colonne et pas 1 parceque l'algorithme creuse en sautant de 1 case

        //melanger les directios
        for (int i = 0; i < 4; i++) {
            int r = rand() % 4;
            swap(directions[i], directions[r]);  //echanger les 2 directions
        }


        //explorer chaque direction
        for (int i = 0; i < 4; i++) {
            int nx = x + directions[i][0];
            int ny = y + directions[i][1];

            //on verifie que nx et ny sont dans la grille
            if (nx > 0 && nx < (int)grille.size() - 1 &&
                ny > 0 && ny < (int)grille[0].size() - 1) {

                    //on verifie que la case cible est encore un mure si c'est le cas on case le mur du milieu
                if (grille[nx][ny]->afficher() == '#') {
                    int mx = x + directions[i][0] / 2;
                    int my = y + directions[i][1] / 2;

                    //on libert la case et on met un passage 
                    delete grille[mx][my];
                    grille[mx][my] = CaseFactory::creerCase(PASSAGE);

                    //on repart depuis la cible(nx,ny)
                    genererLabyrinthe(nx, ny);
                }
            }
        }
    }

    
    /**
     * cette fonction casse aleatoirement des murs pour cree des chemin alternatifs dans le labyrinthe
     * evite d'etre bloqué avec un monstre sans s'echapper
     * evite les bords de la grille
     */

    void casserMursAleatoires(int nb = 10) {

        for (int i = 0; i < nb; i++) {

            int x = 1 + rand() % (grille.size() - 2);  //ligne aleatoire
            int y = 1 + rand() % (grille[0].size() - 2);

            //si c'est un mur on le supprime
            if (grille[x][y]->afficher() == '#') {
                delete grille[x][y];
                grille[x][y] = CaseFactory::creerCase(PASSAGE);
            }
        }
    }


    /**
     * reconstruit le chemin depuis le depart jusqu'a l'arrivee
     * en remontant le tableau parent case par case
     * retourne la liste ordonnee des cases du chemin
     */

    
    vector<pair<int,int>> reconstruireChemin(
        vector<vector<pair<int,int>>>& parent,
        pair<int,int> depart,
        pair<int,int> arrivee)

        //on passe le vrai tableau et non pas la copie (&)
    {
        vector<pair<int,int>> chemin; //on cree une liste vide du chemin 
        pair<int,int> courant = arrivee; //la case courante est considere comme l'arrivee car on commence par la sortie et on remonte 
        //jusqu'au joueur


        while (courant != depart) {
            chemin.push_back(courant);  //on ajoute la case courante a la fin de la liste chemin
            courant = parent[courant.first][courant.second]; //on remonte d'une cas en consultant parent 
        }

        //on ajoute le depart a la fin de la liste chemin
        chemin.push_back(depart);
        reverse(chemin.begin(), chemin.end()); //on inverse la liste chemin  pour avoir la liste dans l'odre cad du joueur a la sortie
        return chemin;
    }

    
    /**
     * algorithme BFS 
     * sert a trouver le chemin le plus court entre la position actuelle du joueur
     * et la sortie 
     * retourne soit la liste des cases du chemin soit une liste vide si aucun chemin n'existe
     */

    vector<pair<int,int>> trouverChemin() {

        //definition du depart et de l'arrivee
        pair<int,int> depart  = {joueurX, joueurY};
        pair<int,int> arrivee = {sortieX, sortieY};

        int hauteur = grille.size();
        int largeur = grille[0].size();


        //definition des variable de l'algorithme (la file,les case visité et le parent)
        queue<pair<int,int>> file;

        //tableau 2D
        vector<vector<bool>> visite(hauteur, vector<bool>(largeur, false));
        vector<vector<pair<int,int>>> parent(
            hauteur, vector<pair<int,int>>(largeur, {-1, -1}));


        //on demarre on met de depart dans la file
        file.push(depart); //on rentre par derriere
        visite[depart.first][depart.second] = true; //on marque e depart comme visité

        int dx[4] = {-1, 1,  0, 0};  //deplacement en ligne 
        int dy[4] = { 0, 0, -1, 1};  //deplacement en colonne

        //tant que la file n'est pas vide 
        //on regarde la case en tete
        //et on la retire de la file
        while (!file.empty()) {
            pair<int,int> courant = file.front();
            file.pop();


            //si la case qu'on vient de sortir de la file c'est la sortie alors on appele reconstruirChemin
            if (courant == arrivee)
                return reconstruireChemin(parent, depart, arrivee);


            //on explore les 4 voisins
            for (int i = 0; i < 4; i++) {
                int nx = courant.first  + dx[i];  //ligne du voisin 
                int ny = courant.second + dy[i];  //colonne du voisin


                //on lance une verification avant d'accepter le voisin
                //le voisin est accepter si il est dans la grille
                //pas deja visité
                //il n'est pas un mur
                bool dansLaGrille = (nx >= 0 && nx < hauteur &&
                                ny >= 0 && ny < largeur);

                if (dansLaGrille && !visite[nx][ny]
                && grille[nx][ny]->afficher() != '#')
                {
                    visite[nx][ny] = true; //si il est accepté on le marque comme visité
                    parent[nx][ny] = courant;  //on note d'ou il vient
                    file.push({nx, ny});  //on l'ajout a la fil
                }
            }
        }
        return {};
    }


    /**
     * cette fonction permet d'afficher le donjon en ASCII dans la console
     * si montrerChemin est true alors calcule le BFS et marque le chemin optimal
     * affiche la distance en nombre de cases jusqu'a la sortie
     */

    
    void afficher(bool montrerChemin = false) {
        vector<pair<int,int>> chemin; //on cree une liste vide au depart
        if (montrerChemin)
            chemin = trouverChemin();  //si montrerChemin true on remplie la liste vide

        for (int i = 0; i < (int)grille.size(); i++) {
            for (int j = 0; j < (int)grille[i].size(); j++) {

                if (i == joueurX && j == joueurY) {
                    cout << "@";
                }else if (i == sortieX && j == sortieY) {
                    cout << "S";
                }else if (montrerChemin) {
                    bool surChemin = false;

                    //ici on cherche si la case actuelle correspond a une position du chemin
                    for (pair<int,int>& p : chemin)
                        if (p.first == i && p.second == j) {
                            surChemin = true;  //on met surChemin true
                            break; }
                    cout << (surChemin ? '.' : grille[i][j]->afficher()); //si surchemin est true  alors ona afficher "." sinon on affiche la case a la position (i,j)
                } else {
                    cout << grille[i][j]->afficher();
                }
            }
            cout << "\n";
        }

        //afficher la distance
        if (montrerChemin) {
            if (chemin.empty())
                cout << "\n  Aucun chemin vers la sortie !\n";
            else
                cout << "\nDistance jusqu'a la sortie : "
                    << chemin.size() - 1 << " cases\n";
        } 
        //ici on a fait chemin.size()-1 car le depart ne compte pas 
    }


    /**
     * cette fonction sauvegarde l'etat actuel du donjon dans la fichier texte
     */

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


//ici on a utilisé la surcharge d'operateur <<

ostream& operator<<(ostream& os, Donjon& donjon) {
    //parcours chaque ligne puis chaque colonne

    for (int i = 0; i < donjon.getHauteur(); i++) {
        for (int j = 0; j < donjon.getLargeur(); j++) {
            if (i == donjon.getJoueurX() && j == donjon.getJoueurY())
                os << "@";
            else if (i == donjon.getSortieX() && j == donjon.getSortieY())
                os << "S";
            else
                os << donjon.getCase(i, j); //affiche le caractere de la case
        }
        os << "\n";
    }
    return os;
}

#endif
