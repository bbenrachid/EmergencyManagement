#include "Mohamed_file_patients.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

void initialiserFiles(FilePrioritaire *files)
{
    for (int i = 0; i < NB_GRAVITES; i++)
    {
        files->niveaux[i].tete = NULL;
        files->niveaux[i].queue = NULL;
        files->niveaux[i].taille = 0;
    }
    files->total = 0;
}

int verifierFiles(const FilePrioritaire *files)
{
    int compteur_taille_totale = 0;
    for (int i = 0; i < NB_GRAVITES; i++)
    {
        const File *f = &files->niveaux[i];

        if (f->taille < 0)
        {
            return 0;
        }

        if (f->taille == 0) /*si la taille est 0 les pointeurs doivent etre NULL*/
        {
            if (f->queue != NULL || f->tete != NULL)
            {
                return 0;
            }
        }

        if (f->taille > 0) /*si la taille est >0, tete/queue != NULL et la tete.precedent est NULL et la queue.suivant est NULL*/
        {
            if (f->queue == NULL || f->tete == NULL ||
                f->tete->precedent != NULL || f->queue->suivant != NULL)
            {
                return 0;
            }
        }
        const Patient *p = f->tete;
        int compteur_taille = 0;
        while (p != NULL)
        {
            if (p->etat != EN_ATTENTE || p->gravite != i + 1) /*si un patient est en file il doit avoir etat=EN_ATTENTE et il doit appartient a son propre file selon la gravité*/
            {
                return 0;
            }
            if (p->suivant != NULL && p->suivant->precedent != p) // liste doublement chainée
            {
                return 0;
            }
            if (p->suivant != NULL && p->heure_arrivee > p->suivant->heure_arrivee) // le patient actuel doit arriver avant le patient suivant
            {
                return 0;
            }
            if (p->suivant != NULL && p->heure_arrivee == p->suivant->heure_arrivee && p->id >= p->suivant->id) // si l'heure est identique, le plus petit ID passe premier
            {
                return 0;
            }
            if (p->suivant == NULL && p != f->queue)
            {
                return 0;
            }

            p = p->suivant;
            compteur_taille++;
        }
        if (compteur_taille != f->taille)
        {
            return 0;
        }
        compteur_taille_totale += compteur_taille;
    }
    if (compteur_taille_totale != files->total)
    {
        return 0;
    }

    return 1;
}

int insererPatient(FilePrioritaire *files, Patient *p)
{
    if (files == NULL || p == NULL) // si les pointeurs ne sont pas valid
    {
        return 0;
    }
    if (p->gravite > NB_GRAVITES || p->gravite < 1) // si la gravité est hors [1,5]
    {
        return 0;
    }
    if (p->etat != EN_ATTENTE) // si l'etat est different de En_ATTENTE on peut pas inserer le patient dans la file d'attente
    {
        return 0;
    }
    if (p->precedent != NULL || p->suivant != NULL) // le patient doit etre detaché pour l'inserer dans la file
    {
        return 0;
    }
    File *f = &files->niveaux[p->gravite - 1];
    if (f->tete == p) // si le patient est seule dans la file (eviter le reinserer)
    {
        return 0;
    }

    if (f->taille == 0)
    {
        f->tete = p;
        f->queue = p;
    }
    else if (p->heure_arrivee > f->queue->heure_arrivee || (p->heure_arrivee == f->queue->heure_arrivee && p->id > f->queue->id)) // insertion a la fin
    {
        p->precedent = f->queue;
        f->queue->suivant = p;
        f->queue = p;
    }
    else if (p->heure_arrivee < f->tete->heure_arrivee || (p->heure_arrivee == f->tete->heure_arrivee && p->id < f->tete->id)) // insertion au debut
    {
        p->suivant = f->tete;
        f->tete->precedent = p;
        f->tete = p;
    }
    else // insertion au milieu
    {
        Patient *actuel = f->tete;
        while (p->heure_arrivee > actuel->heure_arrivee || (p->heure_arrivee == actuel->heure_arrivee && p->id > actuel->id))
        {
            actuel = actuel->suivant;
        }
        if (p->id == actuel->id && p->heure_arrivee == actuel->heure_arrivee)
        {
            return 0;
        }
        p->suivant = actuel;
        p->precedent = actuel->precedent;
        actuel->precedent->suivant = p;
        actuel->precedent = p;
    }

    f->taille++;
    files->total++;
    return 1;
}

