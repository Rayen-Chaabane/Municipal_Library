#include<stdio.h>
#include"reservation.h"
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include "common.h"
void initfile(fileR* f){
    f->front=NULL;
    f->rear=NULL;
}
bool estvide(fileR*f){
    return (f->front==NULL);
}
void ajouterreser(fileR*f){
    reservation*r=malloc(sizeof(reservation));
    if (r==NULL){
        printf("erreur d'allocation de memoire\n");
        return;
    }
    printf("donner id");
    scanf("%d",&r->idR);
    printf("donner id livre")  ; 
    scanf("%d",&r->idL);
    printf("donner id auteur");
    scanf("%d",&r->idA);
    printf("Donner le jour : ");
    scanf("%d", &r->date.day);

    printf("Donner le mois : ");
    scanf("%d", &r->date.month);

    printf("Donner l'annee : ");
    scanf("%d", &r->date.year);
    r->suiv=NULL;
    if (estvide(f)){
        f->front=r;
        f->rear=r;
    }
    else{
        f->rear->suiv=r;
        f->rear=r;
    }
    printf("reservation ajouter avec succes");
}
void afficherreservation(fileR* f){
    reservation*r=f->front;
    while(r!=NULL){
        printf("idR: %d, idL: %d, idA: %d, date: %02d/%02d/%04d\n",r->idR, r->idL, r->idA,r->date.day, r->date.month, r->date.year);
        r=r->suiv;
    }
}
void traiterreservation(fileR*f){
    if (estvide(f)){
        printf("aucune reservation a traiter\n");
    }
    else{
        reservation*r=f->front;
        f->front=f->front->suiv;
        free(r);
        printf("reservation traitée avec succès\n");
        if (f->front == NULL) {
            f->rear = NULL;
        }
    }    
}
void enregistrerreservation(fileR*f){
    FILE*fp=fopen("reservation.txt","w");
    if (fp==NULL){
        printf("erreur d'ouverture du fichier\n");
        return;
    }
    reservation*r=f->front;
    while(r!=NULL){
        fprintf(fp,"%d %d %d %02d/%02d/%04d\n",r->idR,r->idL,r->idA,r->date.day,r->date.month,r->date.year);
        r=r->suiv;
    }
    fclose(fp);
}
void chargerreservation(fileR *f)
{
    FILE *fp = fopen("reservation.txt", "r");

    if (fp == NULL) {
        printf("Erreur d'ouverture du fichier\n");
        return;
    }

    while (true)
    {
        reservation *r = malloc(sizeof(reservation));

        if (r == NULL) {
            printf("Erreur d'allocation mémoire\n");
            fclose(fp);
            return;
        }

        if (fscanf(fp, "%d %d %d %d %d %d",
                   &r->idR, &r->idL, &r->idA,
                   &r->date.day, &r->date.month,
                   &r->date.year) != 6)
        {
            free(r);
            break;
        }

        r->suiv = NULL;

        if (estvide(f)) {
            f->front = r;
            f->rear = r;
        }
        else {
            f->rear->suiv = r;
            f->rear = r;
        }
    }

    fclose(fp);
}
bool rechercherreservation(fileR*f,int r){
    reservation*v=f->front;
    while(v!=NULL){
        if (v->idR==r){
            return true;
        }
        v=v->suiv;
    }
    return false;  
}
void annulerreservation(fileR *f, int id)
{
    fileR temp;
    initfile(&temp);

    bool trouve = false;

    while (!estvide(f))
    {
        reservation *r = f->front;
        f->front = f->front->suiv;

        if (f->front == NULL)
            f->rear = NULL;

        if (r->idR == id && !trouve)
        {
            free(r);
            trouve = true;
        }
        else
        {
            r->suiv = NULL;

            if (estvide(&temp))
            {
                temp.front = r;
                temp.rear = r;
            }
            else
            {
                temp.rear->suiv = r;
                temp.rear = r;
            }
        }
    }
    *f = temp;
    if (trouve)
        printf("Reservation annulee avec succes\n");
    else
        printf("Reservation introuvable\n");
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
