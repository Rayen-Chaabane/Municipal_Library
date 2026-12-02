#ifndef RESERVATION_H
#define RESERVATION_H
typedef struct Reservation{
    int idR;
    int idL;
    int idA;
    char date[11];
    struct Reservation* next;
} reservation; 
typedef struct Rfile{
    reservation*front;
    reservation*rear;
}Rfile;

#endif 
