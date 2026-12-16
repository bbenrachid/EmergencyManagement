#include "hospital_types.h"
#include "Mohamed_file_patients.h"
#include "Mohamed_hachage.h"
#include "Nassime_medecins.h"
#include "Marwa_saisie.h"
#include "Marwa_historique.h"

_Static_assert(NOM_MAX == 50 && NB_GRAVITES == 5 && MAX_MEDECINS == 10 &&
               TAILLE_HACHAGE == 101, "Dimensions communes");
_Static_assert(EN_ATTENTE == 0 && EN_CONSULTATION == 1 && TERMINE == 2, "Indices des états");
#define SIGNATURE(f, type) _Static_assert(_Generic(&(f), type: 1, default: 0), #f)

SIGNATURE(initialiserFiles, void (*)(FilePrioritaire *));
SIGNATURE(insererPatient, int (*)(FilePrioritaire *, Patient *));
SIGNATURE(extrairePrioritaire, Patient *(*)(FilePrioritaire *));
SIGNATURE(retirerPatient, void (*)(FilePrioritaire *, Patient *));
SIGNATURE(afficherFiles, void (*)(const FilePrioritaire *));
SIGNATURE(verifierFiles, int (*)(const FilePrioritaire *));
SIGNATURE(enregistrerPatient, Patient *(*)(Hopital *, const SaisiePatient *));
SIGNATURE(detruirePatients, void (*)(Hopital *));

SIGNATURE(initialiserIndex, void (*)(TableHachage *));
SIGNATURE(ajouterIndex, int (*)(TableHachage *, Patient *));
SIGNATURE(rechercherPatient, Patient *(*)(const TableHachage *, int));
SIGNATURE(detruireIndex, void (*)(TableHachage *));

SIGNATURE(initialiserMedecin, int (*)(Medecin *, int, const char *));
SIGNATURE(ajouterMedecin, int (*)(Hopital *, const char *));
SIGNATURE(afficherMedecins, void (*)(const Hopital *));
SIGNATURE(affecterPatients, int (*)(Hopital *));
SIGNATURE(terminerConsultation, int (*)(Hopital *, int, int));
SIGNATURE(modifierGravite, int (*)(Hopital *, int, int, int));

SIGNATURE(initialiserHopital, void (*)(Hopital *));
SIGNATURE(fermerHopital, void (*)(Hopital *));
SIGNATURE(gererMenu, void (*)(Hopital *));
SIGNATURE(lireEntier, int (*)(const char *, int, int, int *));
SIGNATURE(lireNom, int (*)(const char *, char *));
SIGNATURE(convertirHeure, int (*)(const char *, int *));
SIGNATURE(lireHeure, int (*)(const char *, int, int *));
SIGNATURE(saisirPatient, int (*)(int, SaisiePatient *));
SIGNATURE(saisirMedecin, int (*)(char *));

SIGNATURE(ajouterConsultation, int (*)(Consultation **, const Consultation *));
SIGNATURE(afficherHistorique, void (*)(const Consultation *));
SIGNATURE(calculerStatistiques, Statistiques (*)(const Hopital *));
SIGNATURE(afficherStatistiques, void (*)(const Statistiques *));
SIGNATURE(exporterCSV, int (*)(const Consultation *, const char *));
SIGNATURE(detruireHistorique, void (*)(Consultation **));
