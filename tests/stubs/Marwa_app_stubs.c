#include <stdio.h>
#include "Mohamed_file_patients.h"
#include "Nassime_medecins.h"

/* Console de test uniquement, étape 1. Un médecin fictif, aucune inscription réelle. */
void initialiserFiles(FilePrioritaire *files)
{
    *files = (FilePrioritaire){0};
    puts("[TEST] Files vides");
}

int ajouterMedecin(Hopital *h, const char *nom)
{
    (void)nom;
    puts("[TEST] Un seul médecin fictif");
    if (h->nb_medecins) return 0;
    h->medecins[0] = (Medecin){.id = 1, .nom = "Test", .disponible = 1};
    h->nb_medecins = 1;
    return 1;
}

Patient *enregistrerPatient(Hopital *h, const SaisiePatient *s)
{
    (void)h;
    (void)s;
    puts("[TEST] Inscription refusée");
    return NULL;
}

void afficherFiles(const FilePrioritaire *files)
{
    (void)files;
    puts("[TEST] Aucun patient");
}

void afficherMedecins(const Hopital *h)
{
    (void)h;
    puts("[TEST] Médecin fictif");
}

int affecterPatients(Hopital *h)
{
    (void)h;
    puts("[TEST] Aucune affectation");
    return 0;
}

int terminerConsultation(Hopital *h, int id, int heure)
{
    (void)h;
    (void)id;
    (void)heure;
    puts("[TEST] Fin refusée");
    return 0;
}

void detruirePatients(Hopital *h)
{
    (void)h;
    puts("[TEST] Sortie sans patient");
}
