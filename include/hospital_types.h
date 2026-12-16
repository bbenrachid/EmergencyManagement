#ifndef HOSPITAL_TYPES_H
#define HOSPITAL_TYPES_H

#define NOM_MAX 50
#define MAX_MEDECINS 10

typedef struct {
    int id;                  /* Unique positive ID, registration order */
    char nom[NOM_MAX];
    int gravite;             /* 1 (highest priority) to 5 */
    int heure_arrivee;       /* 0..1439, minutes since midnight */
} Patient;

typedef struct {
    int id;
    char nom[NOM_MAX];
    int disponible;          /* 1 available, 0 occupied */
    Patient patient_en_cours; /* Invalid when available; ID -1 */
} Medecin;

#endif
