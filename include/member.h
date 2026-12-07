#ifndef MEMBRE_H
#define MEMBRE_H
#define MAX_CH 100
# include "common.h"
typedef struct membreStatus{
    ACTIVE;
    SUSPENDED;
}membreStatus;

typedef struct member
{
    int id;
    char nom[MAX_CH];
    char prenom[MAX_CH];
    char email[MAX_CH];       
    Date date_inscription[11];    
    int  nb_emprunts;             
    membreStatus etat;
} member;
typedef struct noeudm {
    member val;
    struct noeudm *next;
} noeudm;

typedef struct {
    noeudm *first;
    int nbr;
} listm;
int members_load(member **m);
int member_save(member *m);
void member_free(member **m);
void member_add(member **m);
void member_modify(member *m);
void member_delete(member **m,Loan *l,fileR *res);
void member_display(member *m);
#endif

