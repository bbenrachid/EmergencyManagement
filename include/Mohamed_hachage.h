#ifndef MOHAMED_HACHAGE_H
#define MOHAMED_HACHAGE_H

#include "hospital_types.h"

/* Table vierge, 101 cases vides après initialisation. */
void initialiserIndex(TableHachage *index);

/* 1 transfère la propriété du patient à la table. 0 sur ID invalide, doublon ou
 * échec mémoire, sans transfert ni modification. */
int ajouterIndex(TableHachage *index, Patient *patient);

/* ID positif, résultat emprunté dans tout état ou NULL si absent. */
Patient *rechercherPatient(const TableHachage *index, int id);

/* Après détachement des références, libérer patients et cellules puis laisser la
 * table vide. */
void detruireIndex(TableHachage *index);

#endif
