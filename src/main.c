
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "common.h"
#include "book.h"
#include "loan.h"
#include "reservation.h"
#include "historique2.h"
#include "member.h"
#include "penalities.h"
#include "search.h"

#define BOOK_FILE "data/books.txt"
#define LOAN_FILE "data/loans.txt"

Loan *emprunt_actif(Loan *l, int member_id, int book_id)
{
    while (l != NULL)
    {
        if (l->status == ACTIVE && l->copy_id == book_id &&
            (member_id == -1 || l->member_id == member_id))
            return l;

        l = l->next;
    }

    return NULL;
}

void menu_livres(listb *books)
{
    int choix, id;

    do
    {
        printf("\n=== LIVRES ===\n");
        printf("1. Ajouter un livre\n");
        printf("2. Afficher tous les livres\n");
        printf("3. Afficher les livres disponibles\n");
        printf("4. Rechercher par ID\n");
        printf("5. Modifier un livre\n");
        printf("6. Supprimer un livre\n");
        printf("7. Disponibilite d'un livre par solde\n");
        printf("0. Retour\nChoix : ");

        scanf("%d", &choix);
        getchar();

        switch (choix)
        {
        case 1:
        {
            Book *b = creer_livre();

            if (b != NULL)
            {
                if (ajouter_livre_au_liste(books, b) == -1)
                    printf("Ajout impossible.\n");
                else
                    printf("Livre ajoute.\n");

                free(b);
            }
            break;
        }

        case 2:
            Affichage_dataBase(BOOK_FILE);
            break;

        case 3:
            afficher_livre_dispo(books);
            break;

        case 4:
        {
            printf("ID du livre : ");
            scanf("%d", &id);

            noeudb *p = recherche_livre_par_id(books, id);

            if (p != NULL)
                afficher_livre(&p->val);
            else
                printf("Livre introuvable.\n");

            break;
        }

        case 5:
            printf("ID du livre : ");
            scanf("%d", &id);

            if (modifier_livre(books, id) == -1)
                printf("Livre introuvable.\n");

            break;

        case 6:
            printf("ID du livre : ");
            scanf("%d", &id);

            if (supprimer_livre(books, id) == -1)
                printf("Suppression impossible.\n");
            else
                printf("Livre supprime.\n");

            break;
        
        case 7:
            
                double somme;
                printf("Donner le solde : ");
                if (scanf("%lf", &somme) != 1)
                {
                    printf("Solde invalide.\n");
                    while (getchar() != '\n')
                        ;
                    break;
                }
                prix(books, somme);
                break;
        }
        

    } while (choix != 0);
}

void menu_membres(member **members, Loan *loans, fileR *reservations)
{
    int choix;

    do
    {
        printf("\n=== ADHERENTS ===\n");
        printf("1. Ajouter\n");
        printf("2. Afficher\n");
        printf("3. Modifier\n");
        printf("4. Supprimer\n");
        printf("5. Rechercher\n");
        printf("0. Retour\nChoix : ");

        scanf("%d", &choix);
        getchar();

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

        case 5:
            search_members(*members);
            break;
        }

    } while (choix != 0);
}

void menu_emprunts(listb *books, Loan **loans, listH2 *history,
                   ListePenalites *penalties, fileR *reservations,
                   member *members)
{
    int choix, member_id, book_id, loan_id, jours;
    int c;
    Date d_emp, d_prev, d_ret;
    Loan *p;

    do
    {
        printf("\n=== EMPRUNTS ===\n");
        printf("1. Emprunter un livre\n");
        printf("2. Retourner un livre\n");
        printf("3. Afficher les emprunts\n");
        printf("4. Rechercher par ID\n");
        printf("0. Retour\nChoix : ");

        if (scanf("%d", &choix) != 1)
        {
            printf("Choix invalide.\n");

            while ((c = getchar()) != '\n' && c != EOF)
                ;

            choix = -1;
            continue;
        }

        while ((c = getchar()) != '\n' && c != EOF)
            ;

        switch (choix)
        {
        case 1:
            printf("ID adherent : ");

            if (scanf("%d", &member_id) != 1)
            {
                printf("ID adherent invalide.\n");

                while ((c = getchar()) != '\n' && c != EOF)
                    ;

                break;
            }

            printf("ID livre : ");

            if (scanf("%d", &book_id) != 1)
            {
                printf("ID livre invalide.\n");

                while ((c = getchar()) != '\n' && c != EOF)
                    ;

                break;
            }

            printf("Date emprunt (j m a) : ");

            if (scanf("%d %d %d",
                      &d_emp.day, &d_emp.month, &d_emp.year) != 3)
            {
                printf("Date emprunt invalide.\n");

                while ((c = getchar()) != '\n' && c != EOF)
                    ;

                break;
            }

            printf("Date retour prevue (j m a) : ");

            if (scanf("%d %d %d",
                      &d_prev.day, &d_prev.month, &d_prev.year) != 3)
            {
                printf("Date retour invalide.\n");

                while ((c = getchar()) != '\n' && c != EOF)
                    ;

                break;
            }

            while ((c = getchar()) != '\n' && c != EOF)
                ;

            if (emprunter(books, loans, members, member_id, book_id,
                          d_emp, d_prev))
            {
                printf("Emprunt reussi.\n");

                p = emprunt_actif(*loans, member_id, book_id);

                if (p != NULL)
                    ajouterhistorique(history, p, EMPRUNT, d_emp);
            }
            else
                printf("Emprunt impossible.\n");

            break;

        case 2:
            printf("ID livre : ");

            if (scanf("%d", &book_id) != 1)
            {
                printf("ID livre invalide.\n");

                while ((c = getchar()) != '\n' && c != EOF)
                    ;

                break;
            }

            printf("Date retour (j m a) : ");

            if (scanf("%d %d %d",
                      &d_ret.day, &d_ret.month, &d_ret.year) != 3)
            {
                printf("Date retour invalide.\n");

                while ((c = getchar()) != '\n' && c != EOF)
                    ;

                break;
            }

            while ((c = getchar()) != '\n' && c != EOF)
                ;

            p = emprunt_actif(*loans, -1, book_id);

            if (p != NULL && retourner(books, *loans, book_id, d_ret))
            {
                printf("Livre retourne.\n");

                ajouterhistorique(history, p, RETOUR, d_ret);

                jours = calculerRetard(p->due_date, d_ret);

                if (jours > 0)
                {
                    ajouterPenalite(penalties, p);

                    printf("Retard de %d jour(s) : penalite = %.2f\n",
                           jours, calculerPenalite(jours));
                }

                if (!estvide(reservations))
                    printf("Des reservations sont en attente.\n");
            }
            else
                printf("Retour impossible.\n");

            break;

        case 3:
            afficher_emprunts(*loans);
            break;

        case 4:
            printf("ID emprunt : ");

            if (scanf("%d", &loan_id) != 1)
            {
                printf("ID emprunt invalide.\n");

                while ((c = getchar()) != '\n' && c != EOF)
                    ;

                break;
            }

            while ((c = getchar()) != '\n' && c != EOF)
                ;

            p = rechercher_emprunt(*loans, loan_id);

            if (p != NULL)
                printf("Emprunt trouve : adherent %d, livre %d\n",
                       p->member_id, p->copy_id);
            else
                printf("Emprunt introuvable.\n");

            break;

        case 0:
            break;

        default:
            printf("Choix invalide.\n");
        }

    } while (choix != 0);
}

void menu_reservations(fileR *reservations, listb *books, member *members)
{
    int choix, id;

    do
    {
        printf("\n=== RESERVATIONS ===\n");
        printf("1. Ajouter\n");
        printf("2. Afficher\n");
        printf("3. Annuler\n");
        printf("4. Traiter la prochaine\n");
        printf("0. Retour\nChoix : ");

        scanf("%d", &choix);
        getchar();

        switch (choix)
        {
        case 1:
            ajouterreser(reservations, books, members);
            break;

        case 2:
            afficherreservation(reservations);
            break;

        case 3:
            printf("ID reservation : ");
            scanf("%d", &id);

            if (rechercherreservation(reservations, id))
            {
                annulerreservation(reservations, id);
                printf("Reservation annulee.\n");
            }
            else
                printf("Reservation introuvable.\n");

            break;

        case 4:
            if (estvide(reservations))
                printf("Aucune reservation.\n");
            else
                traiterreservation(reservations);

            break;
        }

    } while (choix != 0);
}

int main(void)
{
    int choix;

    listb *books = get_liste_livre(BOOK_FILE);

    if (books == NULL)
        books = creer_liste();

    member *members = NULL;
    Loan *loans = NULL;
    fileR reservations;
    listH2 history;
    ListePenalites penalties;

    initfile(&reservations);
    inithistorique(&history);
    initPenalites(&penalties);

    members_load(&members);
    charger_emprunts(&loans, LOAN_FILE);
    chargerreservation(&reservations);
    chargerH(&history);

    do
    {
        printf("\n=== BIBLIOTHEQUE MUNICIPALE ===\n");
        printf("1. Livres\n");
        printf("2. Adherents\n");
        printf("3. Emprunts\n");
        printf("4. Reservations\n");
        printf("5. Historique\n");
        printf("6. Penalites\n");
        printf("7. Sauvegarder\n");
        printf("0. Quitter\nChoix : ");

        scanf("%d", &choix);
        getchar();

        switch (choix)
        {
        case 1:
            menu_livres(books);
            break;

        case 2:
            menu_membres(&members, loans, &reservations);
            break;

        case 3:
            menu_emprunts(books, &loans, &history,
                          &penalties, &reservations, members);
            break;

        case 4:
            menu_reservations(&reservations, books, members);
            break;

        case 5:
            if (estvideH(&history))
                printf("Historique vide.\n");
            else
                afficheH(&history);
            break;

        case 6:
            afficherPenalites(&penalties);
            break;
        case 7:

            sauvegarde_livre(books, BOOK_FILE);
            member_save(members);
            sauvegarder_emprunts(loans, LOAN_FILE);
            enregistrerreservation(&reservations);
            EnregistreH(&history);
            break;
            
        }

    } while (choix != 0);

    sauvegarde_livre(books, BOOK_FILE);
    member_save(members);
    sauvegarder_emprunts(loans, LOAN_FILE);
    enregistrerreservation(&reservations);
    EnregistreH(&history);

    liberer_liste_livre(books);
    member_free(&members);
    liberer_emprunts(&loans);
    libererfile(&reservations);
    libereH(&history);
    libererPenalites(&penalties);

    return 0;
}
