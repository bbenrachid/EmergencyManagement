#ifndef SAISIE_H
#define SAISIE_H
#include "hospital_types.h"

/* Marwa owns these helpers. 1 success, 0 EOF/cancel.
 * Invalid input is rejected and prompted again. Use fgets consistently.
 * The caller supplies valid output pointers and a valid inclusive range. */
int lireEntier(const char *invite, int min, int max, int *valeur);
int lireNom(const char *invite, char nom[NOM_MAX]);
int lireHeure(const char *invite, int *minutes);
/* Read name, severity and time; use the caller-provided unique ID. */
int saisirPatient(int id, Patient *patient);
#endif
