#ifndef BOOK_H
#define BOOK_H

#include "common.h"

#define MAX_CH 100
typedef struct {
    int    id;
    char   title[MAX_CH];
    char   author[MAX_CH];
    char   category[MAX_CH];
    int    year;
    double price;
    int nbr_copy_avaible;//etat du livre
} Book;

typedef struct noeudb
{
    Book val;
    struct noeudb *next;
} noeudb;
typedef struct 
{
    noeudb *first;
    int nbr;
} listb;//pile
listb *creer_liste(void);
listb *get_liste_livre(char*);
int ajouter_livre_au_liste(listb*,Book*);
noeudb *recherche_livre_par_id(listb*,int);
int modifier_livre(listb*,int);
int supprimer_livre(listb*,int);
void afficher_livre_dispo(listb*);
int compter_livre_dispo(listb*);
int est_dispo(listb*,Book*);
int prix(listb*,double);
int sauvegarde_livre(listb*,char*);
void liberer_liste_livre(listb *L);
Book *creer_livre(void);
void afficher_tous_livres(listb *);
void afficher_livre( Book *);
int  empiler_livre(listb *, Book );
void Affichage_dataBase(char*);
int afficher_dispo_depuis_fichier(char *nom_fichier);

#endif