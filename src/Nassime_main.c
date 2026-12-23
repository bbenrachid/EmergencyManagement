#include "Marwa_saisie.h"
#include "Mohamed_file_patients.h"
#include "Mohamed_reseau.h"
#include "Nassime_medecins.h"
#include "Marwa_historique.h"
#include <limits.h>
#include <stdio.h>

/* -1 en fin de saisie, 0 si l'ajout échoue, 1 en cas de succès. */
static int saisirHopital(Reseau *reseau)
{
    char nom[NOM_MAX];
    int nombre;
    if (!lireNom("Nom de l'hôpital", nom) ||
        !lireEntier("Nombre de médecins", 1, MAX_MEDECINS, &nombre)) {
        return -1;
    }
    Hopital *hopital = ajouterHopital(reseau, nom);
    if (hopital == NULL) {
        printf("Impossible d'ajouter cet hôpital.\n");
        return 0;
    }
    for (int i = 0; i < nombre; i++) {
        do {
            if (!saisirMedecin(nom))
                return -1;
        } while (!ajouterMedecin(hopital, nom));
    }
    printf("Hôpital %d ajouté : %s.\n", hopital->id, hopital->nom);
    return 1;
}

static void afficherPatient(const Reseau *reseau, int id)
{
    Patient patient;
    const char *etats[] = {"en attente", "en consultation", "terminé"};
    for (Hopital *h = reseau->tete; h != NULL; h = h->suivant) {
        if (rechercherPatient(h, id, &patient)) {
            printf("  Patient %d : %s\n", id, patient.nom);
            printf("  Hôpital %d : %s\n", h->id, h->nom);
            printf("  Arrivée à %02d:%02d   |   G%d   |   %s\n",
                   patient.heure_arrivee / 60, patient.heure_arrivee % 60,
                   patient.gravite, etats[patient.etat]);
            return;
        }
    }
    printf("Patient introuvable dans le réseau.\n");
}

static void afficherMenu(const Hopital *hopital)
{
    int heure = hopital->reseau->heure_actuelle;
    printf("\n  %02d:%02d   |   En attente : %d   |   Hôpital %d : %s\n",
           heure / 60, heure % 60, hopital->file.total, hopital->id, hopital->nom);
    printf("  --------------------------------------------------------------\n"
           "  PATIENTS                        HÔPITAUX\n"
           "   1. Enregistrer un patient      10. Liste des hôpitaux\n"
           "   2. File d'attente              11. Ajouter un hôpital\n"
           "   5. Rechercher dans le réseau   12. Changer d'hôpital\n"
           "   6. Modifier la gravité         13. Autre hôpital le moins chargé\n"
           "  14. Transférer un patient en attente\n"
           "\n"
           "  MÉDECINS                        BILAN\n"
           "   3. Liste des médecins           7. Historique\n"
           "   4. Terminer une consultation    8. Statistiques\n"
           "  15. Ajouter un médecin           9. Exporter en CSV\n\n");
}

