#ifndef LOAN_H
#define LOAN_H

#include "common.h"
#include "book.h"

typedef struct Loan
{
    int loan_id;
    int copy_id;
    int member_id;

    Date borrowing_date;
    Date due_date;
    Date return_date;

    LoanStatus status;

    struct Loan *next;
} Loan;

int emprunter(listb *, Loan **, int, int, Date, Date);
int retourner(listb *, Loan *, int, Date);
void afficher_emprunts(Loan *);
void liberer_emprunts(Loan **);
Loan *rechercher_emprunt(Loan *, int);
int sauvegarder_emprunts(Loan *, const char *);
int charger_emprunts(Loan **, const char *);

#endif
