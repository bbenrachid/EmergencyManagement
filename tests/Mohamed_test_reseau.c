#include <assert.h>
#include <string.h>
#include "Mohamed_reseau.h"
#include "Mohamed_file_patients.h"
#include "Nassime_medecins.h"
#include "Marwa_historique.h"
#include "Marwa_saisie.h"

int main(void)
{
    Reseau reseau;
    initialiserReseau(&reseau);
    assert(!reseau.tete && !reseau.queue && !rechercherHopital(&reseau, 1));
    assert(!hopitalMoinsCharge(&reseau, NULL));
    assert(!ajouterHopital(&reseau, ""));
    detruireReseau(&reseau);

    Hopital *a = ajouterHopital(&reseau, "Centre");
    assert(a && a->id == 1 && a == reseau.tete && a == reseau.queue);
    assert(!hopitalMoinsCharge(&reseau, a));
    SaisiePatient entree = {"Sara", 2, 540};
    Patient *p = enregistrerPatient(a, &entree);
    assert(p && p->id == 1 && !transfererPatient(a, 1));
    assert(a->file.total == 1 && rechercherEnAttente(&a->file, 1) == p);

    Hopital *b = ajouterHopital(&reseau, "Nord");
    Hopital *c = ajouterHopital(&reseau, "Sud");
    assert(b && c && b->id == 2 && c->id == 3 && c == reseau.queue);
    assert(a->suivant == b && b->suivant == c && !c->suivant);
    assert(rechercherHopital(&reseau, 2) == b && !rechercherHopital(&reseau, 4));
    assert(hopitalMoinsCharge(&reseau, a) == b);
    assert(!transfererPatient(a, 99) && a->file.total == 1 && !b->file.total);

    entree.heure_arrivee = 539;
    assert(!enregistrerPatient(b, &entree));
    entree = (SaisiePatient){"Lina", 3, 545};
    Patient *q = enregistrerPatient(c, &entree);
    assert(q && q->id == 2 && reseau.heure_actuelle == 545);
    assert(ajouterMedecin(b, "Amal"));
    Patient copie;
    assert(rechercherPatient(a, 1, &copie) && copie.etat == EN_ATTENTE);
    assert(transfererPatient(a, 1) == b);
    assert(!a->file.total && !b->file.total && !rechercherPatient(a, 1, &copie));
    assert(b->medecins[0].patient_actuel == p && b->medecins[0].debut_consultation == 545);
    assert(rechercherPatient(b, 1, &copie) && copie.etat == EN_CONSULTATION);
    assert(!transfererPatient(b, 1) && !modifierGravite(b, 1, 5, 560));
    assert(!terminerConsultation(b, 1, 544) && !terminerConsultation(b, 1, 1440));
    assert(reseau.heure_actuelle == 545 && terminerConsultation(b, 1, 555));
    assert(rechercherPatient(b, 1, &copie) && copie.etat == TERMINE);
    assert(!strcmp(copie.nom, "Sara") && copie.gravite == 2 && copie.heure_arrivee == 540);
    assert(!transfererPatient(b, 1) && !modifierGravite(b, 1, 5, 560));
    assert(b->medecins[0].disponible && b->medecins[0].nb_consultations == 1);
    Statistiques stats = calculerStatistiques(b);
    assert(stats.par_etat[TERMINE] == 1 && stats.attente_moyenne == 5 && stats.duree_moyenne == 10);
    assert(!modifierGravite(c, 2, 2, 550) && reseau.heure_actuelle == 555);
    assert(modifierGravite(c, 2, 2, 556) && q->heure_arrivee == 545);

    /* À charge égale, aucun transfert. Puis insertion entre deux arrivées de même heure. */
    entree = (SaisiePatient){"Ali", 2, 560};
    Patient *avant = enregistrerPatient(a, &entree);
    Patient *milieu = enregistrerPatient(c, &entree);
    Patient *apres = enregistrerPatient(a, &entree);
    assert(avant && milieu && apres && apres->id == 5);
    for (int i = 0; i < 3; i++)
        assert(enregistrerPatient(b, &entree));
    assert(affecterPatients(b) == 1 && b->file.total == 2);
    assert(!transfererPatient(b, 6) && !transfererPatient(b, 1));
    assert(!transfererPatient(c, 4) && c->file.total == 2 && a->file.total == 2);
    assert(verifierFiles(&c->file) && verifierFiles(&a->file));
    assert(enregistrerPatient(c, &entree));
    assert(hopitalMoinsCharge(&reseau, c) == a);
    assert(transfererPatient(c, 4) == a);
    assert(avant->suivant == milieu && milieu->suivant == apres);
    assert(milieu->id == 4 && milieu->gravite == 2 && milieu->heure_arrivee == 560);
    assert(a->file.total == 3 && c->file.total == 2 && !rechercherEnAttente(&c->file, 4));
    assert(verifierFiles(&a->file) && verifierFiles(&c->file));
    assert(modifierGravite(a, 4, 1, 561) && a->file.niveaux[0].tete == milieu);
    assert(modifierGravite(a, 4, 2, 562) && avant->suivant == milieu && verifierFiles(&a->file));
    assert(terminerConsultation(b, 1, 565) && b->medecins[0].patient_actuel->id == 7);
    assert(!transfererPatient(b, 6) && !transfererPatient(b, 7));
    assert(b->file.total == 1 && verifierFiles(&b->file));
    detruireReseau(&reseau);
    assert(!reseau.tete && !reseau.queue);
    detruireReseau(&reseau);

    int heure = -1;
    assert(!convertirHeure("24:00", &heure) && !convertirHeure("09:60", &heure));
    assert(!convertirHeure("9:05", &heure) && !convertirHeure("0x:05", &heure) && heure == -1);
    assert(convertirHeure("00:00", &heure) && heure == 0);
    assert(convertirHeure("23:59", &heure) && heure == 1439);
}
