#ifndef RESERVATION_H
#define RESERVATION_H

typedef struct reservation
{
    int idR;
    int idL;
    int idA;
    char date[11];
    struct reservation *suiv;
} reservation;

typedef struct
{
    reservation *front;
    reservation *rear;
} fileR;

void initfile(fileR *f);
void ajouterreser(fileR *f);
void afficherreservation(fileR *f);
void enregistrerreservation(fileR *f);
void libererfile(fileR *f);
void chargerreservation(fileR *f);
void annulerreservation(fileR *f, int r);

#endif
