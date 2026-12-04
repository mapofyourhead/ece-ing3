#include <stdio.h>

typedef struct{
    unsigned char rouge;
    unsigned char vert;
    unsigned char bleu;
} Couleur;


typedef struct{
    int x, y, z;
    Couleur couleur; 
} Point3D;


void afficher(Point3D p){
    printf("Coord = (%d, %d, %d), couleur = (%d, %d, %d)\n",p.x, p.y, p.z,p.couleur.rouge, p.couleur.vert, p.couleur.bleu);
}

void changerCouleur(Point3D *p, Couleur c){
    p->couleur = c;
}

int main (){

    Point3D p = {5,3,1,{255,128,0}};
    Couleur vert = {0,255,0};

    // OR p.x = 10;
    // p.y = 5;
    // p.z = 2;
    // p.couleur.rouge = 255;
    // p.couleur.vert = 128;
    // p.couleur.bleu = 0;

    // printf("Coordonnees: (%d, %d, %d)\n", p.x, p.y, p.z);
    // printf("Couleur RGB : (%d, %d, %d)\n", p.couleur.rouge, p.couleur.vert, p.couleur.bleu);

    afficher(p);
    
    changerCouleur(&p, vert);

    afficher(p);
    return 0;
}