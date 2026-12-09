#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "reservation.h"
#include "member.h"

#define MEMBER_FILE "data/members.txt"

void listm_init(listm *L)
{
    L->first = NULL;
    L->nbr = 0;
}

member *member_find(listm *L, int id)
{
    noeudm *p;
    for (p = L->first; p != NULL; p = p->next)
        if (p->val.id == id)
            return &p->val;
    return NULL;
}

int member_exists(listm *L, int id)
{
    return member_find(L, id) != NULL;
}

static const char *status_text(membreStatus s)
{
    return (s == MEMBER_ACTIVE) ? "Active" : "Suspended";
}

void member_free(listm *L)
{
    noeudm *cur = L->first;
    noeudm *tmp;

    while (cur != NULL)
    {
        tmp = cur;
        cur = cur->next;
        free(tmp);
    }

    L->first = NULL;
    L->nbr = 0;
}

int members_load(listm *L)
{
    FILE *f = fopen(MEMBER_FILE, "r");
    char line[512];
    member tmp;
    int etat;
    noeudm *last = NULL;
    noeudm *n;

    member_free(L);              /* L must have been initialised with listm_init */

    if (f == NULL)
        return 0;

    while (fgets(line, sizeof line, f) != NULL)
    {
        if (sscanf(line, "%d;%99[^;];%99[^;];%99[^;];%d/%d/%d;%d;%d",
                   &tmp.id, tmp.nom, tmp.prenom, tmp.email,
                   &tmp.date_inscription.day,
                   &tmp.date_inscription.month,
                   &tmp.date_inscription.year,
                   &tmp.nb_emprunts, &etat) == 9)
        {
            n = malloc(sizeof(noeudm));
            if (n == NULL)
                break;

            tmp.etat = (etat == 1) ? MEMBER_SUSPENDED : MEMBER_ACTIVE;
            n->val = tmp;
            n->next = NULL;

            if (last == NULL)
                L->first = n;
            else
                last->next = n;

            last = n;
            L->nbr++;
        }
    }

    fclose(f);
    return L->nbr;
}

int member_save(listm *L)
{
    FILE *f = fopen(MEMBER_FILE, "w");
    noeudm *p;

    if (f == NULL)
        return -1;

    for (p = L->first; p != NULL; p = p->next)
        fprintf(f, "%d;%s;%s;%s;%02d/%02d/%04d;%d;%d\n",
                p->val.id, p->val.nom, p->val.prenom, p->val.email,
                p->val.date_inscription.day,
                p->val.date_inscription.month,
                p->val.date_inscription.year,
                p->val.nb_emprunts, (int)p->val.etat);

    fclose(f);
    return 0;
}

void member_add(listm *L)
{
    noeudm *n;
    noeudm *p;
    noeudm *last = NULL;
    int max = 0;

    n = malloc(sizeof(noeudm));
    if (n == NULL)
    {
        printf("Memory error.\n");
        return;
    }

    for (p = L->first; p != NULL; p = p->next)
    {
        if (p->val.id > max)
            max = p->val.id;
        last = p;
    }

    n->val.id = max + 1;

    printf("Last name: ");
    scanf(" %99[^\n]", n->val.nom);

    printf("First name: ");
    scanf(" %99[^\n]", n->val.prenom);

    do
    {
        printf("Email: ");
        scanf(" %99[^\n]", n->val.email);

        if (strchr(n->val.email, '@') == NULL)
            printf("Invalid email (missing @).\n");

    } while (strchr(n->val.email, '@') == NULL);

    printf("Registration date (day month year): ");
    scanf("%d %d %d", &n->val.date_inscription.day,
                      &n->val.date_inscription.month,
                      &n->val.date_inscription.year);

    n->val.nb_emprunts = 0;
    n->val.etat = MEMBER_ACTIVE;
    n->next = NULL;

    if (last == NULL)
        L->first = n;
    else
        last->next = n;

    L->nbr++;

    printf("Member added with ID %d.\n", n->val.id);
}

void member_modify(listm *L)
{
    int id, choix;
    member *m;

    printf("Member ID: ");
    scanf("%d", &id);

    m = member_find(L, id);

    if (m == NULL)
    {
        printf("Member not found.\n");
        return;
    }

    printf("1. Last name\n2. First name\n3. Email\n4. Suspend / activate\n");
    printf("What do you want to change: ");
    scanf("%d", &choix);

    switch (choix)
    {
        case 1:
            printf("New last name: ");
            scanf(" %99[^\n]", m->nom);
            break;

        case 2:
            printf("New first name: ");
            scanf(" %99[^\n]", m->prenom);
            break;

        case 3:
            printf("New email: ");
            scanf(" %99[^\n]", m->email);
            break;

        case 4:
            m->etat = (m->etat == MEMBER_ACTIVE)
                      ? MEMBER_SUSPENDED : MEMBER_ACTIVE;
            break;

        default:
            printf("Invalid choice.\n");
            return;
    }

    printf("Member updated.\n");
}

void member_delete(listm *L, Loan *l, fileR *res)
{
    int id;
    Loan *ln;
    reservation *r;
    noeudm *prev = NULL;
    noeudm *cur;

    printf("Member ID: ");
    scanf("%d", &id);

    cur = L->first;
    while (cur != NULL && cur->val.id != id)
    {
        prev = cur;
        cur = cur->next;
    }

    if (cur == NULL)
    {
        printf("Member not found.\n");
        return;
    }

    for (ln = l; ln != NULL; ln = ln->next)
    {
        if (ln->member_id == id && ln->status == ACTIVE)
        {
            printf("Cannot delete: member has an active loan.\n");
            return;
        }
    }

    for (r = res->front; r != NULL; r = r->suiv)
    {
        if (r->idA == id)
        {
            printf("Cannot delete: member has a reservation.\n");
            return;
        }
    }

    if (prev == NULL)
        L->first = cur->next;      /* deleting the head */
    else
        prev->next = cur->next;

    free(cur);
    L->nbr--;

    printf("Member deleted.\n");
}

void member_display(listm *L)
{
    noeudm *p;

    if (L->nbr == 0)
    {
        printf("No members.\n");
        return;
    }

    printf("%-4s %-15s %-15s %-25s %-10s %-5s %s\n",
           "ID", "Last name", "First name", "Email", "Date", "Loans", "Status");

    for (p = L->first; p != NULL; p = p->next)
        printf("%-4d %-15s %-15s %-25s %02d/%02d/%04d %-5d %s\n",
               p->val.id, p->val.nom, p->val.prenom, p->val.email,
               p->val.date_inscription.day,
               p->val.date_inscription.month,
               p->val.date_inscription.year,
               p->val.nb_emprunts, status_text(p->val.etat));
}