#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "member.h"

#define MEMBER_FILE "data/members.txt"

/* The members are stored in a dynamic array.
   nb = number of members currently in the array. */
static int nb = 0;

/* Returns the position of the member with this id, or -1 */
static int find_index(member *m, int id)
{
    int i;
    for (i = 0; i < nb; i++)
        if (m[i].id == id)
            return i;
    return -1;
}

static const char *status_text(membreStatus s)
{
    return (s == MEMBER_ACTIVE) ? "Active" : "Suspended";
}

/* File format, one member per line:
   id;nom;prenom;email;dd/mm/yyyy;nb_emprunts;etat   (etat: 0 active, 1 suspended) */

int members_load(member **m)
{
    FILE *f = fopen(MEMBER_FILE, "r");
    char line[512];
    member tmp;
    int etat;

    nb = 0;
    if (f == NULL)
        return 0;                       /* no file yet: no members */

    while (fgets(line, sizeof line, f) != NULL)
    {
        if (sscanf(line, "%d;%99[^;];%99[^;];%99[^;];%d/%d/%d;%d;%d",
                   &tmp.id, tmp.nom, tmp.prenom, tmp.email,
                   &tmp.date_inscription.day,
                   &tmp.date_inscription.month,
                   &tmp.date_inscription.year,
                   &tmp.nb_emprunts, &etat) == 9)
        {
            member *p = realloc(*m, (nb + 1) * sizeof(member));
            if (p == NULL)
                break;
            *m = p;
            tmp.etat = (etat == 1) ? MEMBER_SUSPENDED : MEMBER_ACTIVE;
            (*m)[nb] = tmp;
            nb++;
        }
    }

    fclose(f);
    return nb;
}

int member_save(member *m)
{
    FILE *f = fopen(MEMBER_FILE, "w");
    int i;

    if (f == NULL)
        return -1;

    for (i = 0; i < nb; i++)
        fprintf(f, "%d;%s;%s;%s;%02d/%02d/%04d;%d;%d\n",
                m[i].id, m[i].nom, m[i].prenom, m[i].email,
                m[i].date_inscription.day,
                m[i].date_inscription.month,
                m[i].date_inscription.year,
                m[i].nb_emprunts, (int)m[i].etat);

    fclose(f);
    return 0;
}

void member_free(member **m)
{
    free(*m);
    *m = NULL;
    nb = 0;
}

void member_add(member **m)
{
    member n;
    member *p;
    int i, max = 0;

    for (i = 0; i < nb; i++)            /* new id = biggest id + 1 */
        if ((*m)[i].id > max)
            max = (*m)[i].id;
    n.id = max + 1;

    printf("Last name: ");
    scanf(" %99[^\n]", n.nom);
    printf("First name: ");
    scanf(" %99[^\n]", n.prenom);

    do
    {
        printf("Email: ");
        scanf(" %99[^\n]", n.email);
        if (strchr(n.email, '@') == NULL)
            printf("Invalid email (missing @).\n");
    } while (strchr(n.email, '@') == NULL);

    printf("Registration date (day month year): ");
    scanf("%d %d %d", &n.date_inscription.day,
                      &n.date_inscription.month,
                      &n.date_inscription.year);

    n.nb_emprunts = 0;
    n.etat = MEMBER_ACTIVE;

    p = realloc(*m, (nb + 1) * sizeof(member));
    if (p == NULL)
    {
        printf("Memory error.\n");
        return;
    }
    *m = p;
    (*m)[nb] = n;
    nb++;
    printf("Member added with ID %d.\n", n.id);
}

void member_modify(member *m)
{
    int id, i, choix;

    printf("Member ID: ");
    scanf("%d", &id);

    i = find_index(m, id);
    if (i == -1)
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
            scanf(" %99[^\n]", m[i].nom);
            break;
        case 2:
            printf("New first name: ");
            scanf(" %99[^\n]", m[i].prenom);
            break;
        case 3:
            printf("New email: ");
            scanf(" %99[^\n]", m[i].email);
            break;
        case 4:
            m[i].etat = (m[i].etat == MEMBER_ACTIVE) ? MEMBER_SUSPENDED
                                                     : MEMBER_ACTIVE;
            break;
        default:
            printf("Invalid choice.\n");
            return;
    }
    printf("Member updated.\n");
}

void member_delete(member **m, Loan *l, fileR *res)
{
    int id, i;
    Loan *ln;
    reservation *r;

    printf("Member ID: ");
    scanf("%d", &id);

    i = find_index(*m, id);
    if (i == -1)
    {
        printf("Member not found.\n");
        return;
    }

    /* refuse if the member has an active loan */
    for (ln = l; ln != NULL; ln = ln->next)
        if (ln->member_id == id && ln->status == ACTIVE)
        {
            printf("Cannot delete: member has an active loan.\n");
            return;
        }

    /* refuse if the member has a reservation */
    for (r = res->front; r != NULL; r = r->suiv)
        if (r->idA == id)
        {
            printf("Cannot delete: member has a reservation.\n");
            return;
        }

    /* shift the next members one place to the left */
    for (; i < nb - 1; i++)
        (*m)[i] = (*m)[i + 1];
    nb--;

    if (nb == 0)
        member_free(m);

    printf("Member deleted.\n");
}

void member_display(member *m)
{
    int i;

    if (nb == 0)
    {
        printf("No members.\n");
        return;
    }

    printf("%-4s %-15s %-15s %-25s %-10s %-5s %s\n",
           "ID", "Last name", "First name", "Email", "Date", "Loans", "Status");

    for (i = 0; i < nb; i++)
        printf("%-4d %-15s %-15s %-25s %02d/%02d/%04d %-5d %s\n",
               m[i].id, m[i].nom, m[i].prenom, m[i].email,
               m[i].date_inscription.day,
               m[i].date_inscription.month,
               m[i].date_inscription.year,
               m[i].nb_emprunts, status_text(m[i].etat));
}