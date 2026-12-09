#ifndef MEMBER_H
#define MEMBER_H

#include "common.h"
#include "loan.h"

#ifndef MAX_CH
#define MAX_CH 100
#endif

struct fileR;

typedef enum
{
    MEMBER_ACTIVE,
    MEMBER_SUSPENDED
} membreStatus;

typedef struct member
{
    int id;
    char nom[MAX_CH];
    char prenom[MAX_CH];
    char email[MAX_CH];
    Date date_inscription;
    int nb_emprunts;
    membreStatus etat;
} member;

typedef struct noeudm
{
    member val;
    struct noeudm *next;
} noeudm;

typedef struct listm
{
    noeudm *first;
    int nbr;
} listm;

void listm_init(listm *L);
int  members_load(listm *L);
int  member_save(listm *L);
void member_free(listm *L);
void member_add(listm *L);
void member_modify(listm *L);
void member_delete(listm *L, Loan *l, struct fileR *res);
void member_display(listm *L);

member *member_find(listm *L, int id);
int     member_exists(listm *L, int id);

#endif