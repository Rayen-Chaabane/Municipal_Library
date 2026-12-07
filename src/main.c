#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* Order matters: loan.h needs book.h, member.h needs loan.h and reservation.h */
#include "common.h"
#include "book.h"
#include "loan.h"
#include "reservation.h"
#include "historique2.h"
#include "member.h"

#define BOOK_FILE "books.txt"
#define LOAN_FILE "loans.txt"

/* Read a date (day month year) */
static void lire_date(const char *message, Date *d)
{
    printf("%s (day month year): ", message);
    scanf("%d %d %d", &d->day, &d->month, &d->year);
}

/* Main menu */
void afficher_menu(void)
{
    printf("\n========== MUNICIPAL LIBRARY ==========\n");
    printf("1. Manage books\n");
    printf("2. Manage members\n");
    printf("3. Manage loans\n");
    printf("4. Manage reservations\n");
    printf("5. View history\n");
    printf("0. Exit\n");
    printf("=======================================\n");
    printf("Choice: ");
}

/* Books menu */
void menu_livres(listb *books)
{
    int choix;
    int id;
    Book b;

    do
    {
        printf("\n========== BOOKS ==========\n");
        printf("1. Add a book\n");
        printf("2. Display all books\n");
        printf("3. Display available books\n");
        printf("4. Search book by ID\n");
        printf("5. Search book by title\n");
        printf("6. Search book by author\n");
        printf("7. Modify a book\n");
        printf("8. Delete a book\n");
        printf("0. Back\n");
        printf("Choice: ");

        if (scanf("%d", &choix) != 1)
            return;

        switch (choix)
        {
            case 1:
                printf("Enter book information:\n");
                if (valide_saisie_livre(&b))
                    ajouter_livre(books, &b);
                break;

            case 2:
                afficher_tous_livres(books);
                break;

            case 3:
                afficher_livre_dispo(books);
                break;

            case 4:
            {
                printf("Book ID: ");
                scanf("%d", &id);
                noeudb *p = recherche_livre_par_id(books, id);
                if (p != NULL)
                    afficher_livre(&p->val);
                else
                    printf("Book not found.\n");
                break;
            }

            case 5:
            {
                char title[MAX_CH];
                printf("Title: ");
                scanf(" %99[^\n]", title);
                recherche_par_titre(books, title);
                break;
            }

            case 6:
            {
                char author[MAX_CH];
                printf("Author: ");
                scanf(" %99[^\n]", author);
                recherche_par_auteur(books, author);
                break;
            }

            case 7:
                printf("Book ID: ");
                scanf("%d", &id);
                if (modifier_livre(books, id) == -1)
                    printf("Book not found.\n");
                break;

            case 8:
                printf("Book ID: ");
                scanf("%d", &id);
                if (supprimer_livre(books, id) == -1)
                    printf("Book not found.\n");
                break;

            case 0:
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choix != 0);
}

/* Members menu */
void menu_membres(member **members, Loan *loans, fileR *reservations)
{
    int choix;

    do
    {
        printf("\n========== MEMBERS ==========\n");
        printf("1. Add member\n");
        printf("2. Display members\n");
        printf("3. Modify member\n");
        printf("4. Delete member\n");
        printf("0. Back\n");
        printf("Choice: ");

        if (scanf("%d", &choix) != 1)
            return;

        switch (choix)
        {
            case 1:
                member_add(members);
                break;

            case 2:
                member_display(*members);
                break;
            case 3:
                member_modify(*members);
                break;

            case 4:
                member_delete(members, loans, reservations);
                break;

            case 0:
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choix != 0);
}

/* Loans menu */
void menu_emprunts(listb *books, Loan **loans)
{
    int choix;
    int member_id, book_id, loan_id;
    Date borrowing_date, due_date, return_date;

    do
    {
        printf("\n========== LOANS ==========\n");
        printf("1. Borrow a book\n");
        printf("2. Return a book\n");
        printf("3. Display loans\n");
        printf("4. Search loan by ID\n");
        printf("0. Back\n");
        printf("Choice: ");

        if (scanf("%d", &choix) != 1)
            return;

        switch (choix)
        {
            case 1:
                printf("Member ID: ");
                scanf("%d", &member_id);
                printf("Book ID: ");
                scanf("%d", &book_id);
                lire_date("Borrowing date", &borrowing_date);
                lire_date("Due date", &due_date);

                if (emprunter(books, loans, member_id, book_id,
                              borrowing_date, due_date))
                    printf("Book borrowed successfully.\n");
                else
                    printf("Borrowing failed.\n");
                break;

            case 2:
                printf("Book ID: ");
                scanf("%d", &book_id);
                lire_date("Return date", &return_date);

                if (retourner(books, *loans, book_id, return_date))
                    printf("Book returned successfully.\n");
                else
                    printf("Return failed.\n");
                break;

            case 3:
                afficher_emprunts(*loans);
                break;

            case 4:
            {
                printf("Loan ID: ");
                scanf("%d", &loan_id);
                Loan *p = rechercher_emprunt(*loans, loan_id);
                if (p != NULL)
                    printf("Loan found: Member %d, Book %d\n",
                           p->member_id, p->copy_id);
                else
                    printf("Loan not found.\n");
                break;
            }

            case 0:
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choix != 0);
}

/* Reservations menu */
void menu_reservations(fileR *reservations)
{
    int choix;
    int id;

    do
    {
        printf("\n========== RESERVATIONS ==========\n");
        printf("1. Add reservation\n");
        printf("2. Display reservations\n");
        printf("3. Cancel reservation\n");
        printf("0. Back\n");
        printf("Choice: ");

        if (scanf("%d", &choix) != 1)
            return;

        switch (choix)
        {
            case 1:
                ajouterreser(reservations);
                break;

            case 2:
                afficherreservation(reservations);
                break;

            case 3:
                printf("Reservation ID: ");
                scanf("%d", &id);
                annulerreservation(reservations, id);
                break;

            case 0:
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choix != 0);
}

/* History menu */
void menu_historique(listeH *history)
{
    printf("\n========== HISTORY ==========\n");
    afficheH(history);
}

/* Application entry point */
int main(void)
{
    int choix;

    listb *books = creer_liste_livre(BOOK_FILE);   /* loaded from file */
    member *members = NULL;
    Loan *loans = NULL;
    fileR reservations;
    listeH history;

    if (books == NULL)
    {
        printf("Error: cannot load books.\n");
        return 1;
    }

    /* Initialize structures */
    initfile(&reservations);
    inithistorique(&history);

    /* Load saved data */
    members_load(&members);
    charger_emprunts(&loans, LOAN_FILE);
    chargerreservation(&reservations);
    chargerH(&history);

    printf("\nWelcome to the Municipal Library System!\n");

    do
    {
        afficher_menu();

        if (scanf("%d", &choix) != 1)
        {
            printf("Invalid input.\n");
            break;
        }

        switch (choix)
        {
            case 1:
                menu_livres(books);
                break;

            case 2:
                menu_membres(&members, loans, &reservations);
                break;

            case 3:
                menu_emprunts(books, &loans);
                break;

            case 4:
                menu_reservations(&reservations);
                break;

            case 5:
                menu_historique(&history);
                break;

            case 0:
                printf("Saving data and closing application...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choix != 0);

    /* Save data */
    sauvegarde_livre(books, BOOK_FILE);
    member_save(members);
    sauvegarder_emprunts(loans, LOAN_FILE);
    enregistrerreservation(&reservations);
    EnregistreH(&history);

    /* Release memory */
    liberer_liste_livre(books);
    member_free(&members);
    liberer_emprunts(&loans);
    libererfile(&reservations);
    libereH(&history);

    printf("Application closed successfully.\n");

    return 0;
}