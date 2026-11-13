// Donne acces aux lectures et affichages avec printf, fgets et FILE
#include <stdio.h>
// Fournit rand, srand et la conversion de texte en entier avec strtol
#include <stdlib.h>
// Fournit les outils pour copier, comparer et examiner les chaines de caracteres
#include <string.h>
// Fournit INT_MAX, la plus grande valeur representable par un int
#include <limits.h>
// Permet de detecter un nombre trop grand lors de la conversion avec strtol
#include <errno.h>
// Importe les constantes et les declarations des fonctions du projet
#include "enquete.h"

// Libere les nbAppels textes alloues dans tab sans liberer le tableau de pointeurs lui meme
// Chaque adresse doit provenir de malloc et ne doit etre liberee qu une fois
void libererAppels(char *tab[], int nbAppels)
{
    // DDV
    // i parcourt uniquement les cases effectivement chargees
    int i;
    // Traitement
    for (i = 0; i < nbAppels; i++) {
        // Rend au systeme la zone de caracteres pointee par cette case
        free(tab[i]);
        // Evite de conserver une adresse vers une zone qui n existe plus
        tab[i] = NULL;
    }
    // Retour
    return;
}

// Charge au plus capacite appels et renvoie leur nombre ou -1 en cas d erreur
// tab doit contenir capacite cases de type char * et le fichier reste en lecture seule
// Chaque appel accepte recoit sa propre zone memoire qui devra ensuite etre liberee
int chargerAppels(char *tab[], int capacite)
{
    // DDV
    // fichier permet de lire le releve sans le modifier
    FILE *fichier;
    // Le tampon est reutilise a chaque lecture et doit contenir une ligne complete
    char tampon[TAILLE_LIGNE], surplus, *finNombre;
    // Ces petits tableaux servent seulement a verifier les quatre champs de la ligne
    char numero[13], prenom[50], nom[50], sens[8];
    // nombre compte les appels conserves et numeroLigne localise les erreurs dans le fichier
    int nombre = 0, numeroLigne = 0, erreur = 0, annonce = -1;
    // strtol produit un long avant la verification de la plage des int
    long comptage;
    // size_t est le type utilise par strlen et malloc pour les tailles de zones memoire
    size_t taille;

    // Traitement
    // Le mode r interdit toute ecriture dans le releve
    fichier = fopen(FICHIER_RELEVE, "r");
    if (fichier == NULL) {
        // Un fichier absent ou inaccessible empeche le chargement
        printf("Impossible d'ouvrir le releve telephonique : %s\n", FICHIER_RELEVE);
        erreur = 1;
    } else {
        // fgets remplit le tampon sans depasser sa taille et ajoute le caractere nul final
        while (!erreur && fgets(tampon, sizeof tampon, fichier) != NULL) {
            // Compte toutes les lignes, y compris le comptage initial eventuel
            numeroLigne++;
            // Une ligne incomplete ne doit pas etre interpretee comme un appel entier
            if (strchr(tampon, '\n') == NULL && !feof(fichier)) {
                printf("Ligne %d trop longue\n", numeroLigne);
                erreur = 1;
            } else {
                // Reinitialise l indicateur de debordement avant la conversion
                errno = 0;
                // finNombre designe le premier caractere non consomme par la conversion
                comptage = strtol(tampon, &finNombre, 10);
                // Un entier seul sur la premiere ligne annonce le nombre d appels attendu
                if (numeroLigne == 1 && finNombre != tampon &&
                    strspn(finNombre, " \t\r\n") == strlen(finNombre)) {
                    // Refuse un nombre negatif ou trop grand pour un int
                    if (errno == ERANGE || comptage < 0 || comptage > INT_MAX) {
                        printf("Comptage initial invalide\n");
                        erreur = 1;
                    } else {
                        // La conversion vers int est maintenant sure
                        annonce = (int)comptage;
                    }
                // Les limites des %s protegent les petits tableaux et %c detecte un champ en trop
                } else if (sscanf(tampon, "%12s %49s %49s %7s %c",
                                  numero, prenom, nom, sens, &surplus) != 4 ||
                           // Le numero du releve doit comporter + suivi de onze chiffres
                           numero[0] != '+' || strlen(numero) != 12 ||
                           strspn(numero + 1, "0123456789") != 11 ||
                           // Le sens doit correspondre a un des deux mots autorises
                           (strcmp(sens, "Entrant") != 0 && strcmp(sens, "Sortant") != 0)) {
                    printf("Format incorrect a la ligne %d\n", numeroLigne);
                    erreur = 1;
                } else if (nombre >= capacite) {
                    // Ne jamais ecrire apres la derniere case du tableau de pointeurs
                    printf("Capacite depassee : maximum %d appels\n", capacite);
                    erreur = 1;
                } else {
                    // Reserve les quatre mots, trois espaces et un caractere nul final
                    taille = strlen(numero) + strlen(prenom) + strlen(nom) + strlen(sens) + 4;
                    // malloc cree un tableau de caracteres distinct pour cet appel
                    tab[nombre] = malloc(taille);
                    // NULL signifie qu aucune zone memoire n a pu etre reservee
                    if (tab[nombre] == NULL) {
                        printf("Memoire insuffisante a la ligne %d\n", numeroLigne);
                        erreur = 1;
                    } else {
                        // Conserve les quatre champs dans le meme texte avec un espace entre les mots
                        // Le numero commence ainsi toujours a la premiere position du texte
                        snprintf(tab[nombre], taille, "%s %s %s %s", numero, prenom, nom, sens);
                        // Cette case pointe maintenant vers un appel complet et independant du tampon
                        nombre++;
                    }
                }
            }
        }
        // Une fin normale du fichier n est pas une erreur de lecture
        if (ferror(fichier)) {
            printf("Erreur pendant la lecture du releve\n");
            erreur = 1;
        }
        // Ferme le fichier meme si une erreur de format a interrompu la lecture
        if (fclose(fichier) != 0) {
            printf("Erreur de fermeture du releve\n");
            erreur = 1;
        }
        // Si le fichier annoncait un nombre, il doit correspondre au nombre reel
        if (annonce >= 0 && annonce != nombre) {
            printf("Nombre annonce : %d, nombre lu : %d\n", annonce, nombre);
            erreur = 1;
        }
        // Le menu ne doit pas travailler sur un releve vide
        if (nombre == 0) {
            printf("Le releve ne contient aucun appel\n");
            erreur = 1;
        }
    }
    if (erreur) {
        // Ne perd pas les zones deja allouees si une ligne suivante est incorrecte
        libererAppels(tab, nombre);
    }
    // Retour
    // -1 signale un echec et un nombre positif indique combien de pointeurs sont valides
    return erreur ? -1 : nombre;
}

