#include <stdio.h>
#include "historique.h"
#include<string.h>
#include <stdlib.h>
#include<stdbool.h>
void inithistorique(listeH* l){
    l->tete=NULL;
    l->queue=NULL;
}
bool estvideH(listeH*l){
    return(l->tete==NULL);
}
bool compdate(char de[],char dr[]){
    int j1,m1,a1;
    int j2,m2,a2;
    sscanf(de,"%2d/%2d/%4d",&j1,&m1,&a1);
    sscanf(dr,"%2d/%2d/%4d",&j2,&m2,&a2);
    if (a2>a1) return true;
    if(a2<a1) return false;
    if(m1<m2) return true;
    if (m1>m2) return false;
    return j2>j1;
}
bool datevalide_res(char* date){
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
void ajouterhistorique(listeH*l){
    historique*r=malloc(sizeof(historique));
    if (r == NULL) {
    printf("Erreur allocation memoire\n");
    return;
    }
    do{
        printf("donner le type de historique emprunt ou retour");
        scanf("%s",r->T);
    }while ((strcmp(r->T, "emprunt") != 0)&&(strcmp(r->T, "retour") != 0));
    printf("donne id livre");
    scanf("%d",&r->idL);
    printf("donne id adherent");
    scanf("%d",&r->idA);
    if (strcmp(r->T, "emprunt") == 0){
        printf("donne date de lemprunt");
        scanf("%s",r->dateemprunte);
        strcpy(r->dateretour, "");
    }
    else{
        do{
            printf("donne date de lemprunt");
            scanf("%10s",r->dateemprunte);
        }while(!datevalide_res(r->dateemprunte));
        do {
            printf("donne date de retour");
            scanf("%10s",r->dateretour);
        }while((!datevalide_res(r->dateretour)) || (!(compdate(r->dateemprunte,r->dateretour))));
    }
    r->suiv = NULL;
    if(estvideH(l)){
        l->tete=r;
        l->queue=r;
    }
    else{
        r->suiv=NULL;
        l->queue->suiv=r;
        l->queue=r;
    }
    printf("demande est bien ajoute");

}
void afficheH(listeH*l){
    historique*p=l->tete;
    while(p != NULL){
    printf("Livre : %d\n", p->idL);
    printf("Adherent : %d\n", p->idA);
    printf("Type : %s\n", p->T);
    printf("Date emprunt : %s\n", p->dateemprunte);
    printf("Date retour : %s\n", p->dateretour);
    p=p->suiv;
    }
}
int rechercherH(listeH*l,historique*h){
    int res;
    historique*p=l->tete;
    res=0;
    while ((p!=NULL) && (res!=1)){
        if (p->idL==h->idL && p->idA==h->idA && strcmp(p->T,h->T)==0 && strcmp(p->dateemprunte,h->dateemprunte)==0 && strcmp(p->dateretour,h->dateretour)==0){
            res=1;
        }
        else{
            p=p->suiv;
        }
    }
    return res;
}
void EnregistreH(listeH*l){
    FILE*fp=fopen("historique.txt","w");
    if (fp==NULL){
        printf("erreur d'ouverture du fichier\n");
        return;
    }
    historique*r=l->tete;
    while(r!=NULL){
        fprintf(fp,"%d %d %s %11s %11s\n",r->idL,r->idA,r->T,r->dateemprunte,r->dateretour);
        r=r->suiv;
    }
    fclose(fp);
}
void chargerH(listeH *l) {
    FILE *fp = fopen("historique.txt", "r");

    if (fp == NULL) {
        printf("Erreur d'ouverture du fichier\n");
        return;
    }
    inithistorique(l);
    while (1) {
        historique *r = malloc(sizeof(historique));
        if (r == NULL) {
            printf("Erreur allocation memoire\n");
            break;
        }
        if (fscanf(fp, "%d %d %19s %10s %10s",
                   &r->idL,
                   &r->idA,
                   r->T,
                   r->dateemprunte,
                   r->dateretour) != 5) {

            free(r);
            break;
        }
        r->suiv = NULL;
        if (estvideH(l)) {
            l->tete = r;
            l->queue = r;
        }
        else {
            l->queue->suiv = r;
            l->queue = r;
        }
    }

    fclose(fp);
    printf("Le fichier est charge avec succes\n");
}
void libereH(listeH*l){
    historique*r=l->tete;
    while(r!=NULL){
        historique*h=r;
        r=r->suiv;
        free(h);
    }
    l->tete=NULL;
    l->queue=NULL;
    printf("histprique est supprimé avec succeès");
}

