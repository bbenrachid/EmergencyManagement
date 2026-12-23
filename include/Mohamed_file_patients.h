#ifndef MOHAMED_FILE_PATIENTS_H
#define MOHAMED_FILE_PATIENTS_H

#include "hospital_types.h"

/* Initialiser les cinq files vides. */
void initialiserFiles(FilePrioritaire *files);

/* Insérer un patient détaché en attente, de G1 à G5, par heure puis par ID.
 * Aucune allocation. Renvoyer 0 en cas de refus. */
int insererPatient(FilePrioritaire *files, Patient *patient);

/* Détacher le premier patient de G1 à G5 sans le libérer ni changer son état.
 * Renvoyer NULL si toutes les files sont vides. */
Patient *extrairePrioritaire(FilePrioritaire *files);

/* Le patient doit appartenir à cette file. Le détacher sans le libérer
 * et remettre ses deux liens à NULL. */
void retirerPatient(FilePrioritaire *files, Patient *patient);

/* Afficher les patients dans l'ordre de passage avec ID et heure HH:MM. */
void afficherFiles(const FilePrioritaire *files);

/* Vérifier l'ordre, les états, les liens, les extrémités et les compteurs. */
int verifierFiles(const FilePrioritaire *files);

/* Valider, allouer et inscrire avant de mettre à jour l'heure et l'ID du réseau.
 * La console déclenche ensuite l'affectation. Renvoyer NULL sans changement sur échec. */
Patient *enregistrerPatient(Hopital *hopital, const SaisiePatient *saisie);

/* Adresse du patient dans les files, ou NULL si absent. */
Patient *rechercherEnAttente(const FilePrioritaire *files, int id);

/* Copier les informations du patient trouvé, même après sa sortie. */
int rechercherPatient(const Hopital *hopital, int id, Patient *resultat);

/* Libérer les patients des files et des médecins. */
void detruirePatients(Hopital *hopital);

#endif
