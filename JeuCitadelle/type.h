/**
 * @file type.h
 * @brief Types du jeu.
 */
#ifndef TYPE_H
#define TYPE_H

#include <string>
#include <vector>
#include "constantes.h"

using namespace std;

typedef vector<char> ligne;
typedef vector<ligne> matrice2D;

struct position {
    unsigned abscisse;  /**< numero de colonne */
    unsigned ordonnee;  /**< numero de ligne */
};

struct joueur {
    position pos;       /**< case occupee */
    unsigned nbCoup;    /**< nombre de coups */
    unsigned nbCles;    /**< nombre de cles */
};

struct etatJeu {
    matrice2D        mat;         /**< murs, cles, portes, pieges */
    position         posDepart;   /**< case de depart */
    position         posDrapeau;  /**< case du drapeau */
    vector<joueur>   joueurs;     /**< 1 ou 2 joueurs */
    vector<position> gardes;      /**< positions des gardes */
    unsigned         tour;        /**< nombre de tours joues */
};

struct parametres {
    char toucheHaut   = kToucheHautDefaut;
    char toucheBas    = kToucheBasDefaut;
    char toucheGauche = kToucheGaucheDefaut;
    char toucheDroite = kToucheDroiteDefaut;

    char symboleJoueur  = kSymboleJoueur1;
    char symboleDrapeau = kSymboleArrivee;
    char symboleMur     = kMur;
    char symboleVide    = kEmpty;

    unsigned couleurJoueur  = kRouge;
    unsigned couleurDrapeau = kBleu;
    unsigned couleurMur     = kMagenta;
};

struct score {
    string   pseudo;   /**< pseudo du joueur */
    unsigned nbCoups;  /**< nombre de coups */
    string   niveau;   /**< niveau joue */
};

#endif // TYPE_H
