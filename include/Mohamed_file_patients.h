#ifndef MOHAMED_FILE_PATIENTS_H
#define MOHAMED_FILE_PATIENTS_H

#include "hospital_types.h"

/* At startup, initialize all five queues in fresh storage. */
void initialiserFiles(FilePrioritaire *files);

/* Insert a detached waiting patient of severity 1–5 in (arrival, ID) order
 * without allocating memory. Return 1 on success or 0 for invalid input. */
int insererPatient(FilePrioritaire *files, Patient *patient);

/* Detach the first patient in G1–G5 priority order without freeing it or
 * changing its state. Return NULL if empty. */
Patient *extrairePrioritaire(FilePrioritaire *files);

/* The patient must belong to this queue. Detach without freeing and reset both
 * links to NULL. */
void retirerPatient(FilePrioritaire *files, Patient *patient);

/* Display patients in priority order with IDs and HH:MM times. */
void afficherFiles(const FilePrioritaire *files);

/* Return 1 if order, states, links, endpoints and counts agree, otherwise 0. */
int verifierFiles(const FilePrioritaire *files);

/* Validate input, allocate the record and assign the next ID. On success,
 * commit the time and ID and return a borrowed pointer. The console then
 * triggers assignment. Return NULL without changes on failure. */
Patient *enregistrerPatient(Hopital *hopital, const SaisiePatient *saisie);

/* At shutdown, clear queue and doctor references. Free patients in stage 1 or
 * destroy the index in stage 2. */
void detruirePatients(Hopital *hopital);

#endif
