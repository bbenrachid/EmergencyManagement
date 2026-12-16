#ifndef MARWA_SAISIE_H
#define MARWA_SAISIE_H

#include "hospital_types.h"

/* Input and conversion functions return 1 on success or 0 with the output
 * unchanged. Prompt again after invalid input and return 0 at EOF. Only the
 * console reads keyboard input. */

/* Initialize a fresh hospital with no patients or doctors, midnight on the
 * clock and 1 as the next ID. */
void initialiserHopital(Hopital *hopital);

/* Free patients and history even if startup input was interrupted. */
void fermerHopital(Hopital *hopital);

/* Run the menu until the user selects 0 or input ends. */
void gererMenu(Hopital *hopital);

/* Check the integer conversion and include both bounds. */
int lireEntier(const char *invite, int min, int max, int *valeur);

/* Read a nonblank name shorter than NOM_MAX bytes, without the newline. */
int lireNom(const char *invite, char nom[NOM_MAX]);

/* Convert strict HH:MM input to 0–1439 minutes. Return 0 for invalid format or
 * time. */
int convertirHeure(const char *texte, int *minutes);

/* Read a time at or after the minimum without changing the clock. */
int lireHeure(const char *invite, int minimum, int *minutes);

/* Read name, severity and arrival at or after the minimum. Do not allocate a
 * patient or assign an ID. */
int saisirPatient(int minimum, SaisiePatient *saisie);

/* Read the doctor's name at startup without creating a doctor. */
int saisirMedecin(char nom[NOM_MAX]);

#endif
