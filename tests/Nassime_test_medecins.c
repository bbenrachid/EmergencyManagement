#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "Nassime_medecins.h"
#include "Nassime_queue_fixture.h"

int main(void)
{
    Reseau reseau = {.heure_actuelle = 565};
    Hopital h = {.reseau = &reseau};
    assert(ajouterMedecin(&h, "Amal") && ajouterMedecin(&h, "Yassine"));
    Medecin *a = &h.medecins[0], *b = &h.medecins[1];
    assert(a->id == 1 && b->id == 2 && a->disponible && b->disponible);
    assert(!affecterPatients(&h));
    assert(!terminerConsultation(&h, 1, 570) && reseau.heure_actuelle == 565);

    Patient *p = malloc(sizeof *p);
    assert(p);
    *p = (Patient){.id = 4, .nom = "Youssef", .gravite = 1, .heure_arrivee = 565};
    Patient q = {.id = 3, .nom = "Sara", .gravite = 2, .heure_arrivee = 550};
    Patient r = {.id = 5, .nom = "Lina", .gravite = 3, .heure_arrivee = 565};
    scenario = (Scenario){.ordre = {p, &q}};
    h.file.total = 2;
    assert(affecterPatients(&h) == 2);
    assert(a->patient_actuel == p && b->patient_actuel == &q);
    assert(!a->disponible && !b->disponible && p->etat == EN_CONSULTATION);
    assert(a->debut_consultation == 565 && !h.file.total);

    scenario = (Scenario){.ordre = {&r}};
    h.file.total = 1;
    assert(!affecterPatients(&h) && !scenario.position);
    assert(!terminerConsultation(&h, 9, 570));
    assert(!terminerConsultation(&h, 1, 560));
    assert(!terminerConsultation(&h, 1, 570));
    assert(scenario.appels == 1 && !a->nb_consultations && p->etat == EN_CONSULTATION);
    scenario.historique_accepte = 1;
    assert(reseau.heure_actuelle == 565 && a->patient_actuel == p && h.file.total == 1);
    assert(terminerConsultation(&h, 1, 570));
    assert(a->patient_actuel == &r && b->patient_actuel == &q);
    assert(a->nb_consultations == 1 && a->debut_consultation == 570);
    assert(reseau.heure_actuelle == 570 && !h.file.total);
    assert(scenario.appels == 2 && !strcmp(scenario.copie.nom, "Youssef"));
    assert(scenario.copie.patient_id == 4 && scenario.copie.medecin_id == 1);
    assert(scenario.copie.gravite == 1 && scenario.copie.arrivee == 565);
    assert(scenario.copie.debut == 565 && scenario.copie.fin == 570);
    assert(!modifierGravite(&h, 4, 2, 571));
    assert(!modifierGravite(&h, 3, 1, 571));
    Patient s = {.id = 6, .nom = "Nora", .gravite = 3, .heure_arrivee = 568};
    scenario.connu = &s;
    h.file.total = 1;
    assert(!modifierGravite(&h, 6, 0, 571) && reseau.heure_actuelle == 570);
    assert(modifierGravite(&h, 6, 1, 571));
    assert(scenario.ancienne_gravite == 3 && scenario.insere == &s && s.gravite == 1);
    assert(modifierGravite(&h, 6, 5, 572));
    assert(scenario.ancienne_gravite == 1 && s.gravite == 5 && s.heure_arrivee == 568);
    assert(h.file.total == 1 && s.etat == EN_ATTENTE);
    /* Médecin disponible lors de la réévaluation. */
    Hopital libre = {.reseau = &reseau};
    assert(ajouterMedecin(&libre, "Amal"));
    Patient t = {.id = 7, .nom = "Salma", .gravite = 4, .heure_arrivee = 570};
    scenario = (Scenario){.ordre = {&t}, .connu = &t};
    libre.file.total = 1;
    assert(modifierGravite(&libre, 7, 2, 575));
    assert(libre.medecins[0].patient_actuel == &t && !libre.file.total);
    assert(t.etat == EN_CONSULTATION && libre.medecins[0].debut_consultation == 575);
    assert(!ajouterMedecin(&libre, "   "));
    while (libre.nb_medecins < MAX_MEDECINS)
        assert(ajouterMedecin(&libre, "Adam"));
    assert(!ajouterMedecin(&libre, "Nora") && libre.nb_medecins == 10);
}
