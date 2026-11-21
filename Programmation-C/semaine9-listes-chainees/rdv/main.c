/*
menu:
1. Ajouter un RDV (allouer, remplir, ajouter (tete ou queue)
2. Afficher le contenu de tous les RDV
3. Sauvegarder les RDV (dans un fichier)
4. Charger les RDV (apd d'un fichier)
5.???



*/


#include <stdio.h>
#include <stdlib.h>

//Definir la structure date
typedef struct
{
    char jour [20];
    int numJour;
    int mois;
    int annee;
} t_date;

//Definir la structure RDV
typedef struct rdv
{
    t_date date;
    char libelle[200];
    int HD,MD,HF,MF; //heure debut heure fin, minute debut, minute fin
    struct rdv* suiv;
} t_rdv;

int menu()
{
    int choix;

    printf("\nMenu:\n");
    printf("\n1. Ajouter un RDV\n");
    printf("2. Afficher les RDV\n");
    printf("3. Sauvegarder les RDV\n");
    printf("4. Charger les RDV\n");
    printf("5. ????\n");
    printf("6. Quitter\n")
    printf("Votre choix : ");

    if (scanf("%d", &choix) != 1)
        return 6;

    return choix;
}


//allouer

t_rdv *allouer(void)
{
    t_rdv *nouveau = malloc(sizeof(t_rdv)); //Donne le nombre d’octets nécessaires pour stocker un RDV entier
    //réserve ces octets et renvoie leur adresse. Si l’allocation échoue, il renvoie null
    if (nouveau == NULL)
        return NULL;

    nouveau->suiv = NULL;
    return nouveau;
}




t_rdv *remplir(t_rdv *nouveau)
{
    printf("Libelle du RDV ? ");
    scanf(" %199[^\n]", nouveau->libelle);

    printf("Date (ex. mercredi 18 11 2026) ? ");
        scanf("%19s %d %d %d",
      nouveau->date.jour, &nouveau->date.numJour,
      &nouveau->date.mois, &nouveau->date.annee);


    printf("Heure de debut (ex. 14 30) ? ");
    scanf("%d %d", &nouveau->HD, &nouveau->MD);

    printf("Heure de fin (ex. 15 45) ? ");
    scanf("%d %d", &nouveau->HF, &nouveau->MF);

    return nouveau;
}

//Ajouter un nouveau RDV a la fin de la liste
void ajouterQ(t_rdv **ancre, t_rdv *nouveau)
{
    nouveau->suiv = NULL;

    if (*ancre == NULL) {//si la liste est vide
        *ancre = nouveau;
        return;
    }

    t_rdv *tmp = *ancre;

    while (tmp->suiv != NULL)
        tmp = tmp->suiv;

    tmp->suiv = nouveau;
}

void sauvegarder(t_rdv *ancre, const char *nomFile)
{
    FILE *fp = fopen("agenda.txt", "w");

        //si pas ok
        if (fp == NULL) {
            printf("Impossible d'ouvrir le fichier.\n");
            return;
        }
        //si ok, on travaille dans le fichier
        t_rdv *tmp = ancre;

         while (tmp != NULL) {
        fprintf(fp, "%s\n", tmp->libelle);

        fprintf(fp, "%s %d %d\n",
                tmp->date.jour, tmp->date.mois, tmp->date.annee);

        fprintf(fp, "%d %d %d %d\n",
                tmp->HD, tmp->MD, tmp->HF, tmp->MF);

        tmp = tmp->suiv;
    }

}



int main(void)
{
    int choix;
    t_rdv ancre;

    do {
        choix = menu();
// charger automatiquement?
        switch (choix) {
            case 1:
                nouveau = allouer();
                remplir(nouveau);
                ancre = ajoutQ(**ancre,nouveau)
                break;

            case 2:
                // Afficher tous les RDV
                break;

            case 3:
                // Sauvegarder les RDV
                break;

            case 4:
                // Charger les RDV attention pas dupliquer, pas charger si ancre a null, prevenir utilisateur
                break;

            case 5:
                //??????
                break;

            case 6:
                printf("Au revoir !\n"); // verifier si sauvegarde
                break;


            default:
                printf("Choix invalide.\n");
                break;
        }
    } while (choix != 6);

    return 0;
}
