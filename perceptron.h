#ifndef PERCEPTRON_H
#define PERCEPTRON_H

/* Structure du réseau */
#define NB_neurones_C1 3
#define NB_neurones_C2 3	/* egal au nombre de sorties */
#define TAILLE_entree	4	/* 4 mesures par fleur */



/* Fonctions de calcul (écrites dans perceptron.c) */
double act_tanh(double x);
void softmax(const double in[], double out[], int nb);

void sortie_couche1(const double entree[TAILLE_entree], const double M1[TAILLE_entree+1][NB_neurones_C1], double sortie1[NB_neurones_C1]);
void sortie_couche2(const double entree[NB_neurones_C1], const double M2[NB_neurones_C1+1][NB_neurones_C2], double sortie2[NB_neurones_C2]);
int classe_predite(const double sortie[NB_neurones_C2]);
int test(const double sortie[NB_neurones_C2],int attendu);
#endif
