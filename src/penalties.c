#include <stdio.h>
#include <stdlib.h>
#include "penalities.h"
void initPenalites(ListePenalites *l)
{
    l->tete = NULL;
    l->queue = NULL;
}
int convertirEnJours(Date d)
{
    int jours = d.year * 365 + d.day;

    for (int i = 1; i < d.month; i++)
    {
        if (i == 2)
            jours += 28;
        else if (i == 4 || i == 6 || i == 9 || i == 11)
            jours += 30;
        else
            jours += 31;
    }

    return jours;
}
int calculerRetard(Date dateLimite, Date dateRetour)
{
    int joursLimite = convertirEnJours(dateLimite);
    int joursRetour = convertirEnJours(dateRetour);

    int retard = joursRetour - joursLimite;

    if (retard < 0)
        return 0;

    return retard;
}
double calculerPenalite(int joursRetard)
{
    return joursRetard * 1.0;
}
void ajouterPenalite(ListePenalites *l, Loan *emprunt)
{
    if (l == NULL || emprunt == NULL)
        return;

    if (emprunt->status != RETURNED)
        return;

    int retard = calculerRetard(emprunt->due_date,emprunt->return_date);

    if (retard == 0)
        return;

    Penalty *p = malloc(sizeof(Penalty));

    if (p == NULL)
        return;

    p->id = 1;

    if (l->queue != NULL)
        p->id = l->queue->id + 1;

    p->loan_id = emprunt->loan_id;
    p->member_id = emprunt->member_id;
    p->jours_retard = retard;
    p->montant = calculerPenalite(retard);
    p->next = NULL;

    if (l->tete == NULL)
    {
        l->tete = p;
        l->queue = p;
    }
    else
    {
        l->queue->next = p;
        l->queue = p;
    }
}
void afficherPenalites(ListePenalites *l)
{
    if (l == NULL || l->tete == NULL)
    {
        printf("Aucune penalite.\n");
        return;
    }
    Penalty *p = l->tete;
    while (p != NULL)
    {
        printf("ID penalite : %d\n", p->id);
        printf("ID emprunt : %d\n", p->loan_id);
        printf("ID adherent : %d\n", p->member_id);
        printf("Jours de retard : %d\n", p->jours_retard);
        printf("Montant : %.2f DT\n", p->montant);
        p = p->next;
    }
}
void libererPenalites(ListePenalites *l)
{
    if (l == NULL)
        return;

    Penalty *p = l->tete;

    while (p != NULL)
    {
        Penalty *temp = p;
        p = p->next;
        free(temp);
    }

    l->tete = NULL;
    l->queue = NULL;
}
