
#ifndef LOAN_H
#define LOAN_H

#include "common.h"
#include "book.h"

typedef struct member member;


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

int emprunter(listb *L, Loan **loans, member *membres,
              int member_id, int book_id,
              Date borrowing_date, Date due_date);

int retourner(listb *L, Loan *loans, int member_id, Date return_date);

void afficher_emprunts(Loan *loans);

void liberer_emprunts(Loan **loans);

Loan *rechercher_emprunt(Loan *loans, int id);

int sauvegarder_emprunts(Loan *loans, const char *fichier);

int charger_emprunts(Loan **loans, const char *fichier);

#endif
