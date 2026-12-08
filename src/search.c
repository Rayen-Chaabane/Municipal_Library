
#include <stdio.h>
#include <string.h>
#include "book.h"
#include "search.h"
#include "member.h"
extern int nb;
static void viderBufferSearch(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

static int lireEntierSearch(int *n)
{
    int ok = (scanf("%d", n) == 1);
    viderBufferSearch();
    return ok;
}

static void lireTexteSearch(char *s, int taille)
{
    if (fgets(s, taille, stdin) == NULL)
    {
        s[0] = '\0';
        return;
    }
    s[strcspn(s, "\n")] = '\0';
}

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

    printf("1. Par ID\n2. Par titre\n3. Par auteur\n4. Par annee\nVotre choix :\n");
    if (!lireEntierSearch(&choix) || choix < 1 || choix > 4)
    {
        printf("Choix invalide!\n");
        return;
    }

    if (choix == 1)
    {
        printf("Donner l'id :\n");
        if (!lireEntierSearch(&id))
        {
            printf("ID invalide!\n");
            return;
        }
    }
    else if (choix == 4)
    {
        printf("Donner l'annee :\n");
        if (!lireEntierSearch(&annee))
        {
            printf("Annee invalide!\n");
            return;
        }
    }
    else
    {
        printf("Donner le texte a chercher :\n");
        lireTexteSearch(texte, MAX_CH);
        if (texte[0] == '\0')
        {
            printf("Saisie invalide!\n");
            return;
        }
    }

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
            if (n == 0)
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

    printf("1. Par ID\n2. Par nom\n3. Par prenom\n4. Par email\nVotre choix :\n");
    if (!lireEntierSearch(&choix) || choix < 1 || choix > 4)
    {
        printf("Choix invalide!\n");
        return;
    }

    if (choix == 1)
    {
        printf("Donner l'id :\n");
        if (!lireEntierSearch(&id))
        {
            printf("ID invalide!\n");
            return;
        }
    }
    else
    {
        printf("Donner le texte a chercher :\n");
        lireTexteSearch(texte, MAX_CH);
        if (texte[0] == '\0')
        {
            printf("Saisie invalide!\n");
            return;
        }
    }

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
            if (n == 0)
            {
                printf("%-8s %-15s %-15s %-28s %-11s %-9s %-10s\n",
                       "ID", "Nom", "Prenom", "Email", "Inscrit le", "Emprunts", "Etat");
                printf("--------------------------------------------------------------------------------------------------\n");
            }
            printf("%-8d %-15s %-15s %-28s %02d/%02d/%04d %-9d %-10s\n",
                   p->val.id, p->val.nom, p->val.prenom, p->val.email,
                   p->val.date_inscription.day, p->val.date_inscription.month, p->val.date_inscription.year,
                   p->val.nb_emprunts,
                   p->val.etat == MEMBER_ACTIVE ? "Actif" : "Suspendu");
            n++;
        }
    }

    if (n == 0)
        printf("Aucun membre trouve.\n");
    else
        printf("%d membre(s) trouve(s).\n", n);
}



void search_members(member *m)
{
    int choix, id, i, found = 0;
    char texte[MAX_CH];

    if (nb == 0 || m == NULL)
    {
        printf("No members.\n");
        return;
    }

    printf("1. By ID\n2. By last name\n3. By first name\n4. By email\nChoice: ");
    scanf("%d", &choix);
    getchar();

    if (choix == 1)
    {
        printf("Member ID: ");
        scanf("%d", &id);
        for (i = 0; i < nb; i++)
        {
            if (m[i].id == id)
            {
                printf("%d | %s %s | %s | %s\n",
                       m[i].id, m[i].nom, m[i].prenom, m[i].email, m[i].etat == MEMBER_ACTIVE ? "Active" : "Suspended");
                found = 1;
            }
        }
    }
    else if (choix >= 2 && choix <= 4)
    {
        printf("Search text: ");
        scanf(" %99[^\n]", texte);
        for (i = 0; i < nb; i++)
        {
            const char *field = (choix == 2) ? m[i].nom : (choix == 3) ? m[i].prenom : m[i].email;
            if (strstr(field, texte) != NULL)
            {
                printf("%d | %s %s | %s | %s\n",
                       m[i].id, m[i].nom, m[i].prenom, m[i].email, m[i].etat == MEMBER_ACTIVE ? "Active" : "Suspended");
                found = 1;
            }
        }
    }
    else
    {
        printf("Invalid choice.\n");
        return;
    }

    if (!found)
        printf("Member not found.\n");
}