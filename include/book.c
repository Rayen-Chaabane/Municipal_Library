#include <stdio.h>
#include <stdlib.h>
#include "book.h"
#include "common.h"
#include <string.h>
#include <ctype.h>
#define PRIX_MAX 1000000.0
#define NB_EX_MAX 100000
#define ANNEE_MIN 1000
#define ANNEE_MAX 2026
#define MAX_CH 100
listb *creer_liste(void)
{
    listb *l = malloc(sizeof *l);
    if (l == NULL)
    {
        printf("Allocation impossible.\n");
        return NULL;
    }

    l->first = NULL;
    l->nbr = 0;
    return l;
}
int empiler_livre(listb *L, Book b)
{
    noeudb *n =bk_creer_noeud( &b);
    if (n==NULL)
    {
        return 0;
    }
     bk_push(L,n);
     return 1;
}

listb *get_liste_livre(char *file_name)
{
    listb *L = creer_liste();
    if (L == NULL)
        return NULL;

    FILE *f = fopen(file_name, "r");
    if (f == NULL)
        return L;

    char ligne[512];
    Book b;
    while (fgets(ligne, sizeof ligne, f) != NULL)
    {
        if (sscanf(ligne, "%d;%99[^;];%99[^;];%99[^;];%d;%lf;%d",
                   &b.id, b.title, b.author, b.category,
                   &b.year, &b.price, &b.nbr_copy_avaible) != 7)
            continue;
        if (!empiler_livre(L, b))
            break;
    }
    fclose(f);
    return L;
}
static int verifier(const char ch[])
{
    size_t len = strlen(ch);

    if (len == 0)                          
        return 0;

    for (size_t i = 0; i < len; i++)
    {
        if (!isdigit((unsigned char)ch[i]))
            return 0;
    }
    return 1;
}
// The next scanf can receive a new input
 static viderBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}
// verifie saisie

 static int  lireEntier(int *n)
{
    int ok = (scanf("%d", n) == 1);
    viderBuffer();
    return ok;
}

static int lireReel(double *x)
{
    int ok = (scanf("%lf", x) == 1);
    viderBuffer();
    return ok;
}

static contientChiffre(const char ch[])
{
    for (size_t i = 0; ch[i] != '\0'; i++)
    {
        if (isdigit((unsigned char)ch[i]))
            return 1;
    }
    return 0;
}
// lit une ligne (espaces permis), vide si ';' ou EOF
static void lireTexte(char *s, int taille)
{
    if (fgets(s, taille, stdin) == NULL)
    {
        s[0] = '\0';
        return;
    }

    char *nl = strchr(s, '\n');
    if (nl != NULL)
        *nl = '\0';          
    else
        viderBuffer();      

    if (strchr(s, ';') != NULL)
        s[0] = '\0';         
}
Book *creer_livre(void)
{
    int id, year, nbr_copy_available;
    char title[MAX_CH], author[MAX_CH], category[MAX_CH];
    double price;
    Book *book=malloc(sizeof(Book));
    if (book == NULL){
        return NULL;
    } 
    printf("Donner l'id du livre (6 chiffres, ex: 123456) :\n");
    while (!lireEntier(&id) || id < 100000 || id > 999999)
        printf("ID invalide! Donner exactement 6 chiffres:\n");

    printf("Donner le titre du livre\n");
    lireTexte(title, MAX_CH);
    while (strlen(title) == 0)
    {
        printf("Titre invalide!\n");
        lireTexte(title, MAX_CH);
    }

    printf("Donner l'auteur du livre\n");
    lireTexte(author, MAX_CH);
    while (strlen(author) == 0 || contientChiffre(author))
    {
        printf("Nom d'auteur invalide (non vide, sans chiffres)!\n");
        lireTexte(author, MAX_CH);
    }

    printf("Donner la categorie du livre\n");
    lireTexte(category, MAX_CH);
    while (strlen(category) == 0 || contientChiffre(category))
    {
        printf("Categorie invalide (non vide, sans chiffres)!\n");
        lireTexte(category, MAX_CH);
    }

    printf("Donner l'annee de publication du livre\n");
    while (!lireEntier(&year) || year < ANNEE_MIN || year > ANNEE_MAX)
        printf("Annee invalide! (entre %d et %d)\n", ANNEE_MIN, ANNEE_MAX);

    printf("Donner le prix du livre\n");
    while (!lireReel(&price) || price <= 0 || price > PRIX_MAX)
        printf("Prix invalide!\n");

    printf("Donner le nombre de copies du livre\n");
    while (!lireEntier(&nbr_copy_available) || nbr_copy_available < 0 || nbr_copy_available > NB_EX_MAX)
        printf("Nombre invalide!\n");
    book->id = id;
    strcpy(book->title, title);
    strcpy(book->author, author);
    strcpy(book->category, category);
    book->year = year;
    book->price = price;
    book->nbr_copy_avaible = nbr_copy_available;
    return book;
}
static bk_push(listb * P, noeudb * n)
    {
        n->next = P->first;
        P->first = n;
        P->nbr++;
    }
