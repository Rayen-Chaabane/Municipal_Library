
#ifndef HISTORIQUE2_H
#define HISTORIQUE2_H

#include <stdbool.h>
#include "common.h"
#include "loan.h"

typedef enum
{
    EMPRUNT,
    RETOUR
} TypeHistorique;

typedef struct Historique2
{
    int idH;
    int loan_id;
    int copy_id;
    int member_id;
    Date date;
    TypeHistorique type;
    struct Historique2 *suiv;
} Historique2;

typedef struct listH2
{
    Historique2 *tete;
    Historique2 *queue;
} listH2;

void inithistorique(listH2 *l);
bool estvideH(listH2 *l);
void ajouterhistorique(listH2 *l, Loan *emprunt, TypeHistorique type, Date date);
void afficheH(listH2 *l);
Historique2 *rechercherH(listH2 *l, int id);
void libereH(listH2 *l);
void EnregistreH(listH2 *l);
void chargerH(listH2 *l);

#endif
