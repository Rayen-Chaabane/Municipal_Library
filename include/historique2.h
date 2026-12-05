#ifndef HISTORIQUE2
#define HISTORIQUE2
#include "common.h"
#include "loan.h"
typedef struct Historique2
{
    int idH;
    int loan_id;
    int copy_id;
    int member_id;
    Date date;
    TypeHistorique type;
    struct Historique2* suiv;
} Historique2;
typedef struct fileH2
{
    Historique2* front;
    Historique2* rear;
} fileH2;
typedef enum {
    EMPRUNT,
    RETOUR
} TypeHistorique;
#endif