static void gererMenu(Reseau *reseau)
{
    Hopital *hopital = reseau->tete;
    int choix, id, heure, gravite;
    char nom[NOM_MAX];

    while (1) {
        afficherMenu(hopital);
        if (!lireEntier("  Choix (0 pour quitter)", 0, 15, &choix) || choix == 0)
            return;

        printf("\n");
        switch (choix) {
        case 1: {
            SaisiePatient saisie;
            if (!saisirPatient(reseau->heure_actuelle, &saisie))
                return;
            Patient *patient = enregistrerPatient(hopital, &saisie);
            if (patient == NULL) {
                printf("Inscription refusée.\n");
                break;
            }
            printf("Patient %d enregistré.\n", patient->id);
            if (affecterPatients(hopital))
                printf("Consultation commencée.\n");
            break;
        }
        case 2:
            afficherFiles(&hopital->file);
            break;
        case 3:
            afficherMedecins(hopital);
            break;
        case 4:
            if (!lireEntier("ID du médecin", 1, INT_MAX, &id) ||
                !lireHeure("Heure de fin (HH:MM)", reseau->heure_actuelle, &heure))
                return;
            if (terminerConsultation(hopital, id, heure))
                printf("Consultation terminée.\n");
            else
                printf("Fin refusée. Vérifiez le médecin et la consultation.\n");
            break;
        case 5:
            if (!lireEntier("ID du patient", 1, INT_MAX, &id))
                return;
            afficherPatient(reseau, id);
            break;
        case 6:
            if (!lireEntier("ID du patient", 1, INT_MAX, &id) ||
                !lireEntier("Nouvelle gravité", 1, NB_GRAVITES, &gravite) ||
                !lireHeure("Heure de réévaluation (HH:MM)", reseau->heure_actuelle, &heure))
                return;
            if (modifierGravite(hopital, id, gravite, heure))
                printf("Gravité mise à jour.\n");
            else
                printf("Ce patient n'est pas en attente ici.\n");
            break;
        case 7:
            afficherHistorique(hopital->historique);
            break;
        case 8: {
            Statistiques stats = calculerStatistiques(hopital);
            afficherStatistiques(&stats);
            break;
        }
        case 9: {
            char chemin[64];
            snprintf(chemin, sizeof chemin, "data/historique_%d.csv", hopital->id);
            if (exporterCSV(hopital->historique, chemin))
                printf("Historique exporté dans %s.\n", chemin);
            else
                printf("Échec de l'export dans %s.\n", chemin);
            break;
        }
        case 10:
            afficherHopitaux(reseau);
            break;
        case 11:
            printf("Nouvel hôpital\n");
            if (saisirHopital(reseau) == -1)
                return;
            break;
        case 12: {
            if (!lireEntier("ID de l'hôpital", 1, INT_MAX, &id))
                return;
            Hopital *selection = rechercherHopital(reseau, id);
            if (selection == NULL)
                printf("Hôpital inconnu.\n");
            else
                hopital = selection;
            break;
        }
        case 13: {
            Hopital *minimum = hopitalMoinsCharge(reseau, hopital);
            if (minimum == NULL)
                printf("Aucun autre hôpital.\n");
            else
                printf("  Autre hôpital le moins chargé : %s (ID %d)\n  En attente : %d\n",
                       minimum->nom, minimum->id, minimum->file.total);
            break;
        }
        case 14: {
            if (!lireEntier("ID du patient", 1, INT_MAX, &id))
                return;
            Hopital *destination = transfererPatient(hopital, id);
            if (destination == NULL)
                printf("Transfert refusé. Il faut un patient en attente ici et un hôpital moins chargé.\n");
            else
                printf("Transfert vers %s (hôpital %d).\n", destination->nom, destination->id);
            break;
        }
        case 15:
            if (hopital->nb_medecins == MAX_MEDECINS) {
                printf("Limite de %d médecins atteinte.\n", MAX_MEDECINS);
                break;
            }
            if (!saisirMedecin(nom))
                return;
            if (ajouterMedecin(hopital, nom)) {
                printf("Médecin %d ajouté.\n", hopital->nb_medecins);
                affecterPatients(hopital);
            } else {
                printf("Ajout du médecin refusé.\n");
            }
            break;
        }
    }
}

int main(void)
{
    Reseau reseau;
    initialiserReseau(&reseau);
    printf("EmergencyManagement — Urgences hospitalières\n");
    int nombre;
    if (!lireEntier("Nombre d'hôpitaux", 1, INT_MAX, &nombre))
        return 0;
    for (int i = 0; i < nombre; i++) {
        printf("\nHôpital %d sur %d\n", i + 1, nombre);
        if (saisirHopital(&reseau) != 1) {
            detruireReseau(&reseau);
            return 0;
        }
    }
    gererMenu(&reseau);
    detruireReseau(&reseau);
    return 0;
}
