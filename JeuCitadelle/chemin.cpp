#include <cstdlib>

#include "chemin.h"
#include "labyrinthe.h"

using namespace std;

position pasVers (position depart, const position & cible) {
    if (depart.abscisse < cible.abscisse)      ++depart.abscisse;
    else if (depart.abscisse > cible.abscisse) --depart.abscisse;
    else if (depart.ordonnee < cible.ordonnee) ++depart.ordonnee;
    else if (depart.ordonnee > cible.ordonnee) --depart.ordonnee;
    return depart;
}

bool voitJoueur (const matrice2D & mat, position garde, const position & cible) {
    if (garde.abscisse != cible.abscisse && garde.ordonnee != cible.ordonnee) return false;
    if (distanceCases(garde, cible) > kRayonGarde) return false;

    // On avance vers le joueur : un mur sur le chemin cache le joueur
    while (!memePosition(garde, cible)) {
        garde = pasVers(garde, cible);
        if (!estValide(mat, garde)) return false;
    }
    return true;
}

void deplaceGardes (etatJeu & jeu) {
    for (position & garde : jeu.gardes) {
        position suite = garde;
        bool poursuite = false;

        // Poursuite : un pas vers le joueur vu
        for (const joueur & j : jeu.joueurs) {
            if (!poursuite && voitJoueur(jeu.mat, garde, j.pos)) {
                suite = pasVers(garde, j.pos);
                poursuite = true;
            }
        }

        // Sinon : une direction au hasard
        if (!poursuite) {
            int direction = rand() % kNbDirections;
            if (direction == 0)      --suite.abscisse;
            else if (direction == 1) ++suite.abscisse;
            else if (direction == 2) --suite.ordonnee;
            else                     ++suite.ordonnee;
        }

        if (estValide(jeu.mat, suite)) garde = suite;
    }
}
