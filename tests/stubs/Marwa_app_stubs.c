#include <stdio.h>
#include "Mohamed_file_patients.h"
#include "Nassime_medecins.h"

/* TEST ONLY: deliberately fake behavior to exercise menu wiring.
 * No real patient queue or doctor assignment is implemented. */
void initialiserFile(FilePatients *file)
{ *file = (FilePatients){0}; puts("[STUB] initialiserFile"); }
int insererPatientPrioritaire(FilePatients *file, Patient patient)
{ (void)file; printf("[STUB] insererPatientPrioritaire: %d\n", patient.id); return 1; }
int defilerPatient(FilePatients *file, Patient *patient)
{ (void)file; (void)patient; puts("[STUB] defilerPatient"); return 0; }
void afficherFilePatients(const FilePatients *file)
{ (void)file; puts("[STUB] afficherFilePatients"); }
void detruireFilePatients(FilePatients *file)
{ *file = (FilePatients){0}; puts("[STUB] detruireFilePatients"); }
void initialiserMedecin(Medecin *medecin, int id, const char *nom)
{ *medecin = (Medecin){0}; medecin->id = id; medecin->disponible = 1;
  medecin->patient_en_cours.id = -1;
  snprintf(medecin->nom, sizeof medecin->nom, "%s", nom);
  puts("[STUB] initialiserMedecin"); }
int affecterPatients(FilePatients *file, Medecin medecins[], int nbMedecins)
{ (void)file; (void)medecins; (void)nbMedecins; puts("[STUB] affecterPatients"); return 0; }
int terminerConsultation(Medecin medecins[], int nbMedecins, int idMedecin)
{ (void)medecins; (void)nbMedecins; printf("[STUB] terminerConsultation: %d\n", idMedecin); return 1; }
void afficherMedecins(const Medecin medecins[], int nbMedecins)
{ (void)medecins; (void)nbMedecins; puts("[STUB] afficherMedecins"); }
