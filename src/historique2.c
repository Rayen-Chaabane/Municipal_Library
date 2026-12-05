#include<stdio.h>
#include<stdlib.h>
#include "historique2.h"
#include <stdbool.h>
void inithistorique(listH2* l){
    l->tete=NULL;
    l->queue=NULL;
}
bool estvideH(listH2*l){
    return(l->tete==NULL);
}
void ajouterhistorique(listH2 *l, Loan *emprunt,TypeHistorique type, Date date){
    Historique2*r = malloc(sizeof(Historique2));

    if (r == NULL)
    {
        printf("Erreur allocation memoire\n");
        return;
    }
    int id = 1;
    Historique2 *p = l->tete;

    while (p != NULL)
    {
    if (p->idH >= id)
        id = p->idH + 1;

    p = p->suiv;
}
    r->idH = id;
    r->loan_id = emprunt->loan_id;
    r->copy_id = emprunt->copy_id;
    r->member_id = emprunt->member_id;
    r->type = type;
    r->date = date;
    r->suiv = NULL;

    if (estvideH(l))
    {
        l->tete = r;
        l->queue = r;
    }
    else
    {
        l->queue->suiv = r;
        l->queue = r;
    }

    printf("Operation ajoutee a l'historique\n");
}

void afficheH(listH2*l){
    Historique2*p=l->tete;
    if (estvideH(l))
    {
        printf("L'historique est vide.\n");
        return;
    }
    while (p != NULL)
    {
        printf("ID emprunt : %d\n", p->loan_id);
        printf("ID exemplaire : %d\n", p->copy_id);
        printf("ID adherent : %d\n", p->member_id);

        if (p->type == EMPRUNT)
            printf("Type : Emprunt\n");
        else if (p->type == RETOUR)
            printf("Type : Retour\n");

        printf("Date : %02d/%02d/%04d\n",p->date.day,p->date.month,p->date.year);
        p = p->suiv;
    }
}
Historique2* rechercherH(listH2*l,int id){
    Historique2*p=l->tete;
    while ((p!=NULL)){
        if (p->idH==id){
            return p;
        }
        else{
            p=p->suiv;
        }
    }
    return NULL;
}
void EnregistreH(listH2*l){
    FILE*fp=fopen("historique.txt","w");
    if (fp==NULL){
        printf("erreur d'ouverture du fichier\n");
        return;
    }
    Historique2*r=l->tete;
    while(r!=NULL){
       fprintf(fp, "%d %d %d %d %d %d %d %d\n",r->idH,r->loan_id,r->copy_id,r->member_id,r->date.day,r->date.month,r->date.year,r->type);
        r=r->suiv;
    }
    fclose(fp);
}
void chargerH(listH2 *l) {
    FILE *fp = fopen("historique.txt", "r");

    if (fp == NULL) {
        printf("Erreur d'ouverture du fichier\n");
        return;
    }
    inithistorique(l);
    while (1) {
        Historique2 *r = malloc(sizeof(Historique2));
        if (r == NULL) {
            printf("Erreur allocation memoire\n");
            break;
        }
        int type;
        if (fscanf(fp, "%d %d %d %d %d %d %d %d",&r->idH,&r->loan_id,&r->copy_id, &r->member_id,&r->date.day,&r->date.month,&r->date.year,&type) != 8) {
            free(r);
            break;
        }
        r->type = (TypeHistorique)type;
        r->suiv = NULL;
        if (estvideH(l)) {
            l->tete = r;
            l->queue = r;
        } else {
            l->queue->suiv = r;
            l->queue = r;
        }
    }
    fclose(fp);
}

void libereH(listH2*l){
    Historique2*r=l->tete;
    while(r!=NULL){
        Historique2*h=r;
        r=r->suiv;
        free(h);
    }
    l->tete=NULL;
    l->queue=NULL;
    printf("L'historique est supprimé avec succès");
}
