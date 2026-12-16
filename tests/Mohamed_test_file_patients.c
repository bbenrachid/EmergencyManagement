#include <assert.h>
#include <stddef.h>
#include "Mohamed_file_patients.h"
#if ETAPE == 2
#include "Mohamed_hachage.h"
#endif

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

    Hopital h = {.prochain_id = 1};
    initialiserFiles(&h.file);
#if ETAPE == 2
    initialiserIndex(&h.index);
#endif
    SaisiePatient entree = {"Lina", 5, 600};
    Patient *p = enregistrerPatient(&h, &entree);
    assert(p && p->id == 1 && h.file.niveaux[4].tete == p);
    entree.heure_arrivee = 599;
    assert(!enregistrerPatient(&h, &entree));
    assert(h.prochain_id == 2 && h.heure_actuelle == 600 && h.file.total == 1);
#if ETAPE == 2
    assert(rechercherPatient(&h.index, 1) == p);
#endif
    detruirePatients(&h);
    assert(!h.file.total && verifierFiles(&h.file));
}
