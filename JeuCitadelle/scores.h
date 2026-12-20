/**
 * @file scores.h
 * @brief Classement Top 10 au format YAML.
 */
#ifndef SCORES_H
#define SCORES_H

#include <string>
#include <vector>
#include "type.h"

using namespace std;

/**
 * @brief Lit les scores.
 * @param nomFichier chemin du fichier
 * @return les scores (vide si le fichier n'existe pas)
 */
vector<score> chargerScores (const string & nomFichier);

/**
 * @brief Trie les scores du plus petit au plus grand nombre de coups.
 * @param listeScores le classement
 */
void trierScores (vector<score> & listeScores);

/**
 * @brief Ajoute un score, trie et garde les 10 meilleurs.
 * @param listeScores  le classement
 * @param nouveauScore le score
 */
void ajouterScore (vector<score> & listeScores, const score & nouveauScore);

/**
 * @brief Ecrit les scores.
 * @param nomFichier  chemin du fichier
 * @param listeScores le classement
 * @return false si l'ecriture est impossible
 */
bool sauvegarderScores (const string & nomFichier, const vector<score> & listeScores);

#endif // SCORES_H
