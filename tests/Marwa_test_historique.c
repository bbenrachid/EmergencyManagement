#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "Marwa_historique.h"

int main(void)
{
    Hopital h = {.nb_medecins = 2, .medecins = {{.id = 1}, {.id = 2}}};
    Statistiques s = calculerStatistiques(&h);
    assert(!s.attente_min && !s.attente_max && !s.attente_moyenne && !s.duree_moyenne);
    assert(!s.par_etat[TERMINE]);

    Patient p[] = {{.id = 1, .etat = TERMINE}, {.id = 2, .etat = TERMINE},
                   {.id = 3, .etat = EN_ATTENTE}, {.id = 4, .etat = EN_CONSULTATION}};
    CelluleHachage cellules[4];
    for (int i = 0; i < 4; ++i) {
        cellules[i] = (CelluleHachage){.patient = &p[i]};
        h.index.cases[i + 1] = &cellules[i];
    }
    Consultation fiche = {1, 1, 2, 540, 545, 555, NULL};
    assert(ajouterConsultation(&h.historique, &fiche));
    fiche = (Consultation){2, 2, 5, 550, 560, 580, NULL};
    assert(ajouterConsultation(&h.historique, &fiche));
    assert(h.historique && h.historique->suivant && h.historique->suivant->patient_id == 1);
    s = calculerStatistiques(&h);
    assert(s.par_etat[TERMINE] == 2 && s.par_etat[EN_ATTENTE] == 1 &&
           s.par_etat[EN_CONSULTATION] == 1);
    assert(s.par_medecin[0] == 1 && s.par_medecin[1] == 1);
    assert(s.par_gravite[1] == 1 && s.par_gravite[4] == 1);
    assert(s.attente_min == 5 && s.attente_max == 10);
    assert(s.attente_moyenne == 7.5 && s.duree_moyenne == 15);

    assert(!exporterCSV(h.historique, "build"));
    const char *chemin = "build/Marwa_test.csv";
    assert(exporterCSV(h.historique, chemin));
    FILE *flux = fopen(chemin, "r");
    assert(flux);
    char ligne[128];
    const char *attendu[] = {"patient_id,medecin_id,gravite,arrivee,debut,fin\n",
                             "2,2,5,550,560,580\n", "1,1,2,540,545,555\n"};
    for (int i = 0; i < 3; ++i)
        assert(fgets(ligne, sizeof ligne, flux) && !strcmp(ligne, attendu[i]));
    assert(fgetc(flux) == EOF && !ferror(flux));
    assert(!fclose(flux));
    detruireHistorique(&h.historique);
    assert(!h.historique);
}
