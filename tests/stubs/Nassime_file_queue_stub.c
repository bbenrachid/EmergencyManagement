#include <assert.h>
#include <stddef.h>
#include "Nassime_queue_fixture.h"
#include "Mohamed_file_patients.h"
#if ETAPE == 2
#include "Mohamed_hachage.h"
#include "Marwa_historique.h"
#endif

/* Tests de Nassime uniquement. Réponses imposées par le scénario. */
Scenario scenario;

Patient *extrairePrioritaire(FilePrioritaire *files)
{
    if (!files->total) return NULL;
    assert(scenario.position < 2 && scenario.ordre[scenario.position]);
    --files->total;
    return scenario.ordre[scenario.position++];
}

#if ETAPE == 2
Patient *rechercherPatient(const TableHachage *index, int id)
{
    (void)index;
    return scenario.connu && scenario.connu->id == id ? scenario.connu : NULL;
}

void retirerPatient(FilePrioritaire *files, Patient *patient)
{
    assert(patient == scenario.connu && files->total == 1);
    scenario.ancienne_gravite = patient->gravite;
    files->total = 0;
}

int insererPatient(FilePrioritaire *files, Patient *patient)
{
    assert(patient == scenario.connu && !files->total);
    scenario.insere = patient;
    files->total = 1;
    return 1;
}

int ajouterConsultation(Consultation **historique, const Consultation *fiche)
{
    (void)historique;
    ++scenario.appels;
    if (!scenario.historique_accepte) return 0;
    scenario.copie = *fiche;
    return 1;
}
#endif
