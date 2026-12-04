#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#ifndef HISTORIQUE
#define HISTORIQUE
typedef struct historique {
    int idL;
    int idA;
    char T[20];
    char dateemprunte[11];
    char dateretour[11];
    struct historique *suiv;
} historique;
typedef struct listeH {
    historique *tete;
    historique *queue;
} listeH;
void inithistorique(listeH* l);
bool estvideH(listeH*l);
bool compdate(char de[],char dr[]);
void ajouterhistorique(listeH*l);
void afficheH(listeH*l);
int rechercherH(listeH*l,historique*h);
void EnregistreH(listeH*l);
void chargerH(listeH *l);
void libereH(listeH*l);
void initialiserFichierH();
#endif
