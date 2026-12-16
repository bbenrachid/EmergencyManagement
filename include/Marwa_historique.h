#ifndef MARWA_HISTORIQUE_H
#define MARWA_HISTORIQUE_H

#include "hospital_types.h"

/* Copier les valeurs de la consultation en tête, sans emprunter de patient. 1
 * succès, 0 sans effet si allocation impossible. */
int ajouterConsultation(Consultation **historique, const Consultation *fiche);

/* De la plus récente à la plus ancienne, heures HH:MM. */
void afficherHistorique(const Consultation *historique);

/* Compter tous les patients indexés par état et les consultations terminées par
 * médecin et gravité. Mesures nulles si historique vide. */
Statistiques calculerStatistiques(const Hopital *hopital);

/* Afficher effectifs et durées en minutes. */
void afficherStatistiques(const Statistiques *stats);

/* Écraser le fichier indiqué avec en-tête et lignes dans l'ordre de la liste. 1
 * succès, 0 sur erreur d'ouverture, écriture ou fermeture. */
int exporterCSV(const Consultation *historique, const char *chemin);

/* Libérer les fiches et mettre la tête à NULL. */
void detruireHistorique(Consultation **historique);

#endif
