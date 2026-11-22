#include "processus.h"
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include "donnee.h"


static const double coef_MAT1[TAILLE_entree + 1][NB_neurones_C1] = {
    {+1.703661357392334,   +2.763631108685933, -2.17236310620485},
    {+1.560385693578073,   +3.973334575425574, -5.687438139503607},
    {-2.681166224391079,   -3.131516653284507, +3.143949358790173},
    {-0.02639163020174042, -6.500059250638189, +7.00651555282157},
    {-4.077513418151064,   +7.565128560821631, -8.505618677932459}};

static const double coef_MAT2[NB_neurones_C1 + 1][NB_neurones_C2] = {
    {+9.001713871164204, -10.52803062971971, -1.602240268200863},
    {-1.12770505333443,   +4.930756962081604, -6.057546672046951},
    {-3.42697126393812,   -5.601264307780169, +5.878238858982915},
    {-3.31644629415654,   +1.215105079193245, -1.007589578200665}};




int creer_pipes(Pipes *p){

	for (int i=0; i < TAILLE_entree; i++){
		if (pipe(p->entree[i])==-1){
			return -1;
		}
	}
	for (int i=0; i < NB_neurones_C2; i++){
		if (pipe(p->sortie[i])==-1){
			return -1;
		}
	}
	if (pipe(p->attendu) == -1){

		return -1;
	}
	if (pipe(p->resultat) == -1){

		return -1;
	}
	return 0;

}



static void handler_sigusr1(int sig){

	(void)sig;
}



void preparer_signal(void){ // norme Poisx on a utilise laide de linternet pour comprendre comment bloque un signal

	struct sigaction action;
	action.sa_handler = handler_sigusr1;
	sigemptyset(&action.sa_mask);
	action.sa_flags = 0;
	sigaction(SIGUSR1, &action, NULL);

	sigset_t masque;
	sigemptyset(&masque);
	sigaddset(&masque, SIGUSR1);
	sigprocmask(SIG_BLOCK, &masque, NULL);
}


void lecteur(char *fichier_csv,Pipes *p){

	for (int i =0; i < TAILLE_entree; i++){

		close(p->entree[i][0]);
	}
	for (int i =0; i < NB_neurones_C2; i++){

		close(p->sortie[i][0]);
		close(p->sortie[i][1]);
	}

	close(p->attendu[0]);
	close(p->resultat[0]);
	close(p->resultat[1]);

	sigset_t attente;
	sigprocmask(SIG_BLOCK, NULL, &attente);
	sigdelset(&attente,SIGUSR1);
	sigsuspend(&attente);
	printf("SIGUSR1 RECU, Debut de Lecteur\n");

	double entrees[NB_MAX_FLEURS][TAILLE_entree];
	int classes[NB_MAX_FLEURS];
	int nb = lire_csv(fichier_csv, entrees, classes, NB_MAX_FLEURS);

	if (nb <= 0){
		printf("aucune donnee lue dans %s\n", fichier_csv);
	}else{

		normalisation(entrees, nb);
	}


	for (int j=0; j<nb;j++){

		for (int i = 0; i< TAILLE_entree;i++){

			write(p->entree[i][1],&entrees[j][i],sizeof(double));
		}
		write(p->attendu[1],&classes[j],sizeof(int));

	}

	for (int i =0; i < TAILLE_entree; i++){

		close(p->entree[i][1]);
	}
	close(p->attendu[1]);


}


void couche1(Pipes *p, Memoire *m, SEMAPHORE sem){


	for (int i =0; i < TAILLE_entree; i++){

		close(p->entree[i][1]);
	}
	for (int i =0; i < NB_neurones_C2; i++){

		close(p->sortie[i][0]);
		close(p->sortie[i][1]);
	}

	close(p->attendu[0]);
	close(p->attendu[1]);
	close(p->resultat[0]);
	close(p->resultat[1]);

	double entree[TAILLE_entree];
	int fin = 0;
	int f=0;

	while (!fin){

		for(int i = 0; i<TAILLE_entree && !fin; i++){
			if (read(p->entree[i][0],&entree[i],sizeof(double)) !=sizeof(double)){
				fin =1;
			}
		}
		if (fin){
			break;
		}
		sortie_couche1(entree,coef_MAT1,m->c1[f%NB_MAX_FLEURS]);
		f++;
		m->nb=f;

		V(sem,0);
	}
	m->fin =1;
	V(sem,0);

	for (int i = 0;i<TAILLE_entree; i++){
		close(p->entree[i][0]);
	}
}


void couche2(Pipes *p, Memoire *m, SEMAPHORE sem){


	for (int i =0; i < TAILLE_entree; i++){

		close(p->entree[i][0]);
		close(p->entree[i][1]);
	}
	for (int i =0; i < NB_neurones_C2; i++){

		close(p->sortie[i][0]);
	}

	close(p->attendu[0]);
	close(p->attendu[1]);
	close(p->resultat[0]);
	close(p->resultat[1]);

	double sortie[NB_neurones_C2];
	int f =0;
	while (1){

		P(sem,0);
		if (m->fin && f == m->nb){
			break;
		}
		sortie_couche2(m->c1[f%NB_MAX_FLEURS],coef_MAT2,sortie);
		f++;
		for (int k = 0; k < NB_neurones_C2; k++){
			write(p->sortie[k][1], &sortie[k], sizeof(double));
		}

	}
		for (int i = 0;i<NB_neurones_C2; i++){
			close(p->sortie[i][1]);
	}

}
void analyseur(Pipes *p){
	for(int i=0; i<TAILLE_entree;i++) {
		close(p->entree[i][0]) ;
		close(p->entree[i][1]);
	}
	for(int k=0; k<NB_neurones_C2;k++) {
		close(p->sortie[k][1]) ;
	}
	close(p->attendu[1]);
	close(p->resultat[0]);
	int bonus=0 , total=0,attendu;
	while(read(p->attendu[0],&attendu,sizeof(int))==sizeof(int)){
		double sortie[NB_neurones_C2];
		for(int k=0; k<NB_neurones_C2;k++){
			read(p->sortie[k][0],&sortie[k],sizeof(double));
		}
		bonus+=test(sortie,attendu);
		total++;
	}
	write(p->resultat[1],&bonus,sizeof(int));
	write(p->resultat[1],&total,sizeof(int));
	for(int k=0; k<NB_neurones_C2;k++){
		close(p->sortie[k][0]);
	}
	close(p->attendu[0]);
	close(p->resultat[1]);
}








void moniteur(pid_t pid_lecteur, Pipes *p){

	for (int i = 0; i < TAILLE_entree; i++)  {
		close(p->entree[i][0]); close(p->entree[i][1]);

	}
	for (int k = 0; k < NB_neurones_C2; k++) {
		close(p->sortie[k][0]); close(p->sortie[k][1]);
	}
    	close(p->attendu[0]);
	close(p->attendu[1]);
    	close(p->resultat[1]);

	printf("Envoi de SIGUSR1 au Lecteur (pid %d) de Moniteur\n", (int) pid_lecteur);
    	kill(pid_lecteur, SIGUSR1);

	int bons = 0, total = 0;
	read(p->resultat[0], &bons, sizeof(int));
	read(p->resultat[0], &total, sizeof(int));
	close(p->resultat[0]);

	if (total > 0){
		printf("Moniteur : classification correcte %d/%d (%.1f %%)\n",
       	        bons, total, 100.0 * bons / total);
	}else{
        	printf("Moniteur : aucune fleur classee\n");
	}
}
