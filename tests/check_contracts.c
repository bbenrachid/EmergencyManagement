#include "hospital_types.h"
#include "Mohamed_file_patients.h"
#include "Mohamed_reseau.h"
#include "Nassime_medecins.h"
#include "Marwa_saisie.h"
#include "Marwa_historique.h"

_Static_assert(NOM_MAX == 50 && NB_GRAVITES == 5 && MAX_MEDECINS == 10, "Dimensions communes");
_Static_assert(EN_ATTENTE == 0 && EN_CONSULTATION == 1 && TERMINE == 2, "Indices des états");
/* Le compilateur signale tout désaccord avec les prototypes des en-têtes. */

void initialiserFiles(FilePrioritaire *);
int insererPatient(FilePrioritaire *, Patient *);
Patient *extrairePrioritaire(FilePrioritaire *);
void retirerPatient(FilePrioritaire *, Patient *);
void afficherFiles(const FilePrioritaire *);
int verifierFiles(const FilePrioritaire *);
Patient *enregistrerPatient(Hopital *, const SaisiePatient *);
void detruirePatients(Hopital *);

Patient *rechercherEnAttente(const FilePrioritaire *, int);
int rechercherPatient(const Hopital *, int, Patient *);
void initialiserReseau(Reseau *);
Hopital *ajouterHopital(Reseau *, const char *);
void afficherHopitaux(const Reseau *);
Hopital *rechercherHopital(const Reseau *, int);
Hopital *hopitalMoinsCharge(const Reseau *, const Hopital *);
Hopital *transfererPatient(Hopital *, int);
void detruireReseau(Reseau *);

int initialiserMedecin(Medecin *, int, const char *);
int ajouterMedecin(Hopital *, const char *);
void afficherMedecins(const Hopital *);
int affecterPatients(Hopital *);
int terminerConsultation(Hopital *, int, int);
int modifierGravite(Hopital *, int, int, int);

int lireEntier(const char *, int, int, int *);
int lireNom(const char *, char [NOM_MAX]);
int convertirHeure(const char *, int *);
int lireHeure(const char *, int, int *);
int saisirPatient(int, SaisiePatient *);
int saisirMedecin(char [NOM_MAX]);

int ajouterConsultation(Consultation **, const Consultation *);
void afficherHistorique(const Consultation *);
Statistiques calculerStatistiques(const Hopital *);
void afficherStatistiques(const Statistiques *);
int exporterCSV(const Consultation *, const char *);
void detruireHistorique(Consultation **);
