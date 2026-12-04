#include <stdio.h>

typedef struct Point{ // Si une structure se référence elle-même, on doit impérativement lui donner un nom après struct 
    int x,y,z;
    struct Point *suivant;
} Point;

typedef struct Point3D{
    int x,y,z;
} Point3D;

// points[0].x = 1;
// points[0].y = 2;
// points[0].z = 3;





int main(){
    Point3D points[3];
    // points est un tableau contenant 3 variables de type Point3D
    // chaque case du tableau est une structure complete

    // saisie des coordonnes
    for (int i = 0; i < 3; i++) {
        printf("Entrez les coordonnées du point %d (x y z) : ", i + 1);
        scanf("%d %d %d", &points[i].x, &points[i].y, &points[i].z);
    }

    // affichage des points saisis
    printf("\n--- Liste des points saisis ---\n");
    for (int i = 0; i < 3; i++) {
        printf("Point %d : x=%d y=%d z=%d\n", i + 1, points[i].x, points[i].y, points[i].z);
    }
    return 0;
}

