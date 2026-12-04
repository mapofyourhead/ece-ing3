#include<stdio.h>

typedef struct { //or sturct Point {
    int x,y,z;
} Point3D; // Point est le nom "technique" de la structure (facultatif mais parfois utile pour d’autres
// declarations). Point3D est le nouveau nom de type (alias de type) créé grâce à typedef


Point3D lire(void){
    Point3D p; // struct Point p;
    printf("Entrez x, y, et z : ");
    scanf("%d %d %d", &p.x, &p.y, &p.z);
    return p;
}

void deplacer (Point3D *p){
    p -> x +=1;
    p -> y +=1;
    p -> z +=1;
}

void afficher(Point3D p){
    printf("x=%d, y=%d, z=%d\n", p.x, p.y, p.z);
}

int main (){

    Point3D p; //or struct point p;

    p = lire();
    printf("Avant deplacement : ");
    afficher (p);

    deplacer (&p);

    printf("Apres deplacement : ");
    afficher(p);
    
}