// Extrait les quatre champs d une ligne valide sans modifier son texte et sans valeur de retour
// numero, prenom, nom et sens doivent disposer respectivement de 13, 50, 50 et 8 cases
void extraireChamps(const char ligne[], char numero[], char prenom[], char nom[], char sens[])
{
    // DDV
    // Aucune variable locale n est necessaire car les resultats vont dans les parametres
    // Traitement
    // La ligne a deja ete validee pendant le chargement et les lectures restent bornees
    sscanf(ligne, "%12s %49s %49s %7s", numero, prenom, nom, sens);
    // Retour
    return;
}

// Trie nbAppels pointeurs de tab selon le numero place au debut de chaque texte valide
// Les textes normalises par chargerAppels ne sont pas modifies et la fonction ne renvoie rien
void triBulle(char *tab[], int nbAppels)
{
    // DDV
    // i designe le voisin gauche et echange indique si un nouveau passage est necessaire
    int i, echange;
    // Ce tampon sauvegarde une adresse, pas les caracteres de la ligne
    char *temporaire;
    // Traitement
    do {
        // Suppose qu aucun voisin ne devra changer de place pendant ce passage
        echange = 0;
        // i + 1 doit toujours rester un indice valide
        for (i = 0; i < nbAppels - 1; i++) {
            // Les douze premiers caracteres sont le numero, les identites ne participent pas au tri
            if (strncmp(tab[i], tab[i + 1], 12) > 0) {
                // Sauvegarde l adresse du texte de gauche
                temporaire = tab[i];
                // Place l adresse du texte de droite dans la case de gauche
                tab[i] = tab[i + 1];
                // Replace a droite l adresse sauvegardee, les quatre champs restent ensemble
                tab[i + 1] = temporaire;
                // Demande un autre passage pour verifier que tout le tableau est ordonne
                echange = 1;
            }
        }
    } while (echange);
    // Retour
    return;
}

