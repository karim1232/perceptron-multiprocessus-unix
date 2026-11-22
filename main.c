#include "processus.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
	char *fichier="data_Iris.csv";
	Pipes p;

	if (creer_pipes(&p)==-1){
		perror("pipe");
		exit(1);
	}
	preparer_signal();

	/* semaphore*/

	unsigned short init[1]={0};

	SEMAPHORE sem = Creer_sem(IPC_PRIVATE, 1, init);

	int shmid = Creer_shm(IPC_PRIVATE,sizeof(Memoire));
	Memoire *m = Attacher_shm(shmid);
	m->nb=0;
	m->fin=0;

	pid_t pid_lecteur=fork();
	if(pid_lecteur==-1){
		perror("fork");
		exit(1);
	}
	if(pid_lecteur==0){
		lecteur(fichier,&p);
		exit(0);
	}
	pid_t pid=fork();
	if(pid==-1){
		perror("fork");
		exit(1);
	}
	if(pid==0){
		couche1(&p,m,sem);
		Detacher_shm(m);
		exit(0);
	}

	pid=fork();
	if(pid==-1){
		perror("fork");
		exit(1);
	}
	if(pid==0){
		couche2(&p,m,sem);
		Detacher_shm(m);
		exit(0);
	}
	pid=fork();
	if(pid==-1){
		perror("fork");
		exit(1);
	}
	if(pid==0){
		analyseur(&p);
		exit(0);
	}
	moniteur(pid_lecteur,&p);
	while (wait(NULL)>0);

	Detacher_shm(m);
	Detruire_shm(shmid);
	Detruire_sem(sem);
	return 0;
}
