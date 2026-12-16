#ifndef MARWA_SAISIE_H
#define MARWA_SAISIE_H

#include "hospital_types.h"

/* Saisies et conversion : 1 succès, 0 sans modifier la sortie. Relancer la saisie
 * invalide, retourner 0 en fin de flux. Seule la console lit le clavier. */

/* Sur mémoire vierge, préparer un hôpital vide à minuit, prochain ID 1. */
void initialiserHopital(Hopital *hopital);

/* Libérer patients et historique, même après interruption de la saisie initiale. */
void fermerHopital(Hopital *hopital);

/* Piloter le menu jusqu'à 0 ou fin de saisie. */
void gererMenu(Hopital *hopital);

/* Bornes incluses, conversion entière contrôlée. */
int lireEntier(const char *invite, int min, int max, int *valeur);

/* Nom non blanc de moins de NOM_MAX octets, sans fin de ligne. */
int lireNom(const char *invite, char nom[NOM_MAX]);

/* Conversion stricte HH:MM vers 0 à 1439. 0 si format ou heure invalide. */
int convertirHeure(const char *texte, int *minutes);

/* Proposer une heure au moins égale au minimum, sans modifier l'horloge. */
int lireHeure(const char *invite, int minimum, int *minutes);

/* Nom, gravité et arrivée à partir du minimum, sans ID ni allocation. */
int saisirPatient(int minimum, SaisiePatient *saisie);

/* Saisir le nom au démarrage, sans créer le médecin. */
int saisirMedecin(char nom[NOM_MAX]);

#endif
