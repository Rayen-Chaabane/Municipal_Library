
#include <stdbool.h>
#ifndef COMMON_H
#define COMMON_H

typedef struct
{
    int day;
    int month;
    int year;
} Date;
bool datevalide(Date d);

typedef enum
{
    AVAILABLE, // 0
    BORROWED,  // 1
    RESERVED   // 2
} CopyStatus;

typedef enum
{
    ACTIVE,
    RETURNED,
} LoanStatus;

typedef enum
{
    WAITING,
    READY_FOR_COLLECTION,
    FULFILLED,
    CANCELLED,
    EXPIRED,
} ReservationStatus;



#endif