void afficherFiles(const FilePrioritaire *files)
{
    if (files->total == 0)
    {
        printf("  Aucun patient en attente.\n");
        return;
    }
    printf("  FILE D'ATTENTE  |  Ordre de passage\n");
    printf("  Gravité   Arrivée   ID       Patient\n");
    for (int i = 0; i < NB_GRAVITES; i++)
    {
        const File *f = &files->niveaux[i];
        const Patient *p = f->tete;
        while (p != NULL)
        {
            printf("  G%d        %02d:%02d     %-7d  %s\n",
                   i + 1, p->heure_arrivee / 60, p->heure_arrivee % 60, p->id, p->nom);
            p = p->suivant;
        }
    }
}
void retirerPatient(FilePrioritaire *files, Patient *p)
{
    File *f = &files->niveaux[p->gravite - 1];
    if (p->suivant != NULL) // si p est different de la queue
    {
        p->suivant->precedent = p->precedent;
    }
    else // sinon
    {
        f->queue = p->precedent;
    }

    if (p->precedent != NULL) // si p est different de la tete
    {
        p->precedent->suivant = p->suivant;
    }
    else // sinon
    {
        f->tete = p->suivant;
    }
    p->suivant = NULL;
    p->precedent = NULL; /*isoler le patient*/
    f->taille--;
    files->total--;
}
Patient *extrairePrioritaire(FilePrioritaire *files)
{
    Patient *p;
    for (int i = 0; i < NB_GRAVITES; i++)
    {
        File *f = &files->niveaux[i];
        if (f->tete != NULL)
        {
            p = f->tete;
            retirerPatient(files, p);
            return p;
        }
    }
    return NULL;
}

Patient *enregistrerPatient(Hopital *h, const SaisiePatient *saisie)
{
    if (h == NULL || h->reseau == NULL || saisie == NULL)
    {
        return NULL;
    }
    if (saisie->nom[0] == '\0')
    {
        return NULL;
    }
    if (saisie->gravite > NB_GRAVITES || saisie->gravite < 1)
    {
        return NULL;
    }
    if (saisie->heure_arrivee < 0 || saisie->heure_arrivee > 1439)
    {
        return NULL;
    }
    if (saisie->heure_arrivee < h->reseau->heure_actuelle || h->reseau->prochain_id == INT_MAX)
    {
        return NULL;
    }
    Patient *p = malloc(sizeof(Patient));
    if (p == NULL)
    {
        return NULL;
    }
    p->id = h->reseau->prochain_id;
    strcpy(p->nom, saisie->nom);
    p->gravite = saisie->gravite;
    p->heure_arrivee = saisie->heure_arrivee;
    p->etat = EN_ATTENTE;
    p->precedent = NULL;
    p->suivant = NULL;
    if (insererPatient(&h->file, p) == 0)
    {
        free(p);
        return NULL;
    }
    h->reseau->prochain_id++;
    h->reseau->heure_actuelle = p->heure_arrivee;
    return p;
}

Patient *rechercherEnAttente(const FilePrioritaire *files, int id)
{
    for (int i = 0; i < NB_GRAVITES; i++)
    {
        Patient *patient = files->niveaux[i].tete;
        while (patient != NULL)
        {
            if (patient->id == id)
            {
                return patient;
            }
            patient = patient->suivant;
        }
    }
    return NULL;
}

int rechercherPatient(const Hopital *hopital, int id, Patient *resultat)
{
    Patient *patient = rechercherEnAttente(&hopital->file, id);
    for (int i = 0; patient == NULL && i < hopital->nb_medecins; i++)
    {
        Patient *actuel = hopital->medecins[i].patient_actuel;
        if (actuel != NULL && actuel->id == id)
        {
            patient = actuel;
        }
    }
    if (patient != NULL)
    {
        *resultat = *patient;
        resultat->precedent = NULL;
        resultat->suivant = NULL;
        return 1;
    }

    const Consultation *courant = hopital->historique;
    while (courant != NULL)
    {
        if (courant->patient_id == id)
        {
            resultat->id = id;
            strcpy(resultat->nom, courant->nom);
            resultat->gravite = courant->gravite;
            resultat->heure_arrivee = courant->arrivee;
            resultat->etat = TERMINE;
            resultat->precedent = NULL;
            resultat->suivant = NULL;
            return 1;
        }
        courant = courant->suivant;
    }
    return 0;
}

void detruirePatients(Hopital *h)
{
    Patient *p;
    while ((p = extrairePrioritaire(&h->file)) != NULL) // destruction des patients dans la file
    {
        free(p);
    }
    for (int i = 0; i < h->nb_medecins; i++) // destruction des patients chez les medecins
    {
        Medecin *m = &h->medecins[i];

        free(m->patient_actuel);
        m->patient_actuel = NULL;
        m->disponible = 1;
    }
}
