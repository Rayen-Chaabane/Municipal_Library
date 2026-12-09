
#include <stdio.h>
#include <stdlib.h>
#include "loan.h"
#include "book.h"
#include "member.h"
#include "common.h"

/* Borrow a book */
int emprunter(listb *L, Loan **loans, member *membres,
              int member_id, int book_id,
              Date borrowing_date, Date due_date)
{
    noeudb *b;
    Loan *n, *p;
    int id = 1;

    if (L == NULL || loans == NULL || membres == NULL)
        return 0;

    /* Check member */
    if (!member_exists(membres, member_id))
    {
        printf("Cet adherent n'existe pas.\n");
        return 0;
    }

    /* Check book */
    b = recherche_livre_par_id(L, book_id);

    if (b == NULL)
    {
        printf("Ce livre n'existe pas.\n");
        return 0;
    }

    /* Check available copies */
    if (b->val.nbr_copy_avaible <= 0)
    {
        printf("Aucun exemplaire disponible.\n");
        printf("vous pouvez reserver le livre.\n");
        return 0;
    }

    /* Check dates */
    if (!datevalide(borrowing_date) || !datevalide(due_date))
    {
        printf("Date invalide.\n");
        return 0;
    }

    if (due_date.year < borrowing_date.year ||
        (due_date.year == borrowing_date.year &&
         due_date.month < borrowing_date.month) ||
        (due_date.year == borrowing_date.year &&
         due_date.month == borrowing_date.month &&
         due_date.day <= borrowing_date.day))
    {
        printf("La date de retour doit etre apres la date d'emprunt.\n");
        return 0;
    }

    /* Generate loan ID */
    for (p = *loans; p != NULL; p = p->next)
    {
        if (p->loan_id >= id)
            id = p->loan_id + 1;
    }

    n = malloc(sizeof(Loan));

    if (n == NULL)
        return 0;

    n->loan_id = id;
    n->copy_id = book_id;
    n->member_id = member_id;
    n->borrowing_date = borrowing_date;
    n->due_date = due_date;
    n->return_date = (Date){0, 0, 0};
    n->status = ACTIVE;

    n->next = *loans;
    *loans = n;

    b->val.nbr_copy_avaible--;

    printf("Emprunt ajoute avec succes. ID : %d\n", id);

    return 1;
}

/* Return a book */
static int date_avant(Date a, Date b)
{
    if (a.year != b.year)
        return a.year < b.year;
    if (a.month != b.month)
        return a.month < b.month;
    return a.day < b.day;
}

int retourner(listb *L, Loan *loans, int loan_id, Date return_date)
{
    Loan *p;
    noeudb *b;

    if (L == NULL || loans == NULL)
        return 0;

    if (!datevalide(return_date))
    {
        printf("Date de retour invalide.\n");
        return 0;
    }

    for (p = loans; p != NULL; p = p->next)
    {
        if (p->loan_id == loan_id && p->status == ACTIVE)
        {
            if (date_avant(return_date, p->borrowing_date))
            {
                printf("Date de retour invalide.\n");
                return 0;
            }

            b = recherche_livre_par_id(L, p->copy_id);
            if (b == NULL){
                printf("Livre non trouve.\n");
                return 0;
            }       

            p->status = RETURNED;
            p->return_date = return_date;
            b->val.nbr_copy_avaible++;

            return 1;
        }
    }

    printf("Aucun emprunt actif trouve pour cet adherent.\n");
    return 0;
}

/* Display loans */
void afficher_emprunts(Loan *loans)
{
    Loan *p;

    for (p = loans; p != NULL; p = p->next)
    {
        printf("Loan ID: %d | Member: %d | Book: %d | Status: %s\n",
               p->loan_id, p->member_id, p->copy_id,
               p->status == ACTIVE ? "ACTIVE" : "RETURNED");
    }
}

/* Free loan list */
void liberer_emprunts(Loan **loans)
{
    Loan *p;

    while (*loans != NULL)
    {
        p = *loans;
        *loans = p->next;
        free(p);
    }
}

/* Search loan by ID */
Loan *rechercher_emprunt(Loan *loans, int id)
{
    Loan *p;

    for (p = loans; p != NULL; p = p->next)
    {
        if (p->loan_id == id)
            return p;
    }

    return NULL;
}

/* Save loans */
int sauvegarder_emprunts(Loan *loans, const char *fichier)
{
    FILE *f = fopen(fichier, "w");
    Loan *p;

    if (f == NULL)
        return 0;

    for (p = loans; p != NULL; p = p->next)
    {
        fprintf(f, "%d %d %d %d %d %d %d %d %d %d %d %d %d\n",
                p->loan_id, p->copy_id, p->member_id,
                p->borrowing_date.day, p->borrowing_date.month,
                p->borrowing_date.year,
                p->due_date.day, p->due_date.month, p->due_date.year,
                p->return_date.day, p->return_date.month,
                p->return_date.year, p->status);
    }

    fclose(f);
    return 1;
}

/* Load loans */
int charger_emprunts(Loan **loans, const char *fichier)
{
    FILE *f = fopen(fichier, "r");
    Loan *n, *last = NULL;
    int status;

    if (f == NULL)
        return 0;

    liberer_emprunts(loans);

    while (1)
    {
        n = malloc(sizeof(Loan));

        if (n == NULL)
        {
            fclose(f);
            return 0;
        }

        if (fscanf(f, "%d %d %d %d %d %d %d %d %d %d %d %d %d",
                   &n->loan_id, &n->copy_id, &n->member_id,
                   &n->borrowing_date.day, &n->borrowing_date.month,
                   &n->borrowing_date.year,
                   &n->due_date.day, &n->due_date.month,
                   &n->due_date.year,
                   &n->return_date.day, &n->return_date.month,
                   &n->return_date.year, &status) != 13)
        {
            free(n);
            break;
        }

        n->status = (LoanStatus)status;
        n->next = NULL;

        if (*loans == NULL)
            *loans = n;
        else
            last->next = n;

        last = n;
    }

    fclose(f);
    return 1;
}
