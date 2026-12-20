#include <fstream>

#include "scores.h"

using namespace std;

// Le fichier est lu mot par mot : apres "pseudo:" viennent le pseudo, "nbCoups:", le nombre, "niveau:", le niveau
vector<score> chargerScores (const string & nomFichier) {
    vector<score> scores;
    ifstream fichier (nomFichier.c_str());
    string mot;

    while (fichier >> mot) {
        if (mot == kClePseudo) {
            score s;
            fichier >> s.pseudo >> mot >> s.nbCoups >> mot >> s.niveau;
            scores.push_back(s);
        }
    }
    return scores;
}

// Tri par selection : le plus petit nombre de coups en premier
void trierScores (vector<score> & listeScores) {
    for (unsigned i = 0; i < listeScores.size(); ++i) {
        unsigned plusPetit = i;
        for (unsigned j = i + 1; j < listeScores.size(); ++j) {
            if (listeScores[j].nbCoups < listeScores[plusPetit].nbCoups) plusPetit = j;
        }
        score temporaire = listeScores[i];
        listeScores[i] = listeScores[plusPetit];
        listeScores[plusPetit] = temporaire;
    }
}

void ajouterScore (vector<score> & listeScores, const score & nouveauScore) {
    listeScores.push_back(nouveauScore);
    trierScores(listeScores);
    if (listeScores.size() > kNbMeilleursScores) listeScores.resize(kNbMeilleursScores);
}

bool sauvegarderScores (const string & nomFichier, const vector<score> & listeScores) {
    ofstream fichier (nomFichier.c_str());
    if (!fichier) return false;
    fichier << kCleScores << endl;
    for (const score & s : listeScores) {
        fichier << "  - " << kClePseudo  << " " << s.pseudo  << endl;
        fichier << "    " << kCleNbCoups << " " << s.nbCoups << endl;
        fichier << "    " << kCleNiveau  << " " << s.niveau  << endl;
    }
    return true;
}
