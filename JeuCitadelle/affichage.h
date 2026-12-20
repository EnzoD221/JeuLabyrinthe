/**
 * @file affichage.h
 * @brief Affichage dans le terminal.
 */
#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <iostream>
#include <string>
#include <vector>
#include "type.h"

using namespace std;

/** @brief Efface l'ecran. */
void clearScreen ();

/**
 * @brief Change la couleur d'ecriture.
 * @param coul code couleur VT100
 */
void couleur (const unsigned & coul);

/**
 * @brief Affiche la grille (couleurs et brouillard de guerre).
 * @param jeu    l'etat de la partie
 * @param params symboles et couleurs
 */
void showmatrice2D (const etatJeu & jeu, const parametres & params);

/**
 * @brief Affiche le tour, jour ou nuit, les coups et les cles.
 * @param jeu l'etat de la partie
 */
void afficheHUD (const etatJeu & jeu);

/** @brief Affiche le menu principal. */
void afficheMenu ();

/**
 * @brief Affiche le fichier des regles.
 * @param nomFichier chemin du fichier
 */
void afficheRegles (const string & nomFichier);

/**
 * @brief Affiche l'ecran de fin de partie.
 * @param jeu       l'etat de la partie
 * @param vainqueur indice du gagnant
 */
void afficheFinDePartie (const etatJeu & jeu, int vainqueur);

/**
 * @brief Affiche les 10 meilleurs scores.
 * @param listeScores scores tries
 */
void afficherTop10 (const vector<score> & listeScores);

#endif // AFFICHAGE_H
