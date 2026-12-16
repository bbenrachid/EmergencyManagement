#ifndef MARWA_HISTORIQUE_H
#define MARWA_HISTORIQUE_H

#include "hospital_types.h"

/* Copy the consultation values into a new head node. Keep no patient pointer.
 * Return 1 on success or 0 without changes if allocation fails. */
int ajouterConsultation(Consultation **historique, const Consultation *fiche);

/* Display newest first, with times in HH:MM format. */
void afficherHistorique(const Consultation *historique);

/* Count indexed patients by state and completed consultations by doctor and
 * severity. Use zero for all time measures when history is empty. */
Statistiques calculerStatistiques(const Hopital *hopital);

/* Display counts and durations in minutes. */
void afficherStatistiques(const Statistiques *stats);

/* Overwrite the file with a header and rows in list order. Return 1 on success
 * or 0 if opening, writing or closing fails. */
int exporterCSV(const Consultation *historique, const char *chemin);

/* Free the records and set the head to NULL. */
void detruireHistorique(Consultation **historique);

#endif
