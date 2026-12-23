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
            printf("Hôpital %d (%s) | Patient %d | %s | G%d | %02d:%02d | %s\n",
                   h->id, h->nom, id, patient.nom, patient.gravite,
                   patient.heure_arrivee / 60, patient.heure_arrivee % 60, etats[patient.etat]);
            return;
        }
    }
    printf("Patient introuvable dans le réseau.\n");
}

static void afficherMenu(const Hopital *hopital)
{
    int heure = hopital->reseau->heure_actuelle;
    printf("\n=== Hôpital %d : %s | %02d:%02d | En attente : %d ===\n",
           hopital->id, hopital->nom, heure / 60, heure % 60, hopital->file.total);
    printf(" 1. Enregistrer un patient\n"
           " 2. Afficher les files d'attente\n"
           " 3. Afficher les médecins\n"
           " 4. Terminer une consultation\n"
           " 5. Rechercher un patient dans le réseau\n"
           " 6. Modifier la gravité\n"
           " 7. Consulter l'historique\n"
           " 8. Afficher les statistiques\n"
           " 9. Exporter l'historique en CSV\n"
           "10. Afficher les hôpitaux\n"
           "11. Ajouter un hôpital\n"
           "12. Sélectionner un hôpital\n"
           "13. Trouver l'autre hôpital le moins chargé\n"
           "14. Transférer un patient en attente\n"
           "15. Ajouter un médecin\n"
           " 0. Quitter\n");
}

static void gererMenu(Reseau *reseau)
{
    Hopital *hopital = reseau->tete;
    int choix, id, heure, gravite;
    char nom[NOM_MAX];

    while (1) {
        afficherMenu(hopital);
        if (!lireEntier("Choix", 0, 15, &choix) || choix == 0)
            return;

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
                printf("Hôpital %d : %s | En attente : %d\n",
                       minimum->id, minimum->nom, minimum->file.total);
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
        if (saisirHopital(&reseau) != 1) {
            detruireReseau(&reseau);
            return 0;
        }
    }
    gererMenu(&reseau);
    detruireReseau(&reseau);
    return 0;
}
