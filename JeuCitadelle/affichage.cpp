#include <fstream>

#include "affichage.h"
#include "jeu.h"
#include "labyrinthe.h"

using namespace std;

void clearScreen () {
    cout << "\033[H\033[2J";
}

void couleur (const unsigned & coul) {
    cout << "\033[" << coul << "m";
}

// Affiche une case avec sa couleur : joueurs, drapeau, gardes, puis le decor
void afficheCase (const etatJeu & jeu, const position & pos, const parametres & params) {
    char symbole = jeu.mat[pos.ordonnee][pos.abscisse];
    for (const position & garde : jeu.gardes)
        if (memePosition(garde, pos)) symbole = kGarde;
    if (memePosition(jeu.posDrapeau, pos)) symbole = params.symboleDrapeau;
    if (jeu.joueurs.size() > 1 && memePosition(jeu.joueurs[1].pos, pos)) symbole = kSymboleJoueur2;
    if (memePosition(jeu.joueurs[0].pos, pos)) symbole = params.symboleJoueur;

    if (symbole == params.symboleJoueur)       couleur(params.couleurJoueur);
    else if (symbole == kSymboleJoueur2)       couleur(kVert);
    else if (symbole == params.symboleDrapeau) couleur(params.couleurDrapeau);
    else if (symbole == params.symboleMur)     couleur(params.couleurMur);
    else if (symbole == kGarde)                couleur(kCyan);
    else if (symbole == kCle || symbole == kPorte) couleur(kJaune);
    else if (symbole == kPiege)                couleur(kRouge);

    // La nuit, les pieges sont inactifs : affiches en minuscule
    if (symbole == kPiege && estNuit(jeu.tour)) symbole = kPiegeInactif;

    cout << symbole;
    couleur(kReset);
}

void showmatrice2D (const etatJeu & jeu, const parametres & params) {
    unsigned rayon = estNuit(jeu.tour) ? kRayonNuit : kRayonJour;
    string bordure (jeu.mat[0].size() + 2, kBordureH);

    cout << bordure << endl;
    for (unsigned y = 0; y < jeu.mat.size(); ++y) {
        cout << kBordureV;
        for (unsigned x = 0; x < jeu.mat[y].size(); ++x) {
            position pos = {x, y};
            bool visible = false;   // brouillard de guerre
            for (const joueur & j : jeu.joueurs)
                if (distanceCases(j.pos, pos) <= rayon) visible = true;

            if (visible) afficheCase(jeu, pos, params);
            else         cout << kBrouillard;
        }
        cout << kBordureV << endl;
    }
    cout << bordure << endl;
}

void afficheHUD (const etatJeu & jeu) {
    cout << "Tour " << jeu.tour << " - " << (estNuit(jeu.tour) ? kTexteNuit : kTexteJour) << endl;
    for (unsigned i = 0; i < jeu.joueurs.size(); ++i)
        cout << "Joueur " << i + 1 << " : " << jeu.joueurs[i].nbCoup << " coups, "
             << jeu.joueurs[i].nbCles << " cle(s)" << endl;
}

void afficheMenu () {
    cout << "=== CAPTURE THE FLAG ===" << endl;
    cout << kChoixAleatoire << " - Labyrinthe aleatoire" << endl;
    cout << kChoixFichier   << " - Charger un niveau" << endl;
    cout << kChoixCampagne  << " - Campagne" << endl;
    cout << kChoixTop10     << " - Top 10" << endl;
    cout << kChoixRegles    << " - Regles du jeu" << endl;
    cout << kChoixQuitter   << " - Quitter" << endl;
}

void afficheRegles (const string & nomFichier) {
    ifstream fichier (nomFichier.c_str());
    string texte;
    while (getline(fichier, texte)) cout << texte << endl;
}

void afficheFinDePartie (const etatJeu & jeu, int vainqueur) {
    cout << "=== FIN DE PARTIE ===" << endl;
    cout << "Victoire du joueur " << vainqueur + 1 << " en " << jeu.tour + 1 << " tours" << endl;
    for (unsigned i = 0; i < jeu.joueurs.size(); ++i)
        cout << "Joueur " << i + 1 << " : " << jeu.joueurs[i].nbCoup << " coups" << endl;
}

void afficherTop10 (const vector<score> & listeScores) {
    cout << "=== TOP " << kNbMeilleursScores << " ===" << endl;
    for (unsigned i = 0; i < listeScores.size(); ++i) {
        if (i == 0) couleur(kJaune);
        cout << i + 1 << ". " << listeScores[i].pseudo << " : " << listeScores[i].nbCoups
             << " coups (" << listeScores[i].niveau << ")" << endl;
        couleur(kReset);
    }
}
