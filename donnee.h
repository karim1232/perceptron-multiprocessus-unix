#ifndef DONNEE_H
#define DONNEE_H

#include "perceptron.h"

#define NB_MAX_FLEURS 150

int lire_csv( const char*nom_fichier, double donnees[][TAILLE_entree],int classes[],int nb_max);
void normalisation(double donnees[][TAILLE_entree],int nb);

#endif

