/* ipc.c : fonctions outils pour les semaphores et la memoire partagee (System V) */
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include "ipc.h"

/* Sous Linux, l'union semun n'est pas definie par <sys/sem.h> : on la declare nous-memes */
union semun {
    int              val;     /* SETVAL */
    struct semid_ds *buf;     /* IPC_STAT, IPC_SET */
    unsigned short  *array;   /* SETALL, GETALL */
};


/* ============================== CLE ============================== */

key_t Creer_cle(const char *nom_fichier)
{
    key_t cle = ftok(nom_fichier, '0');
    if (cle == -1) {
        perror("Creer_cle : ftok");
        exit(EXIT_FAILURE);
    }
    return cle;
}


/* ========================== SEMAPHORES ========================== */

SEMAPHORE Creer_sem(key_t key, int nb_sem, unsigned short val_init[])
{
    SEMAPHORE sem = semget(key, nb_sem, IPC_CREAT | IPC_EXCL | 0666);
    if (sem == -1) {
        perror("Creer_sem : semget");        /* "File exists" : un ancien ensemble -> ipcs / ipcrm */
        exit(EXIT_FAILURE);
    }

    union semun arg;
    arg.array = val_init;
    if (semctl(sem, 0, SETALL, arg) == -1) { /* toutes les valeurs initiales d'un coup */
        perror("Creer_sem : semctl SETALL");
        semctl(sem, 0, IPC_RMID);            /* ne pas laisser un ensemble a moitie cree */
        exit(EXIT_FAILURE);
    }
    return sem;
}

void Detruire_sem(SEMAPHORE sem)
{
    if (semctl(sem, 0, IPC_RMID) == -1) {
        perror("Detruire_sem : semctl IPC_RMID");
        exit(EXIT_FAILURE);
    }
}

void Changer_sem(SEMAPHORE sem, int no_sem, int val)
{
    struct sembuf op;
    op.sem_num = no_sem;      /* quel semaphore de l'ensemble */
    op.sem_op  = val;         /* < 0 : P, > 0 : V */
    op.sem_flg = 0;           /* bloquant */
    if (semop(sem, &op, 1) == -1) {
        perror("Changer_sem : semop");
        exit(EXIT_FAILURE);
    }
}

void P(SEMAPHORE sem, int no_sem) { Changer_sem(sem, no_sem, -1); }
void V(SEMAPHORE sem, int no_sem) { Changer_sem(sem, no_sem, +1); }

int Valeur_sem(SEMAPHORE sem, int no_sem)
{
    int v = semctl(sem, no_sem, GETVAL);
    if (v == -1) {
        perror("Valeur_sem : semctl GETVAL");
        exit(EXIT_FAILURE);
    }
    return v;
}


/* ======================== MEMOIRE PARTAGEE ======================== */

int Creer_shm(key_t key, size_t taille)
{
    int shmid = shmget(key, taille, IPC_CREAT | IPC_EXCL | 0666);
    if (shmid == -1) {
        perror("Creer_shm : shmget");
        exit(EXIT_FAILURE);
    }
    return shmid;
}

void *Attacher_shm(int shmid)
{
    void *adresse = shmat(shmid, NULL, 0);   /* NULL : le systeme choisit l'adresse */
    if (adresse == (void *) -1) {            /* attention : -1, pas NULL */
        perror("Attacher_shm : shmat");
        exit(EXIT_FAILURE);
    }
    return adresse;
}

void Detacher_shm(void *adresse)
{
    if (shmdt(adresse) == -1) {
        perror("Detacher_shm : shmdt");
        exit(EXIT_FAILURE);
    }
}

void Detruire_shm(int shmid)
{
    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("Detruire_shm : shmctl IPC_RMID");
        exit(EXIT_FAILURE);
    }
}
