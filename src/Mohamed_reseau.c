#include "Mohamed_reseau.h"
#include "Mohamed_file_patients.h"
#include "Nassime_medecins.h"
#include "Marwa_historique.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void initialiserReseau(Reseau *reseau)
{
    reseau->tete = NULL;
    reseau->queue = NULL;
    reseau->heure_actuelle = 0;
    reseau->prochain_id = 1;
}

Hopital *ajouterHopital(Reseau *reseau, const char *nom)
{
    if (nom == NULL || nom[0] == '\0' || strlen(nom) >= NOM_MAX)
    {
        return NULL;
    }
    if (reseau->queue != NULL && reseau->queue->id == INT_MAX)
    {
        return NULL;
    }

    Hopital *hopital = malloc(sizeof(Hopital));
    if (hopital == NULL)
    {
        return NULL;
    }
    strcpy(hopital->nom, nom);
    initialiserFiles(&hopital->file);
    hopital->nb_medecins = 0;
    hopital->historique = NULL;
    hopital->reseau = reseau;
    hopital->suivant = NULL;

    if (reseau->queue == NULL)
    {
        hopital->id = 1;
        reseau->tete = hopital;
    }
    else
    {
        hopital->id = reseau->queue->id + 1;
        reseau->queue->suivant = hopital;
    }
    reseau->queue = hopital;
    return hopital;
}

void afficherHopitaux(const Reseau *reseau)
{
    if (reseau->tete == NULL)
    {
        printf("Aucun hôpital.\n");
        return;
    }
    printf("  ID      En attente   Médecins   Hôpital\n");
    for (Hopital *courant = reseau->tete; courant != NULL; courant = courant->suivant)
    {
        printf("  %-6d  %-11d  %-9d  %s\n",
               courant->id, courant->file.total, courant->nb_medecins, courant->nom);
    }
}

Hopital *rechercherHopital(const Reseau *reseau, int id)
{
    Hopital *courant = reseau->tete;
    while (courant != NULL && courant->id != id)
    {
        courant = courant->suivant;
    }
    return courant;
}

Hopital *hopitalMoinsCharge(const Reseau *reseau, const Hopital *source)
{
    Hopital *minimum = NULL;
    for (Hopital *courant = reseau->tete; courant != NULL; courant = courant->suivant)
    {
        if (courant == source)
        {
            continue;
        }
        if (minimum == NULL || courant->file.total < minimum->file.total ||
            (courant->file.total == minimum->file.total && courant->id < minimum->id))
        {
            minimum = courant;
        }
    }
    return minimum;
}

Hopital *transfererPatient(Hopital *source, int patient_id)
{
    if (source == NULL || source->file.total == 0)
    {
        return NULL;
    }
    Patient *patient = rechercherEnAttente(&source->file, patient_id);
    if (patient == NULL || patient->etat != EN_ATTENTE)
    {
        return NULL;
    }
    Hopital *destination = hopitalMoinsCharge(source->reseau, source);
    if (destination == NULL || destination->file.total >= source->file.total)
    {
        return NULL;
    }

    retirerPatient(&source->file, patient);
    if (!insererPatient(&destination->file, patient))
    {
        insererPatient(&source->file, patient);
        return NULL;
    }
    affecterPatients(destination);
    return destination;
}

void detruireReseau(Reseau *reseau)
{
    Hopital *courant = reseau->tete;
    while (courant != NULL)
    {
        Hopital *suivant = courant->suivant;
        detruirePatients(courant);
        detruireHistorique(&courant->historique);
        free(courant);
        courant = suivant;
    }
    initialiserReseau(reseau);
}
