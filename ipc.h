#ifndef IPC_H
#define IPC_H

/* Fonctions outils pour les IPC System V : semaphores (cours 3, TD3) et memoire partagee
 * (cours 4, TD4). En cas d'erreur, chaque fonction affiche le message (perror) et quitte. */

#include <sys/types.h>
#include <sys/ipc.h>

typedef int SEMAPHORE;   /* un semaphore = l'identifiant de son ensemble (semid) */


/* ============================== CLE ============================== */

/* Fabrique une cle a partir d'un fichier qui existe (ftok avec '0').
 * Utile seulement pour des programmes SANS lien de parente ;
 * entre un pere et ses fils, utiliser directement IPC_PRIVATE comme cle. */
key_t Creer_cle(const char *nom_fichier);


/* ========================== SEMAPHORES ==========================
 * On manipule un ENSEMBLE de nb_sem semaphores, numerotes de 0 a nb_sem - 1. */

/* Cree un ensemble NEUF de nb_sem semaphores (IPC_CREAT | IPC_EXCL | 0666)
 * et donne a chacun sa valeur initiale : val_init[0] pour le n°0, val_init[1] pour le n°1...
 * key : une cle (Creer_cle) ou IPC_PRIVATE. */
SEMAPHORE Creer_sem(key_t key, int nb_sem, unsigned short val_init[]);

/* Supprime tout l'ensemble (semctl IPC_RMID). A faire UNE fois, par le dernier utilisateur. */
void Detruire_sem(SEMAPHORE sem);

/* Ajoute val au semaphore no_sem (semop) : val < 0 -> P, val > 0 -> V. */
void Changer_sem(SEMAPHORE sem, int no_sem, int val);

/* P : prendre (bloque si la valeur est 0).  V : rendre (reveille un processus en attente). */
void P(SEMAPHORE sem, int no_sem);
void V(SEMAPHORE sem, int no_sem);

/* Valeur actuelle du semaphore no_sem (semctl GETVAL) : pratique pour deboguer. */
int Valeur_sem(SEMAPHORE sem, int no_sem);


/* ======================== MEMOIRE PARTAGEE ========================
 * Cycle : Creer_shm -> Attacher_shm -> utilisation via le pointeur
 *         -> Detacher_shm -> Detruire_shm (une seule fois, par le dernier) */

/* Cree un segment NEUF de taille octets (IPC_CREAT | IPC_EXCL | 0666), retourne son shmid.
 * key : une cle (Creer_cle) ou IPC_PRIVATE.  Exemple : Creer_shm(IPC_PRIVATE, sizeof(MaStruct)) */
int Creer_shm(key_t key, size_t taille);

/* Attache le segment a l'espace d'adressage du processus et retourne son adresse.
 * Exemple : MaStruct *m = Attacher_shm(shmid); */
void *Attacher_shm(int shmid);

/* Detache le segment : ce processus ne le voit plus (le segment n'est PAS detruit). */
void Detacher_shm(void *adresse);

/* Supprime le segment (shmctl IPC_RMID). */
void Detruire_shm(int shmid);

#endif