static *bk_pop(listb * P)
{
    noeudb *n = P->first;
    if (n != NULL)
    {
        P->first = n->next;
        n->next = NULL;
        P->nbr--;
    }
    return n;
}
static *bk_creer_noeud( Book *b)
{
    noeudb *n = (noeudb *)malloc(sizeof *n);
    if (n == NULL)
         return NULL;
    n->val = *b;
    n->next = NULL;
    return n;
}
int ajouter_livre_au_liste(listb *L, Book *b)   /* returns 1 on success, 0 on failure */
{
    if (L == NULL || b == NULL)
        return 0;

    if (recherche_livre_par_id(L, b->id) != NULL)   /* no duplicate ID */
    {
        printf("Erreur : l'identifiant %d existe deja.\n", b->id);
        return 0;
    }

    if (!empiler_livre(L, *b))                      /* insertion failed */
        return 0;

    return 1;
}
void liberer_liste_livre(listb * L)
{
    noeudb *n;
    if (L == NULL)
        return;
    while ((n = bk_pop(L)) != NULL)
        free(n);
    free(L);
}
noeudb *recherche_livre_par_id(listb * L, int id)
{
    noeudb *p;

    if (L == NULL)
        return NULL;
    for (p = L->first; p != NULL; p = p->next)
        if (p->val.id == id)
            return p;
    return NULL;
}
int supprimer_livre(listb * L, int id)
{
    listb tmp;
    tmp.first = NULL;
    tmp.nbr = 0;
     noeudb *n;
    int trouve = 0;
    if (L == NULL)
        return -1;
    while (L->first != NULL)
    {
        if (L->first->val.id == id)
        {
            trouve = 1;
            break;
        }
        bk_push(&tmp, bk_pop(L));
    }
    if (trouve)
    {
        n = bk_pop(L);
        free(n);
    }
    while (tmp.first != NULL)
        bk_push(L, bk_pop(&tmp));

    if (!trouve)
    {
         printf("Aucun livre avec l'identifiant %d.\n", id);
         return -1;
    }
    return 0;
}
int compter_livre_dispo(listb * L)
    {
        noeudb *p;
        int n = 0;
        if (L == NULL)
            return 0;
        for (p = L->first; p != NULL; p = p->next)
        {
            if (p->val.nbr_copy_avaible > 0)
                n++;
        }

        return n;
    }
int est_dispo(listb * L, Book * b)
    {
        noeudb *n;

        if (L == NULL || b == NULL)
            return 0;
        n = recherche_livre_par_id(L, b->id);
        return (n != NULL && n->val.nbr_copy_avaible > 0) ? 1 : 0;
    }
void afficher_tous_livres(listb * L)
    {
        noeudb *p;

        if (L == NULL || L->first == NULL)
        {
            printf("Le catalogue est vide.\n");
            return;
        }
        printf("%-8s %-25s %-20s %-15s %-6s %-10s %-6s\n",
               "ID", "Titre", "Auteur", "Categorie", "Annee", "Prix", "Copies");
        printf("---------------------------------------------------------------------------------------\n");
        for (p = L->first; p != NULL; p = p->next)
            printf("%-8d %-25s %-20s %-15s %-6d %-10.2f %-6d\n",
                   p->val.id, p->val.title, p->val.author, p->val.category,
                   p->val.year, p->val.price, p->val.nbr_copy_avaible);

        printf("Total : %d livre(s).\n", L->nbr);
    }
