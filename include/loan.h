
#ifndef LOAN_H
#define LOAN_H

#include "common.h"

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

#endif
