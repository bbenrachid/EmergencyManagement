#ifndef MOHAMED_RESEAU_H
#define MOHAMED_RESEAU_H

#include "hospital_types.h"

void initialiserReseau(Reseau *reseau);
Hopital *ajouterHopital(Reseau *reseau, const char *nom);
void afficherHopitaux(const Reseau *reseau);
Hopital *rechercherHopital(const Reseau *reseau, int id);

/* Exclure la source. À charge égale, choisir le plus petit ID. */
Hopital *hopitalMoinsCharge(const Reseau *reseau, const Hopital *source);

/* Renvoyer la destination, ou NULL sans modifier les files en cas de refus. */
Hopital *transfererPatient(Hopital *source, int patient_id);
void detruireReseau(Reseau *reseau);

#endif
