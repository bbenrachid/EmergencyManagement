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
        printf("  Aucune consultation terminée.\n");
        return;
    }

    printf("  HISTORIQUE  |  Consultations les plus récentes en premier\n");
    printf("  Arrivée   Début   Fin     Médecin   Gravité   ID       Patient\n");

    for (const Consultation *c = historique; c != NULL; c = c->suivant) {
        printf("  ");
        afficherHeure(c->arrivee);
        printf("     ");
        afficherHeure(c->debut);
        printf("   ");
        afficherHeure(c->fin);
        printf("   %-8d  G%d        %-7d  %s\n", c->medecin_id, c->gravite, c->patient_id, c->nom);
    }
}

Statistiques calculerStatistiques(const Hopital *hopital)
{
    Statistiques stats = {0};

    stats.nb_medecins = hopital->nb_medecins;
    stats.par_etat[EN_ATTENTE] = hopital->file.total;
    for (int i = 0; i < hopital->nb_medecins; i++) {
        if (hopital->medecins[i].patient_actuel != NULL)
            stats.par_etat[EN_CONSULTATION]++;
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

    stats.par_etat[TERMINE] = nb_fiches;
    if (nb_fiches > 0) {
        stats.attente_moyenne = (double)total_attente / nb_fiches;
        stats.duree_moyenne = (double)total_duree / nb_fiches;
    }
    return stats;
}

void afficherStatistiques(const Statistiques *stats)
{
    printf("  STATISTIQUES   |   En attente : %d   |   En consultation : %d\n",
           stats->par_etat[EN_ATTENTE], stats->par_etat[EN_CONSULTATION]);
    printf("  Consultations terminées : %d\n", stats->par_etat[TERMINE]);
    for (int i = 0; i < stats->nb_medecins; i++) {
        printf("    Médecin %d : %d", i + 1, stats->par_medecin[i]);
        if ((i + 1) % 3 == 0 || i + 1 == stats->nb_medecins)
            printf("\n");
    }

    for (int g = 0; g < NB_GRAVITES; g++)
        printf("    G%d : %d", g + 1, stats->par_gravite[g]);

    printf("\n  Attente : minimum %d min, moyenne %.1f min, maximum %d min\n",
           stats->attente_min, stats->attente_moyenne, stats->attente_max);
    printf("  Durée moyenne de consultation : %.1f min\n", stats->duree_moyenne);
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
