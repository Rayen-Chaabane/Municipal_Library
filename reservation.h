#ifndef "RESERVATION"
#define "RESERVATION"
typedef struct Reservation{
    int idR;
    int idL;
    int idA;
    char date[11];
    struct Reservation* next;
} reservation; 
typedef struct fileR{
    reservation*front;
    reservation*rear;
}

#endif 
