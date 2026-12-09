
#include<stdio.h>
#include"reservation.h"
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include "common.h"
#include "book.h"
#include "member.h"
#define RESERVATION_FILE "data/reservations.txt"



void initfile(fileR* f){
    f->front=NULL;
    f->rear=NULL;
}

bool estvide(fileR*f){
    return (f->front==NULL);
}

bool livreExiste(listb *livres, int id){
    noeudb *p=livres->first;

    while(p!=NULL){
        if(p->val.id==id)
            return true;
        p=p->next;
    }
    return false;
}

bool adherentExiste(listm *membres, int id){
    noeudm *p=membres->first;

    while(p!=NULL){
        if(p->val.id==id)
            return true;
        p=p->next;
    }
    return false;
}

bool datevalide(Date d){
    int jours[]={31,28,31,30,31,30,31,31,30,31,30,31};

    if(d.year<1 || d.month<1 || d.month>12)
        return false;

    if(d.year%400==0 || (d.year%4==0 && d.year%100!=0))
        jours[1]=29;

    if(d.day<1 || d.day>jours[d.month-1])
        return false;

    return true;
}

bool rechercherreservation(fileR*f,int id){
    if(f==NULL)
        return false;

    reservation*v=f->front;

    while(v!=NULL){
        if(v->idR==id)
            return true;
        v=v->suiv;
    }
    return false;
}

void ajouterreser(fileR *f, listb *livres, member *membres)
{
    if (f == NULL || livres == NULL || membres == NULL)
    {
        printf("Erreur : liste invalide\n");
        return;
    }

    reservation *r = malloc(sizeof(reservation));
    if (r == NULL)
    {
        printf("Erreur d'allocation de memoire\n");
        return;
    }

    int id = 1;
    reservation *q = f->front;
    while (q != NULL)
    {
        if (q->idR >= id)
            id = q->idR + 1;
        q = q->suiv;
    }

    r->idR = id;
    printf("ID reservation attribue : %d\n", r->idR);

    printf("Donner id livre : ");
    if (scanf("%d", &r->idL) != 1)
    {
        printf("ID invalide\n");
        free(r);
        return;
    }

    noeudb *p = recherche_livre_par_id(livres, r->idL);
    if (p == NULL)
    {
        printf("Ce livre n'existe pas\n");
        free(r);
        return;
    }

    if (p->val.nbr_copy_avaible > 0)
    {
        printf("Des copies sont disponibles. Reservation inutile\n");
        free(r);
        return;
    }

    printf("Donner id adherent : ");
    if (scanf("%d", &r->idA) != 1)
    {
        printf("ID invalide\n");
        free(r);
        return;
    }

    /* Use member_exists (or your actual member lookup) instead of casting member* to noeudm* */
    if (!member_exists(membres, r->idA))
    {
        printf("Cet adherent n'existe pas\n");
        free(r);
        return;
    }

    printf("Donner le jour : ");
    if (scanf("%d", &r->date.day) != 1)
    {
        printf("Date invalide\n");
        free(r);
        return;
    }

    printf("Donner le mois : ");
    if (scanf("%d", &r->date.month) != 1)
    {
        printf("Date invalide\n");
        free(r);
        return;
    }

    printf("Donner l'annee : ");
    if (scanf("%d", &r->date.year) != 1)
    {
        printf("Date invalide\n");
        free(r);
        return;
    }

    if (!datevalide(r->date))
    {
        printf("Date invalide\n");
        free(r);
        return;
    }

    r->suiv = NULL;

    if (estvide(f))
    {
        f->front = r;
        f->rear = r;
    }
    else
    {
        f->rear->suiv = r;
        f->rear = r;
    }

    printf("Reservation ajoutee avec succes\n");
}
void traiterreservation(fileR*f){
    if(estvide(f)){
        printf("aucune reservation a traiter\n");
    }
    else{
        reservation*r=f->front;
        f->front=f->front->suiv;
        free(r);
        printf("reservation traitée avec succès\n");

        if(f->front==NULL){
            f->rear=NULL;
        }
    }
}

void enregistrerreservation(fileR*f){
    FILE*fp=fopen(RESERVATION_FILE,"w");

    if(fp==NULL){
        printf("erreur d'ouverture du fichier\n");
        return;
    }

    reservation*r=f->front;

    while(r!=NULL){
        fprintf(fp,"%d %d %d %d %d %d\n",
        r->idR,r->idL,r->idA,
        r->date.day,r->date.month,r->date.year);
        r=r->suiv;
    }

    fclose(fp);
}

void chargerreservation(fileR *f){
    FILE *fp=fopen(RESERVATION_FILE ,"r");

    if(fp==NULL){
        printf("Erreur d'ouverture du fichier\n");
        return;
    }

    while(true){
        reservation *r=malloc(sizeof(reservation));

        if(r==NULL){
            printf("Erreur d'allocation mémoire\n");
            fclose(fp);
            return;
        }

        if(fscanf(fp,"%d %d %d %d %d %d",
        &r->idR,&r->idL,&r->idA,
        &r->date.day,&r->date.month,&r->date.year)!=6){
            free(r);
            break;
        }

        if(r->idR<=0 || r->idL<=0 || r->idA<=0 ||
           !datevalide(r->date) || rechercherreservation(f,r->idR)){
            free(r);
            continue;
        }

        r->suiv=NULL;

        if(estvide(f)){
            f->front=r;
            f->rear=r;
        }
        else{
            f->rear->suiv=r;
            f->rear=r;
        }
    }

    fclose(fp);
}

void annulerreservation(fileR *f,int id){
    fileR temp;
    initfile(&temp);

    bool trouve=false;

    while(!estvide(f)){
        reservation *r=f->front;
        f->front=f->front->suiv;

        if(f->front==NULL)
            f->rear=NULL;

        if(r->idR==id && !trouve){
            free(r);
            trouve=true;
        }
        else{
            r->suiv=NULL;

            if(estvide(&temp)){
                temp.front=r;
                temp.rear=r;
            }
            else{
                temp.rear->suiv=r;
                temp.rear=r;
            }
        }
    }

    *f=temp;

    if(trouve)
        printf("Reservation annulee avec succes\n");
    else
        printf("Reservation introuvable\n");
}
void afficherreservation(fileR* f){
    reservation*r=f->front;
    if (estvide(f)){
        printf("aucune reservation\n");
        return;
    }   
    while(r!=NULL){
        printf("idR: %d, idL: %d, idA: %d, date: %02d/%02d/%04d\n",r->idR, r->idL, r->idA,r->date.day, r->date.month, r->date.year);
        r=r->suiv;
    }
}
void libererfile(fileR*f){
    reservation*r=f->front;

    while(r!=NULL){
        reservation*temp=r;
        r=r->suiv;
        free(temp);
    }

    f->front=NULL;
    f->rear=NULL;
}