
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "common.h"
#include "book.h"
#include "loan.h"
#include "reservation.h"
#include "historique.h"

int main(void)
{
    listb books = {NULL, 0};
    Loan *loans = NULL;
    fileR reservations;
    listeH history;

    initfile(&reservations);
    inithistorique(&history);

    printf("Municipal Library System started.\n");

    /* Program operations will be connected here */

    liberer_liste_livre(&books);
    libererfile(&reservations);
    libereH(&history);

    while (loans != NULL)
    {
        Loan *temp = loans;
        loans = loans->next;
        free(temp);
    }

    return 0;
}
