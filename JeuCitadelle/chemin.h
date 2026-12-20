/**
 * @file chemin.h
 * @brief Deplacement des gardes.
 */
#ifndef CHEMIN_H
#define CHEMIN_H

#include "type.h"

using namespace std;

/**
 * @brief Avance d'une case vers une cible.
 * @param depart case de depart
 * @param cible  case visee
 * @return la case suivante
 */
position pasVers (position depart, const position & cible);

/**
 * @brief Indique si un garde voit un joueur.
 * @param mat    la grille
 * @param garde  position du garde
 * @param cible  position du joueur
 * @return true si meme ligne ou colonne, a 4 cases maximum, sans mur entre eux
 */
bool voitJoueur (const matrice2D & mat, position garde, const position & cible);

/**
 * @brief Deplace chaque garde d'une case : poursuite ou hasard.
 * @param jeu l'etat de la partie
 */
void deplaceGardes (etatJeu & jeu);

#endif // CHEMIN_H
