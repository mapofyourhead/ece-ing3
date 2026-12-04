#include<stdio.h>
#include<string.h>

int main (){

    char prenom[20] = "Prenom";
    char nom[20] = "Nom";
    char identite[50];


    printf("Prenom: %s\n", prenom);
    printf("Nom: %s\n", nom);

    strcpy(identite, prenom);
    strcat(identite, " "); // ajoute espace
    strcat(identite, nom);
    printf("Identite: %s\n",identite);

    for(int i = 0; prenom[i] !='\0'; i++){
        printf("%c\n",prenom[i]);
    }
}

