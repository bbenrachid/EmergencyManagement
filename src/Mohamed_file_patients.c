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

/* Mohamed — TODO  afficherFiles. Check
 * empty queues, links and totals. TODO insererPatient in O(1) for normal
 * arrivals and O(n) worst case. TODO retirerPatient and extrairePrioritaire in
 * O(1), including the last patient. TODO enregistrerPatient and
 * detruirePatients according to ETAPE. Avoid leaks on failure. */
