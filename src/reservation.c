#include<stdio.h>
#include "reservation.h"
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
void initfile(fileR* f){
    f->front=NULL;
    f->rear=NULL;
}
bool estvide(fileR*f){
    return (f->front==NULL);
}
bool datevalide(char* date){
    int jour, mois, annee;
    if (sscanf(date, "%d/%d/%d", &jour, &mois, &annee) != 3){
        return false;
    }
    if (annee < 1900 || annee > 2100){
        return false;
    }
    if (mois < 1 || mois > 12){
        return false;
    }
    if (jour < 1 || jour > 31){
        return false;
    }
    if ((mois == 4 || mois == 6 || mois == 9 || mois == 11) && jour > 30){
        return false;
    }
    if (mois == 2){
        if (( jour > 29) || ( jour > 28)){
            return false;
        }
    }
    return true;
}
void ajouterreser(fileR*f){
    reservation*r=malloc(sizeof(reservation));
    printf("donner id");
    scanf("%d",&r->idR);
    printf("donner id livre")  ; 
    scanf("%d",&r->idL);
    printf("donner id auteur");
    scanf("%d",&r->idA);
    do{
        printf("donner date de reservation (jj/mm/aaaa): ");
        scanf("%11s",r->date);
    }while(datevalide(r->date)==false);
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
void affichereservation(fileR* f){
    reservation*r=f->front;
    while(r!=NULL){
        printf("idR: %d, idL: %d, idA: %d\n", r->idR, r->idL, r->idA);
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
    }    
}
void enregistrerreservation(fileR*f){
    FILE*fp=fopen("reservation.txt","w");
    if (fp==NULL){
        printf("erreur d'ouverture du fichier\n");
    }
    reservation*r=f->front;
    while(r!=NULL){
        fprintf(fp,"%d %d %d %11s\n",r->idR,r->idL,r->idA,r->date);
        r=r->suiv;
    }
    fclose(fp);
}
void chargerreservation(fileR*f){
    FILE*fp=fopen("reservation.txt","r");
    if (fp==NULL){
        printf("erreur d'ouverture du fichier\n");
        return;
    }
    while(true){
        reservation*r=malloc(sizeof(reservation));
        if (fscanf(fp,"%d %d %d %s",&r->idR,&r->idL,&r->idA,r->date)!=4){
            free(r);
            break;
        }
        fscanf(fp,"%d %d %d %s",&r->idR,&r->idL,&r->idA,r->date);
        r->suiv=NULL;
        if (estvide(f)){
            f->front=r;
            f->rear=r;
        }
        else{
            f->rear->suiv=r;
            f->rear=r;
        }
    }
}
void afficherreservation(fileR*f){
    reservation*r=f->front;
    while(r!=NULL){
        printf("idR: %d, idL: %d, idA: %d, date: %11s\n", r->idR, r->idL, r->idA, r->date);
        r=r->suiv;
    }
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
void annulerreservation(fileR*f,int r){
    reservation*v=f->front;
    while(v!=NULL){
        if (v->idR==r){
            if (v==f->front){
                f->front=f->front->suiv;
                free(v);
            }
            else{
                reservation*prev=f->front;
                while(prev->suiv!=v){
                    prev=prev->suiv;
                }
                prev->suiv=v->suiv;
                free(v);

            }
        }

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
