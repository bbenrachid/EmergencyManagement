#include "Mohamed_file_patients.h"
#include <stdio.h>
#include <stdlib.h>
#if ETAPE == 2
#include "Mohamed_hachage.h"
#endif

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
            if (p->etat != EN_ATTENTE || p->gravite != i + 1) /*si un patient et en file il doit avoir etat=EN_ATTENTE et il doit appartient a son propre file selon la gravité*/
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
    for (int i = 0; i < NB_GRAVITES; i++)
    {
        const File *f = &files->niveaux[i];
        const Patient *p = f->tete;
        printf("Gravité %d :\n", i + 1);
        while (p != NULL)
        {
            printf("ID : %d | %s | %02d:%02d \n", p->id, p->nom, p->heure_arrivee / 60, p->heure_arrivee % 60);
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
    p->precedent = NULL;
    f->taille--;
    files->total--;
}
Patient extrairePrioritaire(FilePrioritaire *files)
{
    for (int i = 0; i < NB_GRAVITES; i++)
    {
        }
}

/* Mohamed — TODO  afficherFiles. Check
 * empty queues, links and totals. TODO insererPatient in O(1) for normal
 * arrivals and O(n) worst case. TODO retirerPatient and extrairePrioritaire in
 * O(1), including the last patient. TODO enregistrerPatient and
 * detruirePatients according to ETAPE. Avoid leaks on failure. */
