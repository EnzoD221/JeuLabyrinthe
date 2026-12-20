#include <cstdlib>
#include <fstream>
#include <iostream>

#include "labyrinthe.h"

using namespace std;

unsigned ecart (unsigned a, unsigned b) {
    return (a > b) ? a - b : b - a;
}

bool memePosition (const position & a, const position & b) {
    return a.abscisse == b.abscisse && a.ordonnee == b.ordonnee;
}

unsigned distanceCases (const position & a, const position & b) {
    return ecart(a.abscisse, b.abscisse) + ecart(a.ordonnee, b.ordonnee);
}

bool estValide (const matrice2D & mat, const position & pos) {
    // Les positions sont unsigned : sortir a gauche ou en haut donne un tres grand nombre
    if (pos.ordonnee >= mat.size() || pos.abscisse >= mat[0].size()) return false;
    char contenu = mat[pos.ordonnee][pos.abscisse];
    return contenu != kMur && contenu != kPorte;
}

// On part d'une grille pleine de murs et on creuse de 2 cases en 2 cases
void genererLabyrinthe (matrice2D & mat, unsigned nbLignes, unsigned nbColonnes,
                        position & posJoueur, position & posDrapeau) {
    if (nbLignes < kTailleMin)   nbLignes = kTailleMin;
    if (nbColonnes < kTailleMin) nbColonnes = kTailleMin;
    if (nbLignes % 2 == 0)   ++nbLignes;
    if (nbColonnes % 2 == 0) ++nbColonnes;

    mat.assign(nbLignes, ligne(nbColonnes, kMur));
    posJoueur  = {1, 1};
    posDrapeau = {nbColonnes - 2, nbLignes - 2};
    mat[1][1] = kEmpty;

    vector<position> chemin;   // cases par lesquelles on est passe
    chemin.push_back(posJoueur);

    while (!chemin.empty()) {
        position ici = chemin.back();
        unsigned x = ici.abscisse;
        unsigned y = ici.ordonnee;

        // Voisines (a 2 cases) pas encore creusees
        vector<position> voisines;
        if (x > 2 && mat[y][x - 2] == kMur)              voisines.push_back({x - 2, y});
        if (y > 2 && mat[y - 2][x] == kMur)              voisines.push_back({x, y - 2});
        if (x + 2 < nbColonnes && mat[y][x + 2] == kMur) voisines.push_back({x + 2, y});
        if (y + 2 < nbLignes && mat[y + 2][x] == kMur)   voisines.push_back({x, y + 2});

        if (voisines.empty()) {
            chemin.pop_back();   // cul-de-sac : on recule
        } else {
            position suite = voisines[static_cast<unsigned>(rand()) % voisines.size()];
            mat[(y + suite.ordonnee) / 2][(x + suite.abscisse) / 2] = kEmpty;   // mur entre les deux
            mat[suite.ordonnee][suite.abscisse] = kEmpty;
            chemin.push_back(suite);
        }
    }
}

bool initJeuFichier (const string & nomFichier, matrice2D & mat,
                     position & posJoueur, position & posDrapeau,
                     const parametres & params) {
    ifstream ifs (nomFichier.c_str());
    if (!ifs.is_open()) {
        cout << "Erreur : fichier introuvable" << endl;
        return false;
    }

    unsigned nbLignes = 0, nbColonnes = 0;
    string mot;   // sert a lire les mots du fichier ("nbLignes:", "joueur:"...)
    ifs >> mot >> nbLignes >> mot >> nbColonnes
        >> mot >> mot >> posJoueur.ordonnee >> mot >> posJoueur.abscisse
        >> mot >> mot >> posDrapeau.ordonnee >> mot >> posDrapeau.abscisse
        >> mot >> mot;
    getline(ifs, mot);   // fin de la ligne "grille: |"
    if (!ifs) {
        cout << "Erreur : format incorrect" << endl;
        return false;
    }

    mat.assign(nbLignes, ligne(nbColonnes, params.symboleVide));
    for (unsigned y = 0; y < nbLignes; ++y) {
        string texte;
        getline(ifs, texte);
        if (texte.size() != kIndentationYaml + nbColonnes) {
            cout << "Erreur : dimensions incorrectes" << endl;
            return false;
        }
        for (unsigned x = 0; x < nbColonnes; ++x) {
            char c = texte[kIndentationYaml + x];
            if (c == kMur)         mat[y][x] = params.symboleMur;
            else if (c != kEmpty)  mat[y][x] = c;
        }
    }

    // estValide refuse aussi les positions hors grille
    if (!estValide(mat, posJoueur) || !estValide(mat, posDrapeau)) {
        cout << "Erreur : joueur ou drapeau hors grille ou sur un mur" << endl;
        return false;
    }
    mat[posJoueur.ordonnee][posJoueur.abscisse]   = params.symboleJoueur;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = params.symboleDrapeau;
    return true;
}
