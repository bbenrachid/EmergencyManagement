#include <assert.h>
#include <stddef.h>
#include "Mohamed_file_patients.h"

int main(void)
{
    FilePrioritaire f;
    initialiserFiles(&f);
    assert(verifierFiles(&f) && !f.total && !extrairePrioritaire(&f));
    for (int i = 0; i < NB_GRAVITES; ++i)
        assert(!f.niveaux[i].tete && !f.niveaux[i].queue && !f.niveaux[i].taille);

    Patient a = {1, "Imane", 2, 545, EN_ATTENTE, NULL, NULL};
    Patient b = {2, "Adam", 2, 545, EN_ATTENTE, NULL, NULL};
    Patient c = {3, "Sara", 2, 550, EN_ATTENTE, NULL, NULL};
    Patient d = {4, "Youssef", 1, 565, EN_ATTENTE, NULL, NULL};
    File *g = &f.niveaux[1];
    assert(insererPatient(&f, &b));
    assert(g->tete == &b && g->queue == &b && g->taille == 1 && f.total == 1);
    Patient doublon = b;
    assert(!insererPatient(&f, &doublon) && verifierFiles(&f));
    assert(insererPatient(&f, &a));
    assert(a.suivant == &b && b.precedent == &a);
    assert(insererPatient(&f, &c) && insererPatient(&f, &d));
    assert(f.total == 4 && g->taille == 3 && verifierFiles(&f));
    assert(extrairePrioritaire(&f) == &d);
    assert(!d.precedent && !d.suivant && f.total == 3);
    retirerPatient(&f, &b);
    assert(!b.precedent && !b.suivant && a.suivant == &c && c.precedent == &a);
    assert(insererPatient(&f, &b));
    assert(a.suivant == &b && b.suivant == &c && verifierFiles(&f));
    retirerPatient(&f, &a);
    assert(g->tete == &b && !b.precedent && !a.suivant);
    retirerPatient(&f, &c);
    assert(g->queue == &b && !b.suivant && !c.precedent && f.total == 1);
    retirerPatient(&f, &b);
    assert(!g->tete && !g->queue && !f.total && verifierFiles(&f));

    Reseau reseau = {.prochain_id = 1};
    Hopital h = {.reseau = &reseau};
    initialiserFiles(&h.file);
    SaisiePatient entree = {"Lina", 5, 600};
    Patient *p = enregistrerPatient(&h, &entree);
    assert(p && p->id == 1 && h.file.niveaux[4].tete == p);
    entree.heure_arrivee = 599;
    assert(!enregistrerPatient(&h, &entree));
    assert(reseau.prochain_id == 2 && reseau.heure_actuelle == 600 && h.file.total == 1);
    assert(rechercherEnAttente(&h.file, 1) == p);
    assert(!insererPatient(&h.file, p));
    entree.heure_arrivee = 1440;
    assert(!enregistrerPatient(&h, &entree));
    entree.heure_arrivee = 600;
    entree.gravite = 0;
    assert(!enregistrerPatient(&h, &entree));
    assert(reseau.prochain_id == 2 && verifierFiles(&h.file));
    detruirePatients(&h);
    assert(!h.file.total && verifierFiles(&h.file));
}
