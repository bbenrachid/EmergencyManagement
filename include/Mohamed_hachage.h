#ifndef MOHAMED_HACHAGE_H
#define MOHAMED_HACHAGE_H

#include "hospital_types.h"

/* Initialize a fresh table with 101 empty buckets. */
void initialiserIndex(TableHachage *index);

/* Return 1 to transfer ownership to the table. On invalid ID, duplicate or
 * allocation failure, return 0 without changes or ownership transfer. */
int ajouterIndex(TableHachage *index, Patient *patient);

/* Look up a positive ID in any patient state. Return a borrowed pointer or
 * NULL if absent. */
Patient *rechercherPatient(const TableHachage *index, int id);

/* After clearing external references, free patients and chain nodes and leave
 * the table empty. */
void detruireIndex(TableHachage *index);

#endif