// Controle les numeros des nbAppels textes valides de tab et renvoie 1 si leur ordre est croissant
int verifierTri(char *tab[], int nbAppels)
{
    // DDV
    // correct reste a un si aucun voisin n est dans le mauvais ordre
    int i, correct = 1;
    // Traitement
    for (i = 0; i < nbAppels - 1; i++) {
        // Compare uniquement les douze caracteres du numero normalise
        if (strncmp(tab[i], tab[i + 1], 12) > 0) correct = 0;
    }
    // Retour
    return correct;
}

// Affiche les nbAppels lignes pointees par tab sans les modifier et sans valeur de retour
void afficherAppels(char *tab[], int nbAppels)
{
    // DDV
    int i;
    // Traitement
    // Chaque pointeur donne acces au texte complet de son appel
    for (i = 0; i < nbAppels; i++) {
        printf("%s\n", tab[i]);
    }
    // Retour
    return;
}

// Compte les groupes de tab deja trie et renvoie le nombre de correspondants distincts
// premiers, totaux, entrants et sortants doivent disposer de nbAppels cases
int calculerHistogramme(char *tab[], int nbAppels, int premiers[], int totaux[], int entrants[], int sortants[])
{
    // DDV
    // i parcourt les appels et nombre designe le bilan du groupe courant
    int i = 0, nombre = 0;
    // Ce pointeur permet de retrouver le sens a la fin du texte de l appel
    char *sens;
    // Traitement
    while (i < nbAppels) {
        // Memorise le premier appel du groupe pour retrouver son numero et son identite
        premiers[nombre] = i;
        // Initialise les trois compteurs du nouveau correspondant
        totaux[nombre] = 0;
        entrants[nombre] = 0;
        sortants[nombre] = 0;
        // Le tri a reuni tous les appels d un meme numero dans des cases voisines
        while (i < nbAppels && strncmp(tab[i], tab[premiers[nombre]], 12) == 0) {
            // Compte l appel courant dans le total
            totaux[nombre]++;
            // Le dernier espace precede le sens puisque chaque champ est un mot valide
            sens = strrchr(tab[i], ' ') + 1;
            // Le +1 saute l espace et pointe sur le premier caractere de Entrant ou Sortant
            if (strcmp(sens, "Entrant") == 0) entrants[nombre]++;
            // Le chargement garantit que l autre sens possible est Sortant
            else sortants[nombre]++;
            // Avance pour ne pas compter deux fois le meme appel
            i++;
        }
        // Passe au correspondant suivant une fois le groupe entierement compte
        nombre++;
    }
    // Retour
    return nombre;
}

// Controle les nbCorrespondants bilans et leur somme face a nbAppels et renvoie 1 si tout concorde
// Les tableaux totaux, entrants et sortants contiennent nbCorrespondants effectifs a controler
// nbAppels est le nombre attendu pour la somme generale
int verifierHistogramme(const int totaux[], const int entrants[], const int sortants[], int nbCorrespondants, int nbAppels)
{
    // DDV
    // Prepare la somme de tous les appels et suppose les bilans corrects au depart
    int i, somme = 0, correct = 1;
    // Traitement
    // Parcourt les correspondants et non les appels individuels
    for (i = 0; i < nbCorrespondants; i++) {
        // Chaque appel doit figurer exactement dans une des deux categories de sens
        if (totaux[i] != entrants[i] + sortants[i]) correct = 0;
        // Ajoute le total du correspondant a la somme generale
        somme += totaux[i];
    }
    // La somme doit retrouver tous les appels charges sans perte ni double comptage
    if (somme != nbAppels) correct = 0;
    // Retour
    // Renvoie 1 si toutes les verifications ont reussi et 0 sinon
    return correct;
}

