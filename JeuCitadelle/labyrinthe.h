/**
 * @file labyrinthe.h
 * @brief Generation du labyrinthe et chargement d'un niveau.
 */
#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include <string>
#include "type.h"

using namespace std;

/**
 * @brief Ecart entre deux nombres positifs.
 * @param a premier nombre
 * @param b second nombre
 * @return la difference, toujours positive
 */
unsigned ecart (unsigned a, unsigned b);

/**
 * @brief Indique si deux positions sont la meme case.
 * @param a premiere position
 * @param b seconde position
 * @return true si c'est la meme case
 */
bool memePosition (const position & a, const position & b);

/**
 * @brief Distance (en nombre de cases) entre deux positions.
 * @param a premiere position
 * @param b seconde position
 * @return la distance
 */
unsigned distanceCases (const position & a, const position & b);

/**
 * @brief Indique si on peut aller sur une case.
 * @param mat la grille
 * @param pos la case
 * @return false si la case est hors grille, un mur ou une porte
 */
bool estValide (const matrice2D & mat, const position & pos);

/**
 * @brief Genere un labyrinthe parfait (dimensions impaires, 5 x 5 minimum).
 * @param mat        la grille
 * @param nbLignes   nombre de lignes voulu
 * @param nbColonnes nombre de colonnes voulu
 * @param posJoueur  position du joueur
 * @param posDrapeau position du drapeau
 */
void genererLabyrinthe (matrice2D & mat, unsigned nbLignes, unsigned nbColonnes,
                        position & posJoueur, position & posDrapeau);

/**
 * @brief Charge et verifie un niveau YAML.
 * @param nomFichier chemin du fichier
 * @param mat        la grille
 * @param posJoueur  position du joueur
 * @param posDrapeau position du drapeau
 * @param params     parametres du jeu
 * @return false si le fichier est absent ou mal forme
 */
bool initJeuFichier (const string & nomFichier, matrice2D & mat,
                     position & posJoueur, position & posDrapeau,
                     const parametres & params);

#endif // LABYRINTHE_H
