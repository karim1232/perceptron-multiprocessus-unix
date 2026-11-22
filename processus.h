#ifndef PROCESSUS_H
#define PROCESSUS_H


#define _POSIX_C_SOURCE 200809L
#include <sys/types.h>
#include "perceptron.h"
#include "ipc.h"
#include "donnee.h"


typedef struct {

	int entree[TAILLE_entree][2];
	int sortie[NB_neurones_C2][2];
	int attendu[2];
	int resultat[2];
} Pipes;

typedef struct {

	double c1[NB_MAX_FLEURS][NB_neurones_C1];
	int nb;
	int fin;
}Memoire;



int creer_pipes(Pipes *p);

void preparer_signal(void);

void lecteur(char *fichier_csv, Pipes *p);

void couche1(Pipes *p, Memoire *m, SEMAPHORE sem);

void couche2(Pipes *p, Memoire *m, SEMAPHORE sem);

void analyseur(Pipes *p);

void moniteur(pid_t pid_lecteur, Pipes *p);

#endif
