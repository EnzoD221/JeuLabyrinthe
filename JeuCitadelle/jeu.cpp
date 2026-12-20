#include <cctype>
#include <fstream>
#include <iostream>
#include <termios.h>
#include <unistd.h>

#include "affichage.h"
#include "chemin.h"
#include "jeu.h"
#include "labyrinthe.h"
#include "scores.h"

using namespace std;

// ---------- Configuration (TP 13) ----------

void insertIfNotExists (map<string, char> & maMap, const string & cle, char valeur) {
    if (maMap.find(cle) == maMap.end()) maMap[cle] = valeur;
}

map<string, char> chargerConfigYAML (const string & nomFichier,
                                     const map<string, char> & configDefaut) {
    map<string, char> config;
    ifstream fichier (nomFichier.c_str());
    string texte;

    while (getline(fichier, texte)) {
        size_t deuxPoints = texte.find(kSeparateur);
        if (deuxPoints == string::npos) continue;
        size_t debut = texte.find_first_not_of(kEmpty, deuxPoints + 1);
        if (debut != string::npos) config[texte.substr(0, deuxPoints)] = texte[debut];
    }

    // Les valeurs absentes du fichier prennent la valeur par defaut
    for (const pair<const string, char> & paire : configDefaut)
        insertIfNotExists(config, paire.first, paire.second);
    return config;
}

void initParams (parametres & params, const string & nomFichierConfig) {
    map<string, char> config = chargerConfigYAML(nomFichierConfig, kConfigDefaut);
    params.toucheHaut     = config[kCleToucheHaut];
    params.toucheBas      = config[kCleToucheBas];
    params.toucheGauche   = config[kCleToucheGauche];
    params.toucheDroite   = config[kCleToucheDroite];
    params.symboleJoueur  = config[kCleSymboleJoueur];
    params.symboleDrapeau = config[kCleSymboleDrapeau];
}

// ---------- Clavier ----------

// Lit une touche sans Entree (fonction fournie au TP 10)
char getch () {
    char buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio);
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);

    if (read(STDIN_FILENO, &buf, 1) < 0) buf = 0;

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio);
    return buf;
}

void attendTouche () {
    cout << "(appuyez sur une touche)" << endl;
    getch();
}

// ---------- Regles ----------

void initMat (matrice2D & mat, unsigned nbLignes, unsigned nbColonnes,
              position & posJoueur, position & posDrapeau) {
    genererLabyrinthe(mat, nbLignes, nbColonnes, posJoueur, posDrapeau);
}

bool estNuit (unsigned tour) {
    return (tour / kPeriodeJourNuit) % 2 == 1;
}

bool moveToken (matrice2D & mat, char deplacement, joueur & j, const parametres & params) {
    char touche = static_cast<char>(tolower(deplacement));   // accepte les majuscules
    position arrivee = j.pos;

    if (touche == params.toucheGauche)      --arrivee.abscisse;
    else if (touche == params.toucheDroite) ++arrivee.abscisse;
    else if (touche == params.toucheHaut)   --arrivee.ordonnee;
    else if (touche == params.toucheBas)    ++arrivee.ordonnee;
    else return false;                      // touche inconnue

    // Hors de la grille
    if (arrivee.ordonnee >= mat.size() || arrivee.abscisse >= mat[0].size()) return false;

    char & contenu = mat[arrivee.ordonnee][arrivee.abscisse];
    if (contenu == params.symboleMur) return false;
    if (contenu == kPorte) {
        if (j.nbCles == 0) return false;    // porte fermee
        --j.nbCles;
        contenu = params.symboleVide;
    }
    if (contenu == kCle) {
        ++j.nbCles;
        contenu = params.symboleVide;
    }

    j.pos = arrivee;
    ++j.nbCoup;
    return true;
}

// Un garde touche un joueur : +5 coups et retour au depart
void verifieContacts (etatJeu & jeu) {
    for (joueur & j : jeu.joueurs) {
        for (const position & garde : jeu.gardes) {
            if (memePosition(j.pos, garde)) {
                j.nbCoup += kPenalite;
                j.pos = jeu.posDepart;
            }
        }
    }
}

void finDeTour (etatJeu & jeu) {
    verifieContacts(jeu);
    deplaceGardes(jeu);
    verifieContacts(jeu);
    ++jeu.tour;
}

int gagnant (const etatJeu & jeu) {
    for (unsigned i = 0; i < jeu.joueurs.size(); ++i)
        if (memePosition(jeu.joueurs[i].pos, jeu.posDrapeau)) return static_cast<int>(i);
    return kAucunGagnant;
}

// ---------- Deroulement d'une partie ----------

// Repose la question tant que la saisie n'est pas un nombre entre 1 et maximum
unsigned demandeNombre (const string & question, unsigned maximum) {
    unsigned nombre = 0;
    while (nombre < 1 || nombre > maximum) {
        cout << question << " (1 a " << maximum << ") : ";
        if (!(cin >> nombre)) {   // ce n'est pas un nombre
            cin.clear();
            cin.ignore(kLigneMax, '\n');
            nombre = 0;
        }
    }
    return nombre;
}

void initJoueurs (etatJeu & jeu, unsigned nbJoueurs) {
    joueur nouveau = {jeu.posDepart, 0, 0};
    jeu.joueurs.clear();
    jeu.joueurs.push_back(nouveau);
    if (nbJoueurs == 2) jeu.joueurs.push_back(nouveau);
    jeu.tour = 0;
}

