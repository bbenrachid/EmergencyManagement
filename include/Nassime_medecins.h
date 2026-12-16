#ifndef MEDECINS_H
#define MEDECINS_H
#include "Mohamed_file_patients.h"

void initialiserMedecin(Medecin *medecin, int id, const char *nom);
/* Return number assigned. Only remove a patient for an available doctor. */
int affecterPatients(FilePatients *file, Medecin medecins[], int nbMedecins);
/* 1 success, 0 unknown ID or already available. */
int terminerConsultation(Medecin medecins[], int nbMedecins, int idMedecin);
void afficherMedecins(const Medecin medecins[], int nbMedecins);
#endif
