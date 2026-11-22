# Perceptron multi-processus en C (IPC Unix)

Mini-projet du cours Unix en IESE4 à Polytech Grenoble (2026), fait par Ameni Zeramdini et Karim Glelah.

Un perceptron multicouche reconnaît l'espèce de 150 fleurs d'Iris (Setosa, Versicolor, Virginica) à partir de 4 mesures : longueur et largeur du sépale et du pétale. Le réseau est volontairement découpé en plusieurs processus Unix qui communiquent par pipes, mémoire partagée, sémaphore et signal. Le but est de pratiquer la programmation système, pas d'aller plus vite : un seul processus suffirait pour ce calcul.

Résultat obtenu : **148 fleurs sur 150 bien classées (98,7 %)**.

## Le réseau

- 4 entrées, normalisées à partir de la moyenne et de l'écart type de chaque mesure
- couche 1 : 3 neurones, activation `tanh`
- couche 2 : 3 neurones, activation `softmax`, une sortie par espèce
- les coefficients (poids et biais) sont fournis par le sujet, il n'y a pas d'apprentissage

## Les 5 processus

```
Moniteur ──SIGUSR1──► Lecteur ──4 pipes (1 par entrée)──► Couche 1
   ▲                     │                                   │  mémoire partagée
   │                     │                                   │  + sémaphore
   │                     │                                   ▼
   │                     │                                Couche 2
   │                     │                                   │  3 pipes
   │                     │                                   ▼
   │                     └──── pipe (classe attendue) ──► Analyseur
   │                                                         │
   └─────────────── pipe (bonnes réponses / total) ──────────┘
```

| Processus | Rôle |
|---|---|
| Lecteur | attend `SIGUSR1`, lit `data_Iris.csv`, normalise les données et envoie chaque mesure dans son pipe |
| Couche 1 | calcule les 3 sorties `tanh`, les range dans la mémoire partagée et fait `V` sur le sémaphore |
| Couche 2 | fait `P` sur le sémaphore, lit la mémoire partagée, calcule le `softmax` et écrit les 3 sorties dans des pipes |
| Analyseur | compare l'espèce prédite à l'espèce attendue et compte les bonnes réponses |
| Moniteur (le père) | crée les IPC, lance les fils, envoie `SIGUSR1` au lecteur et affiche le score final |

Chaque processus ferme les extrémités de pipe qu'il n'utilise pas, ce qui permet aux lecteurs de détecter la fin des données. Le père supprime ensuite la mémoire partagée et le sémaphore.

## Fichiers

| Fichier | Contenu |
|---|---|
| `main.c` | création des pipes, du sémaphore et de la mémoire partagée, puis des 4 `fork` |
| `processus.c/h` | le code de chaque processus et le blocage de `SIGUSR1` (`sigprocmask` / `sigsuspend`) |
| `perceptron.c/h` | calcul des deux couches, `tanh`, `softmax`, classe prédite |
| `donnee.c/h` | lecture du CSV et normalisation |
| `ipc.c/h` | fonctions outils pour les sémaphores et la mémoire partagée System V |
| `data_Iris.csv` | les 150 fleurs : 4 mesures et l'espèce (0, 1 ou 2) |

## Compiler et lancer

Sous Linux (les IPC System V ne sont pas disponibles sous Windows, utiliser WSL si besoin) :

```bash
make
./perceptron
```

La dernière ligne affichée donne le score :

```
Moniteur : classification correcte 148/150 (98.7 %)
```

`make clean` supprime les fichiers compilés.
