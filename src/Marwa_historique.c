#include <stdio.h>
#include <stdlib.h>
#include "Marwa_historique.h"

int ajouterConsultation(Consultation **historique, const Consultation *fiche)
{
    Consultation *nouvelle = malloc(sizeof *nouvelle);
    if (nouvelle == NULL)
        return 0;

    *nouvelle = *fiche;
    nouvelle->suivant = *historique;
    *historique = nouvelle;
    return 1;
}

static void afficherHeure(int minutes)
{
    printf("%02d:%02d", minutes / 60, minutes % 60);
}

void afficherHistorique(const Consultation *historique)
{
    if (historique == NULL) {
        printf("Aucune consultation terminée.\n");
        return;
    }

    printf("Historique des consultations (plus récente d'abord) :\n");

    for (const Consultation *c = historique; c != NULL; c = c->suivant) {
        printf("  Patient %d | Médecin %d | G%d | arrivée ", c->patient_id, c->medecin_id, c->gravite);
        afficherHeure(c->arrivee);
        printf(" | début ");
        afficherHeure(c->debut);
        printf(" | fin ");
        afficherHeure(c->fin);
        printf("\n");
    }
}

Statistiques calculerStatistiques(const Hopital *hopital)
{
    Statistiques stats = {0};

    for (int i = 0; i < TAILLE_HACHAGE; i++) {
        for (const CelluleHachage *cel = hopital->index.cases[i]; cel != NULL; cel = cel->suivant) {
            EtatPatient etat = cel->patient->etat;
            if (etat >= EN_ATTENTE && etat <= TERMINE)
                stats.par_etat[etat]++;
        }
    }

    int nb_fiches = 0;
    long total_attente = 0;
    long total_duree = 0;

    for (const Consultation *c = hopital->historique; c != NULL; c = c->suivant) {
        int attente = c->debut - c->arrivee;
        int duree = c->fin - c->debut;

        if (c->medecin_id >= 1 && c->medecin_id <= MAX_MEDECINS)
            stats.par_medecin[c->medecin_id - 1]++;
        if (c->gravite >= 1 && c->gravite <= NB_GRAVITES)
            stats.par_gravite[c->gravite - 1]++;

        if (nb_fiches == 0 || attente < stats.attente_min)
            stats.attente_min = attente;
        if (nb_fiches == 0 || attente > stats.attente_max)
            stats.attente_max = attente;

        total_attente += attente;
        total_duree += duree;
        nb_fiches++;
    }

    if (nb_fiches > 0) {
        stats.attente_moyenne = (double)total_attente / nb_fiches;
        stats.duree_moyenne = (double)total_duree / nb_fiches;
    }
    return stats;
}

void afficherStatistiques(const Statistiques *stats)
{
    printf("Patients : %d en attente, %d en consultation, %d terminés\n",
           stats->par_etat[EN_ATTENTE], stats->par_etat[EN_CONSULTATION], stats->par_etat[TERMINE]);

    printf("Consultations terminées par médecin :\n");
    for (int i = 0; i < MAX_MEDECINS; i++) {
        if (stats->par_medecin[i] > 0)
            printf("  Médecin %d : %d\n", i + 1, stats->par_medecin[i]);
    }

    printf("Consultations terminées par gravité :\n");
    for (int g = 0; g < NB_GRAVITES; g++)
        printf("  G%d : %d\n", g + 1, stats->par_gravite[g]);

    printf("Attente : min %d min, moyenne %.1f min, max %d min\n",
           stats->attente_min, stats->attente_moyenne, stats->attente_max);
    printf("Durée moyenne de consultation : %.1f min\n", stats->duree_moyenne);
}

int exporterCSV(const Consultation *historique, const char *chemin)
{
    FILE *flux = fopen(chemin, "w");
    if (flux == NULL)
        return 0;

    int ok = fprintf(flux, "patient_id,medecin_id,gravite,arrivee,debut,fin\n") >= 0;

    for (const Consultation *c = historique; ok && c != NULL; c = c->suivant) {
        if (fprintf(flux, "%d,%d,%d,%d,%d,%d\n", c->patient_id, c->medecin_id, c->gravite,
                    c->arrivee, c->debut, c->fin) < 0)
            ok = 0;
    }

    if (fclose(flux) != 0)
        ok = 0;
    return ok;
}

void detruireHistorique(Consultation **historique)
{
    Consultation *c = *historique;
    while (c != NULL) {
        Consultation *suivante = c->suivant;
        free(c);
        c = suivante;
    }
    *historique = NULL;
}
