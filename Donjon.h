#ifndef DONJON_H
#define DONJON_H



#include <cstdlib> //pour rand()
#include <ctime>   
#include <vector>
#include <iostream>

#include <queue>
#include <utility>

#include <algorithm>


#include "CaseFactory.h"  //pour utiliser la classe casefactory

using namespace std;

class Donjon {
private:
    vector<vector<Case*>> grille;
    //chaque case du tableau grille continet un Case*


    
    // case* veut dire pointeur vers une case et chaque case peut eter mur ,tresor ...
    // vector<int> t;
    //donc : vector<vector<...>>
    //tableau de tableaux

    int joueurX= 0;
    int joueurY=0;

    //ici j'ajoute une sortie 
    int sortieX =1;
    int sortieY = 1; //valeur par defaut au cas ou il trouve pas la sortie 
    
public:


int getJoueurX(){ return joueurX;}
int getJoueurY(){return joueurY;}
int getSortieX(){return sortieX;}
int getSortieY(){return sortieY;} 
int getHauteur() {return (int)grille.size();}
int getLargeur() {return (int)grille[0].size();}
char getCase(int i, int j) { return grille[i][j]->afficher();}


//ici j'ajoute un destrcteur pour liberer la memoir
    ~Donjon(){
        for (int i =0; i<grille.size(); i++){
            for (int j=0; j<grille[i].size(); j++){
                delete grille[i][j];
                grille[i][j]=nullptr;
            }
        }
    }




    //ici on genere une grille
    void generer(int largeur, int hauteur) {

    srand(time(0)); //initialise le random time() ca veut dire heure actuelle

    grille.resize(hauteur, vector<Case*>(largeur));

    for(int i = 0; i < hauteur; i++) {
        for(int j = 0; j < largeur; j++) {

            //fair tout en mure 
            grille[i][j]=CaseFactory::creerCase(MUR);

            //donc ici grille[i][j] recoit un case* (pointeur)
            //docn ca appel la fonction creeCase de la classe CaseFactory 
            //grille point vers un mur


        }
    }

    //point de depart 
    genererLabyrinthe(1,1);

    //ici on positionne le joueur (en haut a gauche)
    joueurX=1;
    joueurY=1;


//sortie
sortieX = grille.size() - 2;  //ici c'est pour trouver la ligne de la sortie 

//ici c'est pour trouver la colonne de la sortie (case vide)
for(int j = grille[0].size() - 2; j > 1; j--) {
    //si ce n'est pas un mur alors 
    if(grille[sortieX][j]->afficher() != '#') {
        sortieY = j;
        break;
    }
}

delete grille[sortieX][sortieY]; //on supprime l'ancienne case avant d'ecraser le pointeur 
grille[sortieX][sortieY] = CaseFactory::creerCase(PASSAGE);
}


//la fonction recursive
void genererLabyrinthe(int x , int y){

    //on supprime l'ancienne case avant d'ecraser la pointeur 
    delete grille[x][y];

    grille[x][y]= CaseFactory::creerCase(PASSAGE);

    int directions[4][2]={
        {-2,0}, {2, 0}, {0, -2}, {0, 2}
    };
    
    //ici on melange les direction 

    for (int i = 0; i<4; i++){
        int r = rand() % 4;
        swap(directions[i], directions[r]);

    }

    for (int i= 0; i<4; i++){
        int nx=x+directions[i][0];
        int ny=y+directions[i][1];

        if(nx > 0 && nx < grille.size()-1 &&
        ny > 0 && ny < grille[0].size()-1) {

            // si mur → on creuse
            if(grille[nx][ny]->afficher() == '#') {

                int mx = x + directions[i][0] / 2;
                int my = y + directions[i][1] / 2;

    
                delete grille[mx][my];
                grille[mx][my] = CaseFactory::creerCase(PASSAGE);


                genererLabyrinthe(nx, ny);
            }
        }

    }
}


//////////////////////////////////////////////////////////////////////

// =========================================================
    // ✅ NOUVEAU : BFS — reconstruction du chemin
    // =========================================================
    // Cette fonction remonte le tableau 'parent' depuis l'arrivée
    // jusqu'au départ pour reconstruire le chemin dans l'ordre.
    //
    // parent[x][y] = la case depuis laquelle on est arrivé en (x,y)
    // On part de l'arrivée, on remonte jusqu'au départ.
    // =========================================================
    vector<pair<int,int>> reconstruireChemin(
        vector<vector<pair<int,int>>>& parent,
        pair<int,int> depart,
        pair<int,int> arrivee)
    {
        // Le chemin final, qu'on va remplir à l'envers puis retourner
        vector<pair<int,int>> chemin;

        // On commence depuis l'arrivée
        pair<int,int> courant = arrivee;

        // On remonte de case en case via le tableau parent
        // jusqu'à arriver au départ
        while(courant != depart) {
            chemin.push_back(courant); // on ajoute la case courante au chemin
            courant = parent[courant.first][courant.second]; // on remonte au parent
        }

        // On ajoute le départ lui-même
        chemin.push_back(depart);

        // Le chemin est actuellement de l'arrivée vers le départ
        // On le retourne pour avoir départ → arrivée
        reverse(chemin.begin(), chemin.end());

        return chemin;
    }




