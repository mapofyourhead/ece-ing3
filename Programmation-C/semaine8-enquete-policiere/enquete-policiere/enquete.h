// Evite les declarations multiples si plusieurs fichiers incluent cet en-tete
#ifndef ENQUETE_H
#define ENQUETE_H

// Fournit time_t et clock_t pour les prototypes des mesures
#include <time.h>

// Nombre maximal d appels et taille du tableau d entiers experimental
#define CAPACITE_APPELS 1000
// Nombre de valeurs possibles pour les entiers, de zero a vingt-quatre
#define NB_VALEURS 25
// Taille du tampon de lecture pour accueillir une ligne complete
#define TAILLE_LIGNE 256
// Nom du fichier ouvert uniquement en lecture
#define FICHIER_RELEVE "TP Police scientifique - releve telephonique.txt"

// Les roles, parametres, retours et preconditions sont detailles au-dessus des definitions dans enquete.c
// Un char *tab[] est un tableau de pointeurs, chaque case pointe vers le texte complet d un appel
void libererAppels(char *tab[], int nbAppels);
int chargerAppels(char *tab[], int capacite);
void extraireChamps(const char ligne[], char numero[], char prenom[], char nom[], char sens[]);
void triBulle(char *tab[], int nbAppels);
int verifierTri(char *tab[], int nbAppels);
void afficherAppels(char *tab[], int nbAppels);
int calculerHistogramme(char *tab[], int nbAppels, int premiers[], int totaux[], int entrants[], int sortants[]);
int verifierHistogramme(const int totaux[], const int entrants[], const int sortants[], int nbCorrespondants, int nbAppels);
void afficherHistogramme(char *tab[], const int premiers[], const int totaux[], const int entrants[], const int sortants[], int nbCorrespondants);
void afficherPrincipal(char *tab[], const int premiers[], const int totaux[], const int entrants[], const int sortants[], int nbCorrespondants);
void afficherMesure(const char titre[], time_t debut, time_t fin, clock_t debutPrecis, clock_t finPrecis);
void trierEntiers(int valeurs[], int nombre);
void compterGroupes(const int valeurs[], int nombre, int compteurs[]);
void compterDirect(const int valeurs[], int nombre, int compteurs[]);
void lancerExperiences(char *tab[], int nbAppels);

#endif
