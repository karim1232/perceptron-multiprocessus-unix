#include <stdio.h>
#include <math.h>
#include "donnee.h"

/*int main(){
	double donnees[nb_data][Taille_entree]; // 150 fleur(ligne) avec 4 entree (colonne)
	int espece[nb_data]; // 0 1 ou 2
	int nb=lire_csv("data_Iris.csv",donnees,espece,nb_data);
	if(nb<=0) {
		printf("erreur\n");
		 return 1;
	}
	printf("nombre de fleurs lues = %d\n",nb);
	printf("4 premières valeurs avant normalisation \n");
	for(int i=0; i<4;i++) printf("%.4f  %.4f  %.4f  %.4f %d\n",donnees[i][0],donnees[i][1],donnees[i][2],donnees[i][3],espece[i]); // affichage contenu du fichier

	normalisation(donnees,nb);
	printf("4 premières valeurs apres normalisation \n");
	for(int i=0; i<4;i++) printf("%.4f  %.4f  %.4f  %.4f %d\n",donnees[i][0],donnees[i][1],donnees[i][2],donnees[i][3],espece[i]);

	return 0;
}*/
int lire_csv( const char*nom_fichier, double donnees[][TAILLE_entree],int classes[],int nb_max){ //retourne le nombre de lignes cad nombre de fleurs lis à partir du fichier
	FILE *f;
	f=fopen(nom_fichier,"r");
	if(f==NULL) {
		perror(nom_fichier); 
		return -1;
	}
	int nb=0;
	while(nb<nb_max && fscanf(f," %lf;%lf;%lf;%lf;%d",&donnees[nb][0],&donnees[nb][1],&donnees[nb][2],&donnees[nb][3],&classes[nb])==5){  //fscanf retourne le nombre de parametres lus
		nb++;
	}
	fclose(f);
	return nb;
}
void normalisation(double donnees[][TAILLE_entree],int nb){
	for(int i=0;i<TAILLE_entree;i++){
		double somme1=0.0;
		for(int j=0;j<nb;j++){
			somme1+=donnees[j][i];
		}
		double moyenne=somme1/nb;
		double somme2=0.0;
		for(int j=0;j<nb;j++){
			somme2+=(donnees[j][i]-moyenne)*(donnees[j][i]-moyenne);
		}
		double ecart_type=sqrt(somme2/nb);
		for(int j=0;j<nb;j++){
			donnees[j][i]=(donnees[j][i]-moyenne)*ecart_type ;// equation donne dans les slides du projet "Application aux problèmes d’Iris"
		}
	}
}