// Joue jusqu'a ce qu'un joueur atteigne le drapeau, renvoie son indice
int jouerNiveau (etatJeu & jeu, const parametres & params) {
    parametres paramsJoueur2 = params;
    paramsJoueur2.toucheHaut   = kToucheHautJoueur2;
    paramsJoueur2.toucheBas    = kToucheBasJoueur2;
    paramsJoueur2.toucheGauche = kToucheGaucheJoueur2;
    paramsJoueur2.toucheDroite = kToucheDroiteJoueur2;

    while (true) {
        clearScreen();
        showmatrice2D(jeu, params);
        afficheHUD(jeu);
        char touche = getch();

        for (unsigned i = 0; i < jeu.joueurs.size(); ++i) {
            joueur & j = jeu.joueurs[i];
            parametres touches = params;
            if (i == 1) touches = paramsJoueur2;
            if (!moveToken(jeu.mat, touche, j, touches)) continue;   // pas sa touche, ou bloque

            int vainqueur = gagnant(jeu);
            if (vainqueur != kAucunGagnant) return vainqueur;

            // Piege actif seulement le jour
            if (jeu.mat[j.pos.ordonnee][j.pos.abscisse] == kPiege && !estNuit(jeu.tour))
                j.nbCoup += kPenalite;
            finDeTour(jeu);
        }
    }
}

// Demande le pseudo, enregistre le score et affiche le Top 10
void enregistreScore (unsigned nbCoups, const string & niveau) {
    score s;
    cout << "Votre pseudo (sans espace) : ";
    cin >> s.pseudo;
    s.nbCoups = nbCoups;
    s.niveau = niveau;

    const string fichier = kDossierDonnees + kFichierScores;
    vector<score> scores = chargerScores(fichier);
    ajouterScore(scores, s);
    sauvegarderScores(fichier, scores);
    afficherTop10(scores);
    attendTouche();
}

// Charge un niveau puis range les gardes a part
bool chargerNiveau (etatJeu & jeu, const string & nom, const parametres & params) {
    if (!initJeuFichier(kDossierDonnees + kDossierNiveaux + nom, jeu.mat,
                        jeu.posDepart, jeu.posDrapeau, params))
        return false;

    // Le joueur et le drapeau sont affiches a partir de leurs positions
    jeu.mat[jeu.posDepart.ordonnee][jeu.posDepart.abscisse]   = params.symboleVide;
    jeu.mat[jeu.posDrapeau.ordonnee][jeu.posDrapeau.abscisse] = params.symboleVide;

    jeu.gardes.clear();
    for (unsigned y = 0; y < jeu.mat.size(); ++y) {
        for (unsigned x = 0; x < jeu.mat[y].size(); ++x) {
            if (jeu.mat[y][x] == kGarde) {
                jeu.gardes.push_back({x, y});
                jeu.mat[y][x] = params.symboleVide;
            }
        }
    }
    return true;
}

// ---------- Modes de jeu ----------

void partieAleatoire (const parametres & params) {
    unsigned nbJoueurs  = demandeNombre("Nombre de joueurs", kNbJoueursMax);
    unsigned nbLignes   = demandeNombre("Nombre de lignes", kTailleMax);
    unsigned nbColonnes = demandeNombre("Nombre de colonnes", kTailleMax);

    etatJeu jeu;
    initMat(jeu.mat, nbLignes, nbColonnes, jeu.posDepart, jeu.posDrapeau);
    jeu.gardes.clear();   // pas de garde dans un labyrinthe aleatoire
    initJoueurs(jeu, nbJoueurs);

    int vainqueur = jouerNiveau(jeu, params);
    clearScreen();
    afficheFinDePartie(jeu, vainqueur);
    enregistreScore(jeu.joueurs[vainqueur].nbCoup, kNiveauAleatoire);
}

void partieFichier (const parametres & params) {
    string nom;
    cout << "Nom du fichier (ex : niveau1.yaml) : ";
    cin >> nom;
    unsigned nbJoueurs = demandeNombre("Nombre de joueurs", kNbJoueursMax);

    etatJeu jeu;
    if (!chargerNiveau(jeu, nom, params)) {
        attendTouche();
        return;
    }
    initJoueurs(jeu, nbJoueurs);

    int vainqueur = jouerNiveau(jeu, params);
    clearScreen();
    afficheFinDePartie(jeu, vainqueur);
    enregistreScore(jeu.joueurs[vainqueur].nbCoup, nom);
}

void campagne (const parametres & params) {
    unsigned nbJoueurs = demandeNombre("Nombre de joueurs", kNbJoueursMax);
    unsigned total = 0;
    int vainqueur = 0;
    etatJeu jeu;

    for (unsigned niveau = 0; niveau < kNbNiveaux; ++niveau) {
        if (!chargerNiveau(jeu, kFichiersNiveaux[niveau], params)) {
            attendTouche();
            return;
        }
        initJoueurs(jeu, nbJoueurs);
        vainqueur = jouerNiveau(jeu, params);
        total += jeu.joueurs[vainqueur].nbCoup;
    }

    clearScreen();
    afficheFinDePartie(jeu, vainqueur);
    cout << "Total de la campagne : " << total << " coups" << endl;
    enregistreScore(total, kNiveauCampagne);
}