// Affiche les nbCorrespondants bilans avec une echelle commune et les nombres exacts
// Les indices de premiers doivent designer des lignes valides de tab
// Les tableaux de bilans contiennent nbCorrespondants cases et restent inchanges
// La fonction affiche les resultats et ne renvoie aucune valeur
void afficherHistogramme(char *tab[], const int premiers[], const int totaux[], const int entrants[], const int sortants[], int nbCorrespondants)
{
    // DDV
    // Ces petits tableaux recoivent les champs du premier appel du correspondant
    char numero[13], prenom[50], nom[50], sens[8];
    // i parcourt les correspondants, j dessine la barre et echelle vaut au depart cinq appels par #
    int i, j, maximum = 0, echelle = 5, longueur;
    // Traitement
    // Parcourt les correspondants et non les appels individuels
    for (i = 0; i < nbCorrespondants; i++) {
        // Retient le plus grand total rencontre pendant le parcours
        if (totaux[i] > maximum) maximum = totaux[i];
    }
    // Au dela de 250 appels, augmente le nombre d appels par # pour limiter la barre a 50 signes
    if (maximum > 250) echelle = (maximum + 49) / 50;
    // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
    printf("Histogramme : un # pour %d appels, arrondi superieur\n", echelle);
    // Parcourt les correspondants et non les appels individuels
    for (i = 0; i < nbCorrespondants; i++) {
        // Lit l identite dans le texte du premier appel de ce groupe
        extraireChamps(tab[premiers[i]], numero, prenom, nom, sens);
        // Affiche le total exact et les deux sens a cote de la barre
        printf("%s %s %s : %d appels (%d entrants, %d sortants) ",
               // Utilise le debut du groupe pour retrouver l identite dans les tableaux des appels
               numero, prenom, nom,
               totaux[i], entrants[i], sortants[i]);
        // Realise une division entiere avec arrondi superieur pour representer aussi un reste non nul
        longueur = (totaux[i] + echelle - 1) / echelle;
        // Dessine exactement autant de # que la longueur calculee
        for (j = 0; j < longueur; j++) putchar('#');
        // Termine la ligne pour que la prochaine barre commence en dessous
        putchar('\n');
    }
    // Retour
    // Termine la fonction void et revient dans la fonction qui l a appelee
    return;
}

// Affiche tous les maxima du total parmi les nbCorrespondants bilans et interprete les sens
// Les tableaux de bilans contiennent nbCorrespondants cases et premiers retrouve les identites
// La fonction ne modifie aucun tableau et ne renvoie aucune valeur
void afficherPrincipal(char *tab[], const int premiers[], const int totaux[], const int entrants[], const int sortants[], int nbCorrespondants)
{
    // DDV
    // Ces petits tableaux recoivent les champs du premier appel du correspondant
    char numero[13], prenom[50], nom[50], sens[8];
    // Prepare un premier parcours pour rechercher le total maximal
    int i, maximum = 0;
    // Traitement
    // Parcourt les correspondants et non les appels individuels
    for (i = 0; i < nbCorrespondants; i++) {
        // Retient le plus grand total rencontre pendant le parcours
        if (totaux[i] > maximum) maximum = totaux[i];
    }
    // Rappelle que les deux sens sont definis du point de vue de Lena
    printf("Entrant : Lena recoit l'appel ; Sortant : Lena appelle le correspondant\n");
    // Parcourt les correspondants et non les appels individuels
    for (i = 0; i < nbCorrespondants; i++) {
        // Affiche chaque correspondant atteignant le maximum pour conserver tous les ex aequo
        if (totaux[i] == maximum) {
            // Lit l identite dans le texte du premier appel de ce groupe
            extraireChamps(tab[premiers[i]], numero, prenom, nom, sens);
            // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
            printf("Correspondant principal : %s %s %s - %d appels, %d entrants, %d sortants\n",
                   // Utilise le debut du groupe pour retrouver l identite dans les tableaux des appels
                   prenom, nom, numero,
                   maximum, entrants[i], sortants[i]);
        }
    }
    // Retour
    // Termine la fonction void et revient dans la fonction qui l a appelee
    return;
}

