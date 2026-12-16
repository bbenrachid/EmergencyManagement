#ifndef FILE_PATIENTS_H
#define FILE_PATIENTS_H
#include "hospital_types.h"

typedef struct CellulePatient {
    Patient patient;
    struct CellulePatient *suivant;
} CellulePatient;

typedef struct {
    CellulePatient *tete;
    int taille;
} FilePatients;

void initialiserFile(FilePatients *file);
/* 1 success, 0 invalid patient or allocation failure. */
int insererPatientPrioritaire(FilePatients *file, Patient patient);
/* 1 success, 0 empty or invalid arguments. Output untouched on failure. */
int defilerPatient(FilePatients *file, Patient *patient);
void afficherFilePatients(const FilePatients *file);
void detruireFilePatients(FilePatients *file);
#endif
