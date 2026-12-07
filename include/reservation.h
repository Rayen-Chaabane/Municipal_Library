
#ifndef RESERVATION_H
#define RESERVATION_H

#include "common.h"
#include "book.h"
#include "member.h"

typedef struct reservation
{
    int idR;
    int idL;
    int idA;
    Date date;
    struct reservation *suiv;
} reservation;

typedef struct fileR
{
    reservation *front;
    reservation *rear;
} fileR;

void initfile(fileR *f);
bool estvide(fileR *f);
void ajouterreser(fileR *f, listb *livres, listm *membres);
void afficherreservation(fileR *f);
void traiterreservation(fileR *f);
void enregistrerreservation(fileR *f);
void chargerreservation(fileR *f);
void annulerreservation(fileR *f, int id);
void libererfile(fileR *f);
reservation *rechercherreservation(fileR *f, int id);

#endif