// Affiche le titre, les instants time et leur difference, puis la mesure clock en millisecondes
// titre decrit le calcul, debut et fin viennent de time, debutPrecis et finPrecis viennent de clock
// Les valeurs -1 sont acceptees pour signaler une horloge indisponible sans valeur de retour
void afficherMesure(const char titre[], time_t debut, time_t fin, clock_t debutPrecis, clock_t finPrecis)
{
    // DDV
    // Traitement
    // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
    printf("%s\n", titre);
    // La valeur -1 renvoyee par time signifie que la mesure est indisponible
    if (debut == (time_t)-1 || fin == (time_t)-1) {
        // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
        printf("Mesure indisponible : time a echoue\n");
    } else {
        // Convertit l instant de debut en une date lisible deja terminee par un saut de ligne
        printf("Debut : %s", ctime(&debut));
        // Convertit separement l instant de fin en une date lisible
        printf("Fin   : %s", ctime(&fin));
        // difftime calcule la difference des instants en secondes
        printf("Duree time : %.0f seconde(s)\n", difftime(fin, debut));
        // Explique qu un zero mesure ne signifie pas que le calcul est instantane
        if (difftime(fin, debut) == 0) printf("Resolution de time insuffisante pour distinguer cette duree\n");
    }
    // Verifie aussi que les deux lectures de clock sont disponibles
    if (debutPrecis == (clock_t)-1 || finPrecis == (clock_t)-1) {
        // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
        printf("Mesure clock indisponible\n");
    } else {
        // Affiche les lectures brutes de clock en ticks avant leur conversion en millisecondes
        printf("Debut clock : %.0f ticks\nFin clock   : %.0f ticks\n",
               (double)debutPrecis, (double)finPrecis);
        // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
        printf("Duree clock : %.3f ms (resolution nominale : %.3f ms)\n",
               // Convertit les ticks en secondes puis en millisecondes avec un calcul decimal
               1000.0 * (double)(finPrecis - debutPrecis) / CLOCKS_PER_SEC,
               // Affiche la valeur nominale d un tick en millisecondes sans promettre une meilleure precision
               1000.0 / CLOCKS_PER_SEC);
        // Signale que clock ne distingue pas non plus les traitements plus courts que sa resolution
        if (finPrecis == debutPrecis) printf("Traitement trop court pour etre distingue par clock\n");
    }
    // Retour
    // Termine la fonction void et revient dans la fonction qui l a appelee
    return;
}

// Trie sur place nombre entiers avec le meme tri a bulles et un tampon entier
// valeurs contient au moins nombre cases modifiables et la fonction ne renvoie aucune valeur
void trierEntiers(int valeurs[], int nombre)
{
    // DDV
    // Utilise un tampon entier pour echanger deux valeurs sans perdre celle de gauche
    int i, temporaire, echange;
    // Traitement
    // Effectue au moins un passage, meme si le tableau est deja trie
    do {
        // Suppose au debut du passage qu aucun echange ne sera necessaire
        echange = 0;
        // Compare toutes les paires voisines d entiers en respectant la limite du tableau
        for (i = 0; i < nombre - 1; i++) {
            // Les entiers se comparent directement avec >, contrairement aux chaines
            if (valeurs[i] > valeurs[i + 1]) {
                temporaire = valeurs[i];
                valeurs[i] = valeurs[i + 1];
                valeurs[i + 1] = temporaire;
                // Signale une permutation pour imposer un nouveau passage complet
                echange = 1;
            }
        }
    // Recommence tant qu un passage a effectue au moins une permutation
    } while (echange);
    // Retour
    // Termine la fonction void et revient dans la fonction qui l a appelee
    return;
}

