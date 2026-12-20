/**
 * @file constantes.h
 * @brief Toutes les constantes du programme.
 */
#ifndef CONSTANTES_H
#define CONSTANTES_H

#include <map>
#include <string>

using namespace std;

// Couleurs VT100
const unsigned kReset   (0);
const unsigned kNoir    (30);
const unsigned kRouge   (31);
const unsigned kVert    (32);
const unsigned kJaune   (33);
const unsigned kBleu    (34);
const unsigned kMagenta (35);
const unsigned kCyan    (36);

// Symboles de la grille
const char kSymboleJoueur1 ('X');
const char kSymboleJoueur2 ('Y');
const char kSymboleArrivee ('O');
const char kEmpty          (' ');
const char kMur            ('#');
const char kGarde          ('M');
const char kCle            ('K');
const char kPorte          ('D');
const char kPiege          ('P');
const char kPiegeInactif   ('p');
const char kBrouillard     ('.');
const char kBordureH       ('-');
const char kBordureV       ('|');

// Touches
const char kToucheHautDefaut    ('z');
const char kToucheBasDefaut     ('s');
const char kToucheGaucheDefaut  ('a');
const char kToucheDroiteDefaut  ('e');
const char kToucheHautJoueur2   ('i');
const char kToucheBasJoueur2    ('k');
const char kToucheGaucheJoueur2 ('j');
const char kToucheDroiteJoueur2 ('l');
const string kSaisieAutorisee   ("azesjilk");

// Configuration par defaut (cles de config.yaml)
const string kCleToucheHaut    ("toucheHaut");
const string kCleToucheBas     ("toucheBas");
const string kCleToucheGauche  ("toucheGauche");
const string kCleToucheDroite  ("toucheDroite");
const string kCleSymboleJoueur ("symboleJoueur");
const string kCleSymboleDrapeau("symboleDrapeau");

const map<string, char> kConfigDefaut = {
    {kCleToucheHaut,     kToucheHautDefaut},
    {kCleToucheBas,      kToucheBasDefaut},
    {kCleToucheGauche,   kToucheGaucheDefaut},
    {kCleToucheDroite,   kToucheDroiteDefaut},
    {kCleSymboleJoueur,  kSymboleJoueur1},
    {kCleSymboleDrapeau, kSymboleArrivee}
};

// Regles du jeu
const unsigned kRayonJour         (3);
const unsigned kRayonNuit         (1);
const unsigned kPeriodeJourNuit   (10);
const unsigned kRayonGarde        (4);
const unsigned kPenalite          (5);
const unsigned kNbMeilleursScores (10);
const int      kAucunGagnant      (-1);
const unsigned kNbJoueursMax      (2);
const int      kNbDirections      (4);

// Labyrinthe
const unsigned kTailleMin (5);
const unsigned kTailleMax (100);

// Textes
const string kTexteJour       ("JOUR");
const string kTexteNuit       ("NUIT");
const string kNiveauAleatoire ("Aleatoire");
const string kNiveauCampagne  ("Campagne");

// Fichiers
#ifdef DATA_DIR
const string kDossierDonnees (DATA_DIR);   // defini dans le fichier .pro
#else
const string kDossierDonnees ("./");
#endif
const string kDossierNiveaux ("niveaux/");
const string kFichierRegles  ("regles.txt");
const string kFichierScores  ("scores.yaml");
const string kFichierConfig  ("config.yaml");
const unsigned kNbNiveaux    (5);
const string kFichiersNiveaux [kNbNiveaux] = {
    "niveau1.yaml", "niveau2.yaml", "niveau3.yaml", "niveau4.yaml", "niveau5.yaml"
};
const char     kSeparateur      (':');
const unsigned kIndentationYaml (2);
const unsigned kLigneMax        (1000);

// Mots du fichier scores.yaml
const string kCleScores  ("scores:");
const string kClePseudo  ("pseudo:");
const string kCleNbCoups ("nbCoups:");
const string kCleNiveau  ("niveau:");

// Menu
const char kChoixAleatoire ('1');
const char kChoixFichier   ('2');
const char kChoixCampagne  ('3');
const char kChoixTop10     ('4');
const char kChoixRegles    ('5');
const char kChoixQuitter   ('0');

#endif // CONSTANTES_H
