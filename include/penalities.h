#ifndef PENALTIES_H
#define PENALTIES_H

#include "common.h"
#include "loan.h"

typedef struct Penalty
{
    int id;
    int loan_id;
    int member_id;
    int jours_retard;
    double montant;
    struct Penalty *next;
} Penalty;
typedef struct
{
    Penalty *tete;
    Penalty *queue;
} ListePenalites;
void initPenalites(ListePenalites *l);
int calculerRetard(Date dateLimite, Date dateRetour);
double calculerPenalite(int joursRetard);
void ajouterPenalite(ListePenalites *l, Loan *emprunt);
void afficherPenalites(ListePenalites *l);
void libererPenalites(ListePenalites *l);

#endif