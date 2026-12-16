#include <assert.h>
#include <stdlib.h>
#include "Mohamed_hachage.h"

int main(void)
{
    TableHachage table;
    initialiserIndex(&table);
    for (int i = 0; i < TAILLE_HACHAGE; ++i)
        assert(!table.cases[i]);
    assert(!rechercherPatient(&table, 1));
    Patient *p[3];
    const int ids[] = {1, 102, 203};
    for (int i = 0; i < 3; ++i) {
        p[i] = malloc(sizeof(Patient));
        assert(p[i]);
        *p[i] = (Patient){.id = ids[i], .nom = "Test", .gravite = 3};
        assert(ajouterIndex(&table, p[i]));
    }
    Patient *doublon = malloc(sizeof *doublon);
    assert(doublon);
    *doublon = *p[1];
    assert(!ajouterIndex(&table, doublon));
    free(doublon);
    p[0]->etat = EN_CONSULTATION;
    p[1]->etat = TERMINE;
    for (int i = 0; i < 3; ++i)
        assert(rechercherPatient(&table, ids[i]) == p[i]);
    assert(!rechercherPatient(&table, 304));
    assert(table.cases[1] && table.cases[1]->suivant &&
           table.cases[1]->suivant->suivant);
    detruireIndex(&table);
    assert(!table.cases[1]);
    detruireIndex(&table);
}