// Compte les groupes de nombre entiers tries entre 0 et NB_VALEURS exclu dans NB_VALEURS compteurs
// compteurs doit disposer de 25 cases qui seront remises a zero
// La fonction modifie ces compteurs et ne renvoie aucune valeur
void compterGroupes(const int valeurs[], int nombre, int compteurs[])
{
    // DDV
    // i avance dans les groupes, valeur garde le groupe courant et j initialise les compteurs
    int i = 0, valeur, j;
    // Traitement
    // Remet les 25 compteurs a zero, y compris ceux des valeurs absentes
    for (j = 0; j < NB_VALEURS; j++) compteurs[j] = 0;
    // Commence un groupe tant qu il reste une valeur a compter
    while (i < nombre) {
        // Conserve la valeur du groupe pendant que l indice i avance
        valeur = valeurs[i];
        // Reste dans le groupe tant que les valeurs voisines sont identiques
        while (i < nombre && valeurs[i] == valeur) {
            // Ajoute une occurrence au compteur du groupe courant
            compteurs[valeur]++;
            // Avance a la case suivante pour ne pas compter deux fois le meme element
            i++;
        }
    }
    // Retour
    // Termine la fonction void et revient dans la fonction qui l a appelee
    return;
}

// Initialise NB_VALEURS compteurs puis compte nombre entiers entre 0 et NB_VALEURS exclu sans tri
// compteurs doit disposer de 25 cases et chaque valeur doit etre un indice valide entre 0 et 24
// La fonction modifie ces compteurs et ne renvoie aucune valeur
void compterDirect(const int valeurs[], int nombre, int compteurs[])
{
    // DDV
    // Utilise i comme indice pour parcourir les cases du tableau
    int i;
    // Traitement
    // Initialise les 25 cases avant de commencer le comptage direct
    for (i = 0; i < NB_VALEURS; i++) compteurs[i] = 0;
    // La valeur lue sert directement d indice, par exemple la valeur 7 augmente compteurs[7]
    for (i = 0; i < nombre; i++) compteurs[valeurs[i]]++;
    // Retour
    // Termine la fonction void et revient dans la fonction qui l a appelee
    return;
}

