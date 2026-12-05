#ifndef RESERVATION_H
#define RESERVATION_H

#include "common.h"
#include <stdbool.h>

typedef struct reservation {
    int idR;
    int idL;
    int idA;
    Date date;
    struct reservation *suiv;
} reservation;

typedef struct fileR {
    reservation *front;
    reservation *rear;
} fileR;
void initfile(fileR *f);
bool estvide(fileR *f);
bool rechercherreservation(fileR *f, int r);
void ajouterreser(fileR *f);
void afficherreservation(fileR *f);
void traiterreservation(fileR *f);
void annulerreservation(fileR *f, int r);
void enregistrerreservation(fileR *f);
void chargerreservation(fileR *f);
void libererfile(fileR *f);
#endif
