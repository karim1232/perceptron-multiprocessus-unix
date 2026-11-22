#include <stdio.h>
#include <math.h>
#include "perceptron.h"



/*  nb est la taille des vecteurs d'entree et de sortie - in et out */
void softmax(const double in[], double out[], int nb) {
    /* Trouver la valeur max pour la stabilité numérique */
    double max_softmax = in[0];
    for (int l = 1; l < nb; l++) {
        if (in[l] > max_softmax)
				max_softmax = in[l];
    }

    /* Calculer exp(x - max) */
    double somme = 0.0;
    for (int l = 0; l < nb; l++) {
        out[l] = exp(in[l] - max_softmax);
        somme += out[l];
    }

    /* Normaliser */
    for (int l = 0; l < nb; l++) {
        out[l] /= somme;
    }
}


/* Fonction d'activation tanh */
double act_tanh(double x) {
    return tanh(x);
}
void sortie_couche1(const double entree[TAILLE_entree],const double M1[TAILLE_entree+1][NB_neurones_C1],double sortie1[NB_neurones_C1]){ //valeur sortie avant tan = entree*coefficient+biais ; cette coefficient traite chaque ligne donc fleur apart//
	for(int i=0;i<NB_neurones_C1;i++){
		double h=M1[TAILLE_entree][i] ; //c'est la dernière ligne de la matrice couche1 qui correspond au biais//
	    for(int j=0;j<TAILLE_entree;j++) h+=entree[j]*M1[j][i]; //M1[i][j] c'est le coefficient pour la j'éme entrée dans le neurone numero i//
		sortie1[i]=act_tanh(h); // c'est l'activation donné dans les diapos pour l'entree//
	}
}
// on va avoir des valeurs entre -1 et +1//

// sortie couche1 c'est l'entree couche 2 donc couche 2 prend 3 entrées//
void sortie_couche2(const double entree[NB_neurones_C1], const double M2[NB_neurones_C1+1][NB_neurones_C2], double sortie2[NB_neurones_C2]){
	double h[NB_neurones_C2];                   // un tableau de 3 cases pour garder les 3 scores
	for(int i=0;i<NB_neurones_C2;i++){          // i numéro du neurone (colonne)
		h[i]=M2[NB_neurones_C1][i];             // biais = ligne 3
	    for(int j=0;j<NB_neurones_C1;j++)       // j les 3 sorties de la couche 1
			h[i]+=entree[j]*M2[j][i];
	}
	softmax(h,sortie2,NB_neurones_C2);           // softmax sur les 3 scores, APRÈS la boucle
}


int classe_predite(const double sortie[NB_neurones_C2]){
	int max=0;
	for(int k=1;k<NB_neurones_C2;k++){
		if (sortie[k]>sortie[max]) {
			max=k;
		}
	}
	return max;
}
int test(const double sortie[NB_neurones_C2],int attendu){
	return classe_predite(sortie)==attendu;
}
