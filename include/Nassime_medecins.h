#ifndef NASSIME_MEDECINS_H
#define NASSIME_MEDECINS_H

#include "hospital_types.h"

/* ID positif et nom valide donnent un médecin libre sans consultation. 1 succès,
 * 0 refus. */
int initialiserMedecin(Medecin *medecin, int id, const char *nom);

/* Au démarrage, attribuer les ID 1 à 10 dans l'ordre. 1 succès, 0 si nom
 * invalide ou tableau plein. */
int ajouterMedecin(Hopital *hopital, const char *nom);

/* Afficher ID, nom, disponibilité, patient éventuel, début HH:MM et compteur. */
void afficherMedecins(const Hopital *hopital);

/* À l'heure courante, par ID croissant, sans préemption. Renvoie le nombre de
 * nouvelles affectations. */
int affecterPatients(Hopital *hopital);

/* 1 si fin validée, compteur et heure mis à jour puis réaffectation. 0 sans
 * effet si refus ou échec d'historisation. */
int terminerConsultation(Hopital *hopital, int medecin_id, int heure);

/* Étape 2, seulement en attente. 1 après reclassement à arrivée inchangée, mise
 * à l'heure et affectation. 0 sans effet sinon. */
int modifierGravite(Hopital *hopital, int patient_id, int gravite, int heure);

#endif
