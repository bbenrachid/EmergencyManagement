#ifndef MARWA_SAISIE_H
#define MARWA_SAISIE_H

#include "hospital_types.h"

/* Nassime — Démarrage, fermeture et menu dans Nassime_main.c.
 * Initialiser un hôpital vide à minuit avec 1 comme prochain identifiant. */
void initialiserHopital(Hopital *hopital);

/* Libérer patients et historique même après une interruption au démarrage. */
void fermerHopital(Hopital *hopital);

/* Gérer le menu jusqu’au choix 0 ou à la fin du flux. */
void gererMenu(Hopital *hopital);

/* Marwa — Saisie et validation. Renvoyer 1 en cas de succès, sinon 0 sans
 * modifier la sortie. Redemander après une erreur et renvoyer 0 en fin de flux.
 * Seule la console lit le clavier. Vérifier la conversion et les bornes incluses. */
int lireEntier(const char *invite, int min, int max, int *valeur);

/* Lire un nom non blanc de moins de NOM_MAX octets sans saut de ligne. */
int lireNom(const char *invite, char nom[NOM_MAX]);

/* Convertir HH:MM en 0 à 1439 minutes. Refuser tout format ou horaire invalide. */
int convertirHeure(const char *texte, int *minutes);

/* Lire une heure au moins égale au minimum sans modifier l’horloge. */
int lireHeure(const char *invite, int minimum, int *minutes);

/* Lire nom, gravité et heure d’arrivée à partir du minimum, sans allocation ni attribution d’ID. */
int saisirPatient(int minimum, SaisiePatient *saisie);

/* Lire le nom du médecin au démarrage sans créer de médecin. */
int saisirMedecin(char nom[NOM_MAX]);

#endif
