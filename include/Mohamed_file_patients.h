#ifndef MOHAMED_FILE_PATIENTS_H
#define MOHAMED_FILE_PATIENTS_H

#include "hospital_types.h"

/* Réservé au démarrage sur mémoire vierge. Les cinq files sont vides. */
void initialiserFiles(FilePrioritaire *files);

/* Patient détaché en attente, gravité 1 à 5. Ordre (arrivée, id), sans
 * allocation. 1 si inséré, 0 si invalide. */
int insererPatient(FilePrioritaire *files, Patient *patient);

/* Premier de G1 à G5, détaché sans libération ni changement d'état. NULL si
 * vide. */
Patient *extrairePrioritaire(FilePrioritaire *files);

/* Précondition : membre connu de sa file. Détache sans libérer, liens remis à
 * NULL. */
void retirerPatient(FilePrioritaire *files, Patient *patient);

/* Ordre de passage, identifiants et heures HH:MM. */
void afficherFiles(const FilePrioritaire *files);

/* 1 si ordre, états, liens, bornes et compteurs sont cohérents, 0 sinon. */
int verifierFiles(const FilePrioritaire *files);

/* Valide, alloue et attribue le prochain ID. Succès : heure et ID validés,
 * patient emprunté par l'appelant. NULL sans effet sinon. La console déclenche
 * ensuite l'affectation. */
Patient *enregistrerPatient(Hopital *hopital, const SaisiePatient *saisie);

/* Arrêt : vider les références des files et médecins. Libérer les patients de
 * l'étape 1 ou détruire l'index de l'étape 2. */
void detruirePatients(Hopital *hopital);

#endif
