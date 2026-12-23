#ifndef MARWA_HISTORIQUE_H
#define MARWA_HISTORIQUE_H

#include "hospital_types.h"

/* Copier la consultation en tête, sans conserver de pointeur vers le patient.
 * Renvoyer 0 sans modifier la liste si l'allocation échoue. */
int ajouterConsultation(Consultation **historique, const Consultation *fiche);

/* Afficher les fiches de la plus récente à la plus ancienne, en HH:MM. */
void afficherHistorique(const Consultation *historique);

/* Compter les patients par état et les consultations terminées par médecin
 * et par gravité. Sans fiche, laisser les mesures de temps à zéro. */
Statistiques calculerStatistiques(const Hopital *hopital);

/* Afficher les effectifs et les durées en minutes. */
void afficherStatistiques(const Statistiques *stats);

/* Remplacer le fichier par l'en-tête et les lignes dans l'ordre de la liste.
 * Renvoyer 0 en cas d'erreur d'ouverture, d'écriture ou de fermeture. */
int exporterCSV(const Consultation *historique, const char *chemin);

/* Libérer les fiches et remettre la tête à NULL. */
void detruireHistorique(Consultation **historique);

#endif
