#ifndef NASSIME_MEDECINS_H
#define NASSIME_MEDECINS_H

#include "hospital_types.h"

/* Initialize an available doctor with a positive ID and valid name. Return 1
 * on success or 0 on rejection. */
int initialiserMedecin(Medecin *medecin, int id, const char *nom);

/* Assign IDs 1–10 in order at startup. Return 1 on success or 0 if the name is
 * invalid or the array is full. */
int ajouterMedecin(Hopital *hopital, const char *nom);

/* Display ID, name, availability, current patient if any, HH:MM start time and
 * completed count. */
void afficherMedecins(const Hopital *hopital);

/* Assign at the current time in ascending doctor ID order without interrupting
 * consultations. Return the number of new assignments. */
int affecterPatients(Hopital *hopital);

/* Return 1 after recording completion, updating the count and clock and
 * attempting reassignment. Return 0 without changes on rejection or history
 * failure. */
int terminerConsultation(Hopital *hopital, int medecin_id, int heure);

/* Stage 2, waiting patients only. Preserve arrival time when changing
 * priority, update the clock and attempt assignment. Return 1 on success or 0
 * without changes on failure. */
int modifierGravite(Hopital *hopital, int patient_id, int gravite, int heure);

#endif