// Mesure les histogrammes des nbAppels appels tries et des memes entiers aleatoires pour deux methodes
// tab contient nbAppels pointeurs valides avec nbAppels au plus egal a CAPACITE_APPELS
// Les textes doivent deja etre tries par numero et la fonction ne renvoie aucune valeur
void lancerExperiences(char *tab[], int nbAppels)
{
    // DDV
    // premiers garde les indices des debuts de groupes et totaux leur nombre d appels
    int premiers[CAPACITE_APPELS], totaux[CAPACITE_APPELS];
    // Separe les appels recus par Lena des appels passes par Lena pour chaque correspondant
    int entrants[CAPACITE_APPELS], sortants[CAPACITE_APPELS];
    // Garde les entiers originaux et une copie separee destinee au tri
    int valeurs[CAPACITE_APPELS], copie[CAPACITE_APPELS];
    // Conserve separement les 25 resultats de chacune des deux methodes
    int groupes[NB_VALEURS], directs[NB_VALEURS];
    // Prepare les indices, les sommes de controle et le resultat de la comparaison
    int i, j, nombre, sommeGroupes = 0, sommeDirects = 0, correct = 1;
    // Stocke les deux instants calendaires mesures par time
    time_t debut, fin;
    // Stocke les deux valeurs de clock pour calculer aussi une duree en millisecondes
    clock_t debutPrecis, finPrecis;
    // Traitement
    // Releve clock avant le traitement, sans inclure les affichages
    debutPrecis = clock();
    // Releve l instant time juste avant le calcul demande
    debut = time(NULL);
    // Mesure le calcul et la mise a zero des trois compteurs de chaque nouveau correspondant
    // Les appels sont deja tries, sans lecture du fichier ni classement dans cette mesure
    nombre = calculerHistogramme(tab, nbAppels, premiers, totaux, entrants, sortants);
    // Releve l instant time immediatement apres le calcul
    fin = time(NULL);
    // Termine la mesure clock avant toute verification ou tout affichage
    finPrecis = clock();
    // Affiche les resultats seulement une fois les deux chronometrages termines
    afficherMesure("\n=== 1 Histogramme des appels telephoniques ===", debut, fin, debutPrecis, finPrecis);
    // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
    printf("Verification histogramme telephonique : %s\n",
           verifierHistogramme(totaux, entrants, sortants, nombre, nbAppels) ? "OK" : "ECHEC");
    // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
    printf("1000 entiers entre 0 et 24 : les 25 valeurs representent les 25 correspondants du releve fourni\n");
    // Prepare exactement 1000 entiers pour cette experience
    for (i = 0; i < CAPACITE_APPELS; i++) {
        // Le reste de la division par 25 donne une valeur comprise entre 0 et 24
        valeurs[i] = rand() % NB_VALEURS;
        // Copie le meme entier pour que les deux methodes travaillent sur les memes donnees
        copie[i] = valeurs[i];
    }
    // Le tri prepare les groupes mais ne fait partie d aucune mesure d histogramme
    // Trie seulement la copie, de sorte que les entiers originaux restent disponibles
    trierEntiers(copie, CAPACITE_APPELS);
    // Releve clock avant le traitement, sans inclure les affichages
    debutPrecis = clock();
    // Releve l instant time juste avant le calcul demande
    debut = time(NULL);
    // compterGroupes initialise ses 25 compteurs puis compte les groupes de la copie deja triee
    // Le tri prealable est termine avant le debut des deux chronometrages
    compterGroupes(copie, CAPACITE_APPELS, groupes);
    // Releve l instant time immediatement apres le calcul
    fin = time(NULL);
    // Termine la mesure clock avant toute verification ou tout affichage
    finPrecis = clock();
    // Affiche les resultats seulement une fois les deux chronometrages termines
    afficherMesure("\n=== 2 Histogramme des entiers par groupes ===", debut, fin, debutPrecis, finPrecis);
    // Releve clock avant le traitement, sans inclure les affichages
    debutPrecis = clock();
    // Releve l instant time juste avant le calcul demande
    debut = time(NULL);
    // Compte directement dans les entiers originaux en incluant la remise a zero des compteurs
    compterDirect(valeurs, CAPACITE_APPELS, directs);
    // Releve l instant time immediatement apres le calcul
    fin = time(NULL);
    // Termine la mesure clock avant toute verification ou tout affichage
    finPrecis = clock();
    // Affiche les resultats seulement une fois les deux chronometrages termines
    afficherMesure("\n=== 3 Histogramme des entiers par comptage direct ===", debut, fin, debutPrecis, finPrecis);
    for (i = 0; i < NB_VALEURS; i++) {
        // Compare les effectifs de la meme valeur dans les deux histogrammes
        if (groupes[i] != directs[i]) correct = 0;
        // Cumule les occurrences obtenues avec les groupes tries
        sommeGroupes += groupes[i];
        // Cumule les occurrences obtenues avec le comptage direct
        sommeDirects += directs[i];
    }
    // Exige que chacune des deux methodes retrouve les 1000 entiers
    if (sommeGroupes != CAPACITE_APPELS || sommeDirects != CAPACITE_APPELS) correct = 0;
    // Presente le controle des 25 valeurs et les deux sommes attendues a 1000
    printf("Comparaison des 25 effectifs : %s ; sommes : %d et %d\n",
           correct ? "OK" : "ECHEC", sommeGroupes, sommeDirects);
    // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
    printf("Histogramme des entiers : un # pour 5 occurrences, arrondi superieur\n");
    for (i = 0; i < NB_VALEURS; i++) {
        // Affiche la valeur sur deux colonnes et son nombre exact d occurrences
        printf("%2d : %d ", i, directs[i]);
        // Un # represente cinq occurrences et le +4 assure l arrondi superieur
        for (j = 0; j < (directs[i] + 4) / 5; j++) putchar('#');
        // Termine la ligne pour que la prochaine barre commence en dessous
        putchar('\n');
    }
    // Affiche ce message ou ces resultats pour expliquer la situation a l utilisateur
    printf("Groupes : O(n + k) apres un tri a bulles O(n^2) au pire\n"
           "Direct : O(n + k), k = 25 compteurs, sans tri prealable\n"
           "Aucun gain de temps ne peut etre deduit de mesures nulles\n");
    // Retour
    // Termine la fonction void et revient dans la fonction qui l a appelee
    return;
}
