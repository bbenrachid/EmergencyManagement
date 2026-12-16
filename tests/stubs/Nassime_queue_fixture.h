#ifndef NASSIME_QUEUE_FIXTURE_H
#define NASSIME_QUEUE_FIXTURE_H

#include "hospital_types.h"

/* Tests only. Responses are already ordered. No real list is used. */
typedef struct {
    Patient *ordre[2];
    int position;
    Patient *connu;
    Patient *insere;
    int ancienne_gravite;
    int historique_accepte;
    int appels;
    Consultation copie;
} Scenario;

extern Scenario scenario;
#endif
