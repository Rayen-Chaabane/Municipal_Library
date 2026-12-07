#include <stdio.h>
#include <string.h>
#include "book.h"
#include "search.h"
#include "member.h"

void search_book(listb *L)
{
    noeudb *p;
    char texte[MAX_CH] = "";
    int choix, id = 0, annee = 0, n = 0;

    if (L == NULL || L->first == NULL)
    {
        printf("Le catalogue est vide.\n");
        return;
    }

    /* 1. choose the criterion */
    printf("1. Par ID\n2. Par titre\n3. Par auteur\n4. Par annee\nVotre choix :\n");
    if (!lireEntier(&choix) || choix < 1 || choix > 4)
    {
        printf("Choix invalide!\n");
        return;
    }

    /* 2. ask for the value to look for */
    if (choix == 1)
    {
        printf("Donner l'id :\n");
        if (!lireEntier(&id))
        {
            printf("ID invalide!\n");
            return;
        }
    }
    else if (choix == 4)
    {
        printf("Donner l'annee :\n");
        if (!lireEntier(&annee))
        {
            printf("Annee invalide!\n");
            return;
        }
    }
    else
    {
        printf("Donner le texte a chercher :\n");
        lireTexte(texte, MAX_CH);
        if (texte[0] == '\0')
        {
            printf("Saisie invalide!\n");
            return;
        }
    }

    /* 3. one loop over the list */
    for (p = L->first; p != NULL; p = p->next)
    {
        int ok;

        if (choix == 1)
            ok = (p->val.id == id);
        else if (choix == 2)
            ok = (strstr(p->val.title, texte) != NULL);
        else if (choix == 3)
            ok = (strstr(p->val.author, texte) != NULL);
        else
            ok = (p->val.year == annee);

        if (ok)
        {
            if (n == 0)                       /* header before the first result */
            {
                printf("%-8s %-25s %-20s %-15s %-6s %-10s %-6s\n",
                       "ID", "Titre", "Auteur", "Categorie", "Annee", "Prix", "Copies");
                printf("---------------------------------------------------------------------------------------\n");
            }
            printf("%-8d %-25s %-20s %-15s %-6d %-10.2f %-6d\n",
                   p->val.id, p->val.title, p->val.author, p->val.category,
                   p->val.year, p->val.price, p->val.nbr_copy_avaible);
            n++;
        }
    }

    if (n == 0)
        printf("Aucun livre trouve.\n");
    else
        printf("%d livre(s) trouve(s).\n", n);
}
void search_member(listm *L)
{
    noeudm *p;
    char texte[MAX_CH] = "";
    int choix, id = 0, n = 0;

    if (L == NULL || L->first == NULL)
    {
        printf("Aucun membre enregistre.\n");
        return;
    }

    /* 1. choose the criterion */
    printf("1. Par ID\n2. Par nom\n3. Par prenom\n4. Par email\nVotre choix :\n");
    if (!lireEntier(&choix) || choix < 1 || choix > 4)
    {
        printf("Choix invalide!\n");
        return;
    }

    /* 2. ask for the value to look for */
    if (choix == 1)
    {
        printf("Donner l'id :\n");
        if (!lireEntier(&id))
        {
            printf("ID invalide!\n");
            return;
        }
    }
    else
    {
        printf("Donner le texte a chercher :\n");
        lireTexte(texte, MAX_CH);
        if (texte[0] == '\0')
        {
            printf("Saisie invalide!\n");
            return;
        }
    }

    /* 3. one loop over the list */
    for (p = L->first; p != NULL; p = p->next)
    {
        int ok;

        if (choix == 1)
            ok = (p->val.id == id);
        else if (choix == 2)
            ok = (strstr(p->val.nom, texte) != NULL);
        else if (choix == 3)
            ok = (strstr(p->val.prenom, texte) != NULL);
        else
            ok = (strstr(p->val.email, texte) != NULL);

        if (ok)
        {
            if (n == 0)                       /* header before the first result */
            {
                printf("%-8s %-15s %-15s %-28s %-11s %-9s %-10s\n",
                       "ID", "Nom", "Prenom", "Email", "Inscrit le", "Emprunts", "Etat");
                printf("--------------------------------------------------------------------------------------------------\n");
            }
            printf("%-8d %-15s %-15s %-28s %-11s %-9d %-10s\n",
                   p->val.id, p->val.nom, p->val.prenom, p->val.email,
                   p->val.date_inscription, p->val.nb_emprunts,
                   p->val.etat == ACTIVE ? "Actif" : "Suspendu");
            n++;
        }
    }

    if (n == 0)
        printf("Aucun membre trouve.\n");
    else
        printf("%d membre(s) trouve(s).\n", n);
}