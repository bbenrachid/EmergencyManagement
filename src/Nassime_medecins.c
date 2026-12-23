#include "Nassime_medecins.h"
#include "Mohamed_file_patients.h"
#include "Marwa_historique.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 1. Remplir une seule fiche. */
int initialiserMedecin(Medecin *medecin, int id, const char *nom)
{
    if (medecin == NULL || id <= 0 || nom == NULL) {
        return 0;
    }
    if (strlen(nom) >= sizeof medecin->nom) {
        return 0;
    }

    // Un nom vide ou composé uniquement d'espaces est refusé.
    const char *lettre = nom;
    while (isspace((unsigned char)*lettre)) {
        lettre++;
    }
    if (*lettre == '\0') {
        return 0;
    }

    medecin->id = id;
    strcpy(medecin->nom, nom);
    medecin->patient_actuel = NULL;
    medecin->nb_consultations = 0;
    medecin->disponible = 1;
    medecin->debut_consultation = -1;
    return 1;
}

/* 2. Placer le nouveau médecin dans la prochaine case du tableau. */
int ajouterMedecin(Hopital *hopital, const char *nom)
{
    if (hopital == NULL || hopital->nb_medecins >= MAX_MEDECINS) {
        return 0;
    }

    int position = hopital->nb_medecins;
    int id = position + 1; // La première case est 0, le premier ID est 1.
    if (!initialiserMedecin(&hopital->medecins[position], id, nom)) {
        return 0;
    }

    hopital->nb_medecins++;
    return 1;
}

/* 3. Lire les fiches pour les afficher. */
void afficherMedecins(const Hopital *hopital)
{
    if (hopital == NULL) {
        return;
    }
    printf("  ID   État           Consultations terminées   Médecin\n");
    for (int i = 0; i < hopital->nb_medecins; i++) {
        const Medecin *m = &hopital->medecins[i];
        if (m->patient_actuel == NULL) {
            printf("  %-3d  Disponible     %-23d   %s\n", m->id, m->nb_consultations, m->nom);
        } else {
            int debut = m->debut_consultation;
            printf("  %-3d  Occupé         %-23d   %s\n", m->id, m->nb_consultations, m->nom);
            printf("       Depuis %02d:%02d avec le patient %d : %s\n",
                   debut / 60, debut % 60, m->patient_actuel->id, m->patient_actuel->nom);
        }
    }
}

/* 4. Donner le prochain patient prioritaire à chaque médecin libre. */
int affecterPatients(Hopital *hopital)
{
    if (hopital == NULL) {
        return 0;
    }
    int nombre_affecte = 0;
    for (int i = 0; i < hopital->nb_medecins; i++) {
        Medecin *m = &hopital->medecins[i];
        if (!m->disponible) {
            continue;
        }

        Patient *patient = extrairePrioritaire(&hopital->file);
        if (patient == NULL) {
            break; // Plus personne en attente.
        }
        m->patient_actuel = patient;
        m->disponible = 0;
        m->debut_consultation = hopital->reseau->heure_actuelle;
        patient->etat = EN_CONSULTATION;
        nombre_affecte++;
    }
    return nombre_affecte;
}

/* Les événements se déroulent dans la journée, dans l'ordre chronologique. */
static int heureAcceptee(const Hopital *hopital, int heure)
{
    return hopital != NULL && heure >= 0 && heure < 24 * 60
           && heure >= hopital->reseau->heure_actuelle;
}

/* 5. Terminer la consultation, puis essayer d'affecter le patient suivant. */
int terminerConsultation(Hopital *hopital, int medecin_id, int heure)
{
    if (!heureAcceptee(hopital, heure) || medecin_id < 1 ||
        medecin_id > hopital->nb_medecins) {
        return 0;
    }

    Medecin *m = &hopital->medecins[medecin_id - 1];
    Patient *patient = m->patient_actuel;
    if (m->disponible || patient == NULL || heure < m->debut_consultation) {
        return 0;
    }

    Consultation fiche = {
        .patient_id = patient->id,
        .medecin_id = m->id,
        .gravite = patient->gravite,
        .arrivee = patient->heure_arrivee,
        .debut = m->debut_consultation,
        .fin = heure
    };
    strcpy(fiche.nom, patient->nom);
    if (!ajouterConsultation(&hopital->historique, &fiche)) {
        return 0; // Le médecin garde son patient si l'enregistrement échoue.
    }
    patient->etat = TERMINE;

    m->patient_actuel = NULL;
    m->disponible = 1;
    m->debut_consultation = -1;
    m->nb_consultations++;
    free(patient);
    hopital->reseau->heure_actuelle = heure;
    affecterPatients(hopital);
    return 1;
}

/* 6. Reclasser un patient en attente, en conservant son heure d'arrivée. */
int modifierGravite(Hopital *hopital, int patient_id, int gravite, int heure)
{
    if (!heureAcceptee(hopital, heure) || patient_id <= 0 ||
        gravite < 1 || gravite > NB_GRAVITES) {
        return 0;
    }

    Patient *patient = rechercherEnAttente(&hopital->file, patient_id);
    if (patient == NULL || patient->etat != EN_ATTENTE) {
        return 0;
    }

    if (patient->gravite != gravite) {
        // Retirer avec l'ancienne gravité : elle désigne encore la bonne file.
        retirerPatient(&hopital->file, patient);
        patient->gravite = gravite;
        // Fiche détachée, en attente et gravité valide : insertion sans allocation.
        insererPatient(&hopital->file, patient);
    }
    hopital->reseau->heure_actuelle = heure;
    affecterPatients(hopital);
    return 1;
}
