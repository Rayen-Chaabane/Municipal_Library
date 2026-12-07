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
listb *get_liste_livre(const char*);//get list(pile)from database
int ajouter_livre(listb*,Book*);//guarantie que id ne se repete pas 
noeudb *recherche_livre_par_id(listb*,int);
int modifier_livre(listb*,int);//donner l id pour modifier le livre /retourne -1 si probleme 0 sinon
int supprimer_livre(listb*,int);//donner l id pour supprimer le livre/retourne -1 si probleme 0 sinon
void afficher_livre_dispo(listb*);
int recherche_par_titre(listb*,char*);
int recherche_par_auteur(listb*,char*);
void changer_etat_livre(listb*,int);//traitement avec l id
int compter_livre_dispo(listb*);
int est_dispo(listb*,Book*);
int prix(listb*,double);//donner la somme elle te donne les livres 
int sauvegarde_livre(listb*,FILE*);
void liberer_liste_livre(listb *L);//libere toute la pile
Book *creer_livre(void);//contrainte sur saisie
void afficher_tous_livres(listb *);       // affichage du catalogue complet
void afficher_livre(const Book *);        // affichage d'un seul livre
int  empiler_livre(listb *, Book );  //a utiliser dans ajout livre
void Affichage_dataBase(char*);


#endif