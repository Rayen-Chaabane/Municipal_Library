
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "historique2.h"
#define HISTORIQUE_FILE "data/historique.txt"
static bool datevalideH(Date d)
{
    int jours[] = {31,28,31,30,31,30,31,31,30,31,30,31};

    if (d.year < 1 || d.month < 1 || d.month > 12)
        return false;

    if (d.year % 400 == 0 ||
        (d.year % 4 == 0 && d.year % 100 != 0))
        jours[1] = 29;

    return d.day >= 1 && d.day <= jours[d.month - 1];
}

void inithistorique(listH2 *l)
{
    if (l == NULL)
        return;

    l->tete = NULL;
    l->queue = NULL;
}

bool estvideH(listH2 *l)
{
    return (l == NULL || l->tete == NULL);
}

void ajouterhistorique(listH2 *l, Loan *emprunt,
                       TypeHistorique type, Date date)
{
    if (l == NULL || emprunt == NULL)
    {
        printf("Erreur : historique ou emprunt invalide\n");
        return;
    }

    if (type != EMPRUNT && type != RETOUR)
    {
        printf("Erreur : type d'historique invalide\n");
        return;
    }

    if (emprunt->loan_id <= 0 ||
        emprunt->copy_id <= 0 ||
        emprunt->member_id <= 0)
    {
        printf("Erreur : informations du pret invalides\n");
        return;
    }

    if (!datevalideH(date))
    {
        printf("Erreur : date invalide\n");
        return;
    }

    Historique2 *r = malloc(sizeof(Historique2));

    if (r == NULL)
    {
        printf("Erreur allocation memoire\n");
        return;
    }

    int id = 1;
    Historique2 *p = l->tete;

    while (p != NULL)
    {
        if (p->idH >= id)
            id = p->idH + 1;

        p = p->suiv;
    }

    r->idH = id;
    r->loan_id = emprunt->loan_id;
    r->copy_id = emprunt->copy_id;
    r->member_id = emprunt->member_id;
    r->type = type;
    r->date = date;
    r->suiv = NULL;

    if (estvideH(l))
    {
        l->tete = r;
        l->queue = r;
    }
    else
    {
        l->queue->suiv = r;
        l->queue = r;
    }

    printf("Operation ajoutee a l'historique\n");
}

void afficheH(listH2 *l)
{
    if (estvideH(l))
    {
        printf("Historique vide\n");
        return;
    }

    Historique2 *p = l->tete;

    while (p != NULL)
    {
        printf("ID historique : %d | ID pret : %d | ID copie : %d | ID adherent : %d | Date : %02d/%02d/%04d | Type : %s\n",
               p->idH, p->loan_id, p->copy_id,
               p->member_id, p->date.day,
               p->date.month, p->date.year,
               p->type == EMPRUNT ? "EMPRUNT" : "RETOUR");

        p = p->suiv;
    }
}

Historique2 *rechercherH(listH2 *l, int id)
{
    if (l == NULL)
        return NULL;

    Historique2 *p = l->tete;

    while (p != NULL)
    {
        if (p->idH == id)
            return p;

        p = p->suiv;
    }

    return NULL;
}

void libereH(listH2 *l)
{
    if (l == NULL)
        return;

    Historique2 *p = l->tete;

    while (p != NULL)
    {
        Historique2 *temp = p;
        p = p->suiv;
        free(temp);
    }

    l->tete = NULL;
    l->queue = NULL;
}

void EnregistreH(listH2 *l)
{
    if (l == NULL)
        return;

    FILE *fp = fopen(HISTORIQUE_FILE, "w");

    if (fp == NULL)
    {
        printf("Erreur ouverture fichier historique\n");
        return;
    }

    Historique2 *p = l->tete;

    while (p != NULL)
    {
        fprintf(fp, "%d %d %d %d %d %d %d %d\n",
                p->idH,
                p->loan_id,
                p->copy_id,
                p->member_id,
                p->date.day,
                p->date.month,
                p->date.year,
                (int)p->type);

        p = p->suiv;
    }

    fclose(fp);
}

void chargerH(listH2 *l)
{
    if (l == NULL)
        return;

    FILE *fp = fopen(HISTORIQUE_FILE, "r");

    if (fp == NULL)
    {
        printf("Aucun fichier historique trouve\n");
        return;
    }

    while (true)
    {
        Historique2 *r = malloc(sizeof(Historique2));

        if (r == NULL)
        {
            printf("Erreur allocation memoire\n");
            break;
        }

        int type;

        int resultat = fscanf(fp, "%d %d %d %d %d %d %d %d",
                              &r->idH,
                              &r->loan_id,
                              &r->copy_id,
                              &r->member_id,
                              &r->date.day,
                              &r->date.month,
                              &r->date.year,
                              &type);

        if (resultat == EOF)
        {
            free(r);
            break;
        }

        if (resultat != 8)
        {
            free(r);
            printf("Erreur de format dans le fichier historique\n");
            break;
        }

        if (r->idH <= 0 ||
            r->loan_id <= 0 ||
            r->copy_id <= 0 ||
            r->member_id <= 0 ||
            (type != EMPRUNT && type != RETOUR) ||
            !datevalideH(r->date) ||
            rechercherH(l, r->idH) != NULL)
        {
            free(r);
            printf("Enregistrement historique invalide ignore\n");
            continue;
        }

        r->type = (TypeHistorique)type;
        r->suiv = NULL;

        if (estvideH(l))
        {
            l->tete = r;
            l->queue = r;
        }
        else
        {
            l->queue->suiv = r;
            l->queue = r;
        }
    }

    fclose(fp);
}