int prix(listb *L, double somme)
{
    noeudb *p;
    int n = 0;

    if (L == NULL || !(somme >= 0.0))
        return -1;

    for (p = L->first; p != NULL; p = p->next)
    {
        if (p->val.price <= somme)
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
        printf("Aucun livre a %.2f ou moins.\n", somme);
    else
        printf("%d livre(s) a %.2f ou moins.\n", n, somme);
    return n;
}
int sauvegarde_livre(listb * L,char *f)
    {

        FILE *fp;
        noeudb *p;

        if (L == NULL || f == NULL || f[0] == '\0')
            return -1;

        fp = fopen(f, "w");
        if (fp == NULL)
        {
            fprintf(stderr, "Erreur : ouverture du fichier impossible.\n");
            return -1;
        }

        for (p = L->first; p != NULL; p = p->next)
        {
            if (fprintf(fp, "%d;%s;%s;%s;%d;%.2f;%d\n",
                        p->val.id, p->val.title, p->val.author, p->val.category,
                        p->val.year, p->val.price, p->val.nbr_copy_avaible) < 0)
            {
                fprintf(stderr, "Erreur : ecriture du fichier impossible.\n");
                fclose(fp);
                return -1;
            }
        }

        if (fclose(fp) != 0)
        {
            fprintf(stderr, "Erreur : fermeture du fichier impossible.\n");
            return -1;
        }
        return 0;
    }
void afficher_livre(Book * p)
    {
        if (p == NULL)
            return;
        printf("%-8s %-25s %-20s %-15s %-6s %-10s %-6s\n",
               "ID", "Titre", "Auteur", "Categorie", "Annee", "Prix", "Copies");
        printf("---------------------------------------------------------------------------------------\n");
        printf("%-8d %-25s %-20s %-15s %-6d %-10.2f %-6d\n",
               p->id, p->title, p->author, p->category,
               p->year, p->price, p->nbr_copy_avaible);
    }
int modifier_livre(listb *L, int id)
{
    noeudb *n;
    Book   *nouv;

    if (L == NULL)
        return -1;

    n = recherche_livre_par_id(L, id);
    if (n == NULL)
    {
        printf("Aucun livre avec l'identifiant %d.\n", id);
        return -1;
    }

    printf("Modification du livre %d\n", id);
    afficher_livre(&n->val);
    printf("Donner les nouvelles informations (l'ID %d sera conserve) :\n", id);

    nouv = creer_livre();
    if (nouv == NULL)
        return -1;

    nouv->id = id;      
    n->val = *nouv;      
    free(nouv);          

    printf("Livre modifie.\n");
    return 0;
}
void Affichage_dataBase(char *ch){

    FILE *f = fopen(ch, "r");
    char  ligne[512];
    Book  b;
    int   total = 0;

    if (f == NULL)
    {
        printf("Le catalogue est vide.\n");
        return;
    }

    while (fgets(ligne, sizeof ligne, f) != NULL)
    {
        if (sscanf(ligne, "%d;%99[^;];%99[^;];%99[^;];%d;%lf;%d",
                   &b.id, b.title, b.author, b.category,
                   &b.year, &b.price, &b.nbr_copy_avaible) != 7)
            continue;                         

        if (total == 0)                       
        {
            printf("%-8s %-25s %-20s %-15s %-6s %-10s %-6s\n",
                   "ID", "Titre", "Auteur", "Categorie", "Annee", "Prix", "Copies");
            printf("---------------------------------------------------------------------------------------\n");
        }
        printf("%-8d %-25s %-20s %-15s %-6d %-10.2f %-6d\n",
               b.id, b.title, b.author, b.category,
               b.year, b.price, b.nbr_copy_avaible);
        total++;
    }
    fclose(f);

    if (total == 0)
        printf("Le catalogue est vide\n");
    else
        printf("Total : %d livre(s)\n", total);
}
void afficher_livre_dispo(listb *L)
{
    noeudb *p;
    int n = 0;

    if (L == NULL)
        return;

    for (p = L->first; p != NULL; p = p->next)
    {
        if (p->val.nbr_copy_avaible > 0)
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
        printf("Aucun livre disponible.\n");
    else
        printf("Total : %d livre(s) disponible(s).\n", n);
}
int afficher_dispo_depuis_fichier(char *nom_fichier)
{
    listb *L;

    if (nom_fichier == NULL || nom_fichier[0] == '\0')
        return -1;

    L = get_liste_livre(nom_fichier);      
    if (L == NULL)
        return -1;

    if (L->nbr == 0)
        printf("Fichier vide ou introuvable : %s\n", nom_fichier);
    else
        afficher_livre_dispo(L);           

    liberer_liste_livre(L);                
    return 0;
}