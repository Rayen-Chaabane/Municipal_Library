#include <stdio.h>
#include <stdbool.h>
#ifndef Historique
#define Historique

typedef struct {
    int idL;
    int idA;
    char T[20];              /* "emprunt" ou "retour" */
    char dateemprunte[11];   /* jj/mm/aaaa */
    char dateretour[11];
    struct historique *suiv;
} historique;

typedef struct {
    historique *tete;
    historique *queue;
} listeH;

void inithistorique(listeH *l);
bool estvideH(listeH *l);
bool datevalide(char d[]);
bool compdate(char de[], char dr[]);
void ajouterhistorique(listeH *l);
void afficheH(listeH *l);
int  rechercherH(listeH *l, historique *h);
void EnregistreH(listeH *l);
void chargerH(listeH *l);
void libereH(listeH *l);

#endif