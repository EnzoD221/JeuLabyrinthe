/**
 * @file jeu.h
 * @brief Regles du jeu et modes de jeu.
 */
#ifndef JEU_H
#define JEU_H

#include <map>
#include <string>
#include "type.h"

using namespace std;

/**
 * @brief Insere un couple si la cle n'existe pas.
 * @param maMap  la map
 * @param cle    la cle
 * @param valeur la valeur
 */
void insertIfNotExists (map<string, char> & maMap, const string & cle, char valeur);

/**
 * @brief Lit le fichier de configuration.
 * @param nomFichier   chemin du fichier
 * @param configDefaut valeurs par defaut
 * @return la configuration
 */
map<string, char> chargerConfigYAML (const string & nomFichier,
                                     const map<string, char> & configDefaut);

/**
 * @brief Remplit les parametres avec la configuration.
 * @param params           les parametres
 * @param nomFichierConfig chemin du fichier
 */
void initParams (parametres & params, const string & nomFichierConfig);

/**
 * @brief Lit une touche sans Entree.
 * @return la touche
 */
char getch ();

/** @brief Attend l'appui sur une touche. */
void attendTouche ();

/**
 * @brief Cree la grille d'une partie aleatoire.
 * @param mat        la grille
 * @param nbLignes   nombre de lignes
 * @param nbColonnes nombre de colonnes
 * @param posJoueur  position du joueur
 * @param posDrapeau position du drapeau
 */
void initMat (matrice2D & mat, unsigned nbLignes, unsigned nbColonnes,
              position & posJoueur, position & posDrapeau);

/**
 * @brief Indique si c'est la nuit.
 * @param tour numero du tour
 * @return true la nuit
 */
bool estNuit (unsigned tour);

/**
 * @brief Deplace un joueur.
 * @param mat         la grille
 * @param deplacement la touche
 * @param j           le joueur
 * @param params      les touches du joueur
 * @return true si le joueur a bouge
 */
bool moveToken (matrice2D & mat, char deplacement, joueur & j, const parametres & params);

/**
 * @brief Termine un tour : gardes et contacts.
 * @param jeu l'etat de la partie
 */
void finDeTour (etatJeu & jeu);

/**
 * @brief Cherche le joueur arrive au drapeau.
 * @param jeu l'etat de la partie
 * @return son indice, ou kAucunGagnant
 */
int gagnant (const etatJeu & jeu);

/**
 * @brief Partie sur un labyrinthe aleatoire.
 * @param params parametres
 */
void partieAleatoire (const parametres & params);

/**
 * @brief Partie sur un fichier de niveau.
 * @param params parametres
 */
void partieFichier (const parametres & params);

/**
 * @brief Enchaine les 5 niveaux.
 * @param params parametres
 */
void campagne (const parametres & params);

#endif // JEU_H
