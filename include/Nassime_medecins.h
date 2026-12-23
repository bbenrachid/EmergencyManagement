#ifndef NASSIME_MEDECINS_H
#define NASSIME_MEDECINS_H

#include "hospital_types.h"

/* Préparer un médecin libre avec un ID positif et un nom valide. Renvoyer 0 sur échec. */
int initialiserMedecin(Medecin *medecin, int id, const char *nom);

/* Attribuer les ID de 1 à 10 dans l'ordre. Refuser un nom invalide ou un tableau plein. */
int ajouterMedecin(Hopital *hopital, const char *nom);

/* Afficher ID, nom, disponibilité, patient éventuel, heure de début et nombre de fins. */
void afficherMedecins(const Hopital *hopital);

/* Affecter à l'heure actuelle par ID médecin croissant sans interrompre les soins.
 * Renvoyer le nombre de nouvelles affectations. */
int affecterPatients(Hopital *hopital);

/* Enregistrer la fin, mettre à jour le compteur et l'horloge puis tenter une affectation.
 * Renvoyer 0 sans changement en cas de refus ou d'échec de l'enregistrement. */
int terminerConsultation(Hopital *hopital, int medecin_id, int heure);

/* Réévaluer seulement un patient en attente et conserver son arrivée.
 * Mettre à jour l'horloge et tenter une affectation. Renvoyer 0 sans changement sur échec. */
int modifierGravite(Hopital *hopital, int patient_id, int gravite, int heure);

#endif