    // =========================================================
    // ✅ NOUVEAU : BFS — algorithme principal
    // =========================================================
    // BFS = Breadth First Search = exploration en LARGEUR
    //
    // Idée : on explore les cases voisines niveau par niveau.
    // Le premier chemin trouvé est forcément le plus court.
    //
    // Structures utilisées :
    //   file    → queue<pair<int,int>>  — cases à explorer
    //   visite  → vector<vector<bool>> — cases déjà vues
    //   parent  → vector<vector<pair<int,int>>> — d'où on vient
    // =========================================================
    vector<pair<int,int>> trouverChemin() {

        // --- Départ = position du joueur, Arrivée = sortie ---
        pair<int,int> depart  = {joueurX, joueurY};
        pair<int,int> arrivee = {sortieX, sortieY};

        int hauteur = grille.size();
        int largeur = grille[0].size();

        // --- La file BFS (FIFO) ---
        // queue = premier entré, premier sorti
        // On y met les cases à explorer
        queue<pair<int,int>> file;

        // --- Tableau des cases visitées ---
        // Au début tout est false (non visité)
        vector<vector<bool>> visite(hauteur, vector<bool>(largeur, false));

        // --- Tableau des parents ---
        // parent[x][y] = la case depuis laquelle on est arrivé en (x,y)
        // Initialisé à {-1,-1} = "personne n'est venu ici encore"
        vector<vector<pair<int,int>>> parent(
            hauteur,
            vector<pair<int,int>>(largeur, {-1, -1})
        );

        // --- Étape 1 : on met le départ dans la file ---
        file.push(depart);
        visite[depart.first][depart.second] = true;

        // --- Les 4 directions possibles : haut, bas, gauche, droite ---
        int dx[4] = {-1, 1,  0, 0};
        int dy[4] = { 0, 0, -1, 1};

        // --- Étape 2 : on explore tant que la file n'est pas vide ---
        while(!file.empty()) {

            // On prend la case en tête de file (la plus ancienne)
            pair<int,int> courant = file.front();
            file.pop(); // on la retire de la file

            // Si on a atteint l'arrivée → on reconstruit et retourne le chemin
            if(courant == arrivee) {
                return reconstruireChemin(parent, depart, arrivee);
            }

            // --- On regarde les 4 voisins de la case courante ---
            for(int i = 0; i < 4; i++) {
                int nx = courant.first  + dx[i]; // nouvelle ligne
                int ny = courant.second + dy[i]; // nouvelle colonne

                // Vérifications avant d'ajouter le voisin :
                bool dansLaGrille = (nx >= 0 && nx < hauteur &&
                                    ny >= 0 && ny < largeur);

                if(dansLaGrille
                && !visite[nx][ny]                      // pas encore visité
                && grille[nx][ny]->afficher() != '#')   // pas un mur
                {
                    visite[nx][ny] = true;              // on le marque visité
                    parent[nx][ny] = courant;           // on note d'où on vient
                    file.push({nx, ny});                // on l'ajoute à la file
                }
            }
        }

        // Si on sort de la boucle sans trouver → aucun chemin
        return {}; // vecteur vide
    }
////////////////////////////////////////////////////////





//ici j'ajoute une fonction pour deplacr le joueur 

void deplacer(char direction){
    int newX= joueurX;
    int newY= joueurY;

    if (direction =='z') newX--;
    if (direction =='s') newX++;
    if (direction =='q') newY--;
    if (direction =='d') newY++;

    if (newX >=0 && newX< grille.size() && 
        newY>=0 && newY < grille[0].size()){

            if(grille[newX][newY]->afficher() != '#'){

            joueurX= newX;
            joueurY= newY;
        }
    }

}

// =========================================================
    // ✅ NOUVEAU : afficher avec chemin BFS en option
    // =========================================================
    // Si 'montrerChemin' est true, on affiche le chemin avec '.'
    // La distance = nombre de cases du chemin - 1
    // =========================================================
    void afficher(bool montrerChemin = false) {

        // On calcule le chemin une seule fois si nécessaire
        vector<pair<int,int>> chemin;
        if(montrerChemin) {
            chemin = trouverChemin();
        }

        for(int i = 0; i < (int)grille.size(); i++) {
            for(int j = 0; j < (int)grille[i].size(); j++) {

                if(i == joueurX && j == joueurY) {
                    cout << "@";
                }
                else if(i == sortieX && j == sortieY) {
                    cout << "S";
                }
                else if(montrerChemin) {
                    // On vérifie si cette case fait partie du chemin
                    bool surChemin = false;
                    for(pair<int,int>& p : chemin) {
                        if(p.first == i && p.second == j) {
                            surChemin = true;
                            break;
                        }
                    }

                    if (surChemin){
                        cout<< '.';
                    }
                    else {
                        cout<< grille[i][j]->afficher();
                    }
                    
            
                }
                else {
                    cout << grille[i][j]->afficher();
                }
            }
            cout << "\n";
        }

        // Affichage de la distance si un chemin existe
        if(montrerChemin) {
            if(chemin.empty()) {
                cout << "\n  Aucun chemin vers la sortie !\n";
            } else {
                // distance = nb de cases - 1 (on ne compte pas le départ)
                cout << "\nDistance jusqu'a la sortie : "
                    << chemin.size() - 1 << " cases\n";
            }
        }
    }

};


// =========================================================
    // ✅ NOUVEAU : surcharge de l'opérateur 
    // =========================================================
    // La prof demande la surcharge d'opérateurs.
    // Ici on surcharge << pour pouvoir faire : cout << monDonjon
    // au lieu de monDonjon.afficher()
    //
    // 'friend' = cette fonction a accès aux membres privés de Donjon
    // 'ostream& os' = le flux de sortie (cout, fichier, etc.)
    // on retourne os pour pouvoir chaîner : cout << d << "fin"
    // =========================================================
    ostream& operator<<(ostream& os, Donjon& donjon) {
        for(int i = 0; i < donjon.getHauteur(); i++) {
            for(int j = 0; j < donjon.getLargeur(); j++) {
                if(i == donjon.getJoueurX() && j == donjon.getJoueurY())
                    os << "@";
                else if(i == donjon.getSortieX() && j == donjon.getSortieY())
                    os << "S";
                else
                    os << donjon.getCase(i,j);
            }
            os << "\n";
        }
        return os;
    }

#endif