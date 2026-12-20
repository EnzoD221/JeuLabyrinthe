#include <cstdlib>
#include <ctime>

#include "affichage.h"
#include "jeu.h"
#include "scores.h"

using namespace std;

// Boucle principale : le menu
void ppal () {
    srand(static_cast<unsigned>(time(NULL)));

    parametres params;
    initParams(params, kDossierDonnees + kFichierConfig);

    char choix;
    do {
        clearScreen();
        afficheMenu();
        choix = getch();
        clearScreen();

        if (choix == kChoixAleatoire) {
            partieAleatoire(params);
        } else if (choix == kChoixFichier) {
            partieFichier(params);
        } else if (choix == kChoixCampagne) {
            campagne(params);
        } else if (choix == kChoixTop10) {
            afficherTop10(chargerScores(kDossierDonnees + kFichierScores));
            attendTouche();
        } else if (choix == kChoixRegles) {
            afficheRegles(kDossierDonnees + kFichierRegles);
            attendTouche();
        }
    } while (choix != kChoixQuitter);
}

int main () {
    ppal();
    return 0;
}
