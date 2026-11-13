// Donne acces aux lectures et affichages avec printf, fgets et FILE
#include <stdio.h>
// Fournit rand, srand et la conversion de texte en entier avec strtol
#include <stdlib.h>
// Fournit les outils pour copier, comparer et examiner les chaines de caracteres
#include <string.h>
// Fournit les types et les fonctions des deux horloges time et clock
#include <time.h>
// Permet de detecter un nombre trop grand lors de la conversion avec strtol
#include <errno.h>
// Importe les constantes et les declarations des fonctions du projet
#include "enquete.h"

// Pilote le menu sans parametre et renvoie 0 ou 1 si le chargement echoue
int main(void)
{
    // DDV
    // Chaque case contient l adresse du texte complet d un appel charge
    char *tabOG[CAPACITE_APPELS];
    // Ce second tableau contient les memes adresses mais pourra etre trie
    char *tab[CAPACITE_APPELS];
    // premiers garde les indices des debuts de groupes et totaux leur nombre d appels
    int premiers[CAPACITE_APPELS], totaux[CAPACITE_APPELS];
    // Separe les appels recus par Lena des appels passes par Lena pour chaque correspondant
    int entrants[CAPACITE_APPELS], sortants[CAPACITE_APPELS];
    // Utilise i comme indice pour parcourir les cases du tableau
    int i;
    // Memorise les quantites et le choix du menu, avec quitter a zero pour continuer
    int nbAppels, nbCorrespondants, choix, quitter = 0;
    // Stocke la saisie complete et repere les caracteres restant apres le nombre
    char ligne[100], *finChoix;
    // Recoit la conversion avant de verifier que le nombre correspond a une option du menu
    long choixLu;
    // Stocke les deux instants calendaires mesures par time
    time_t debut, fin;
    // Stocke les deux valeurs de clock pour calculer aussi une duree en millisecondes
    clock_t debutPrecis, finPrecis;

    // Traitement
    // Initialise une seule fois le generateur aleatoire avec l heure du lancement
    srand((unsigned int)time(NULL));
    // Charge les textes des appels et conserve leurs adresses dans tabOG
    nbAppels = chargerAppels(tabOG, CAPACITE_APPELS);
    // Un resultat negatif du chargement signifie que le programme doit s arreter
    if (nbAppels < 0) {
        // Active le drapeau d arret pour ne plus entrer dans le menu
        quitter = 1;
    } else {
        // Visite chaque appel de l indice zero a l indice nbAppels moins un
        for (i = 0; i < nbAppels; i++) {
            // Copie seulement l adresse, le texte reste dans la meme zone memoire
            tab[i] = tabOG[i];
        }
        // Trie les pointeurs pour regrouper les appels sans deplacer leurs textes
        triBulle(tab, nbAppels);
        // Calcule une fois les bilans pour que les options deux et trois soient pretes des le debut
        nbCorrespondants = calculerHistogramme(tab, nbAppels, premiers, totaux, entrants, sortants);
        // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
        printf("%d appels charges, %d correspondants\n", nbAppels, nbCorrespondants);
        // Le signe ! inverse le resultat pour entrer ici si au moins un controle echoue
        if (!verifierTri(tab, nbAppels) ||
            // Controle aussi les sommes avant d autoriser l utilisation des resultats
            !verifierHistogramme(totaux, entrants, sortants, nbCorrespondants, nbAppels)) {
            // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
            printf("Erreur de coherence des donnees\n");
            // Libere les textes charges avant de signaler l echec
            libererAppels(tabOG, nbAppels);
            // Conserve un etat d echec qui sera renvoye au systeme a la fin
            nbAppels = -1;
            // Active le drapeau d arret pour ne plus entrer dans le menu
            quitter = 1;
        }
    }
    // Repete le menu tant que quitter vaut zero
    while (!quitter) {
        // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
        printf("\n1 - Appels tries et mesure du tri\n2 - Histogramme des correspondants\n"
               "3 - Correspondant principal\n4 - Experiences du chapitre 3\n0 - Quitter\nChoix : ");
        // Lit une ligne du clavier et quitte proprement si l entree est fermee
        if (fgets(ligne, sizeof ligne, stdin) == NULL) {
            // Active le drapeau d arret pour ne plus entrer dans le menu
            quitter = 1;
        // Detecte une saisie qui ne tient pas entierement dans le tableau ligne
        } else if (strchr(ligne, '\n') == NULL && !feof(stdin)) {
            // Vide toute la saisie trop longue avant de proposer le menu suivant
            // Jette les caracteres restants jusqu a la fin de ligne ou la fin de l entree
            while ((choix = getchar()) != '\n' && choix != EOF) {
            }
            // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
            printf("Saisie trop longue\n");
        } else {
            // Efface l ancienne erreur avant de convertir un nouveau nombre
            errno = 0;
            // Convertit la saisie en entier decimal et garde la position de la fin du nombre
            choixLu = strtol(ligne, &finChoix, 10);
            // Refuse un nombre trop grand ou une saisie qui ne commence par aucun nombre
            if (errno == ERANGE || finChoix == ligne ||
                // Refuse les lettres apres le nombre et les numeros en dehors des options 0 a 4
                strspn(finChoix, " \t\r\n") != strlen(finChoix) || choixLu < 0 || choixLu > 4) {
                // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
                printf("Choix incorrect\n");
                // Revient directement au debut de la boucle pour proposer une nouvelle saisie
                continue;
            }
            // Convertit vers int seulement apres avoir verifie la plage 0 a 4
            choix = (int)choixLu;
            // Choisit le traitement associe au numero saisi
            switch (choix) {
                // L option zero demande la sortie et break termine le choix courant
                case 0: quitter = 1; break;
                // L option un refait le tri depuis l ordre du fichier et affiche les appels
                case 1:
                    // Chaque mesure repart de l'ordre original du fichier
                    // Visite chaque appel de l indice zero a l indice nbAppels moins un
                    for (i = 0; i < nbAppels; i++) {
                        // Copie seulement l adresse, le texte reste dans la meme zone memoire
                        tab[i] = tabOG[i];
                    }
                    // Releve clock avant le traitement, sans inclure les affichages
                    debutPrecis = clock();
                    // Releve l instant time juste avant le calcul demande
                    debut = time(NULL);
                    // Trie les pointeurs pour regrouper les appels sans deplacer leurs textes
                    triBulle(tab, nbAppels);
                    // Releve l instant time immediatement apres le calcul
                    fin = time(NULL);
                    // Termine la mesure clock avant toute verification ou tout affichage
                    finPrecis = clock();
                    // Affiche les resultats seulement une fois les deux chronometrages termines
                    afficherMesure("Tri a bulles des appels", debut, fin, debutPrecis, finPrecis);
                    // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
                    printf("Verification des voisins : %s\n", verifierTri(tab, nbAppels) ? "OK" : "ECHEC");
                    // Affiche ensuite le tableau trie en dehors de la mesure du tri
                    afficherAppels(tab, nbAppels);
                    // Termine cette option sans executer les options suivantes
                    break;
                // L option deux affiche les bilans deja calcules sans refaire le comptage
                case 2: afficherHistogramme(tab, premiers, totaux, entrants, sortants, nbCorrespondants); break;
                // L option trois recherche le maximum du total et affiche aussi les egalites
                case 3: afficherPrincipal(tab, premiers, totaux, entrants, sortants, nbCorrespondants); break;
                // L option quatre compare les methodes avec les memes entiers aleatoires
                case 4: lancerExperiences(tab, nbAppels); break;
                // Prevoit un message de secours si aucun des numeros attendus ne correspond
                default: printf("Choix incorrect\n"); break;
            }
        }
    }
    // Le chargement libere lui meme la memoire si une erreur se produit
    // Sinon tabOG reste le proprietaire des textes et permet de les liberer une seule fois
    if (nbAppels >= 0) {
        libererAppels(tabOG, nbAppels);
    }
    // Retour
    // Renvoie 1 au systeme en cas d echec et 0 lorsque le programme se termine normalement
    return nbAppels < 0 ? 1 : 0;
}


