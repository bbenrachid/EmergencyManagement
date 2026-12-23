# Marwa — Saisie, historique et statistiques

La [saisie](../src/Marwa_saisie.c) valide les données. L'[historique](../src/Marwa_historique.c) conserve les consultations terminées dans chaque hôpital.

## Validation

- `lireEntier` vérifie les chiffres et les bornes. Avant de multiplier par dix, `convertirEntier` vérifie que le résultat tient dans un entier. `lireNom` refuse un nom blanc ou trop long. Lire une ligne de L caractères coûte O(L).
- `convertirHeure` transforme HH:MM en minutes par le calcul 60 × heures + minutes. `lireHeure` refuse une heure antérieure à l'horloge commune. `saisirPatient` et `saisirMedecin` transmettent les données après validation. En fin de saisie, la console reprend la main pour libérer la mémoire.

## Historique et mesures

`ajouterConsultation` alloue une copie en tête en O(1). Une allocation refusée laisse la liste intacte. Le nom et l'ID restent disponibles après libération du patient.

`calculerStatistiques` lit le total des files, compte les médecins occupés puis parcourt une fois les k consultations terminées. Avec d médecins, le coût est O(d + k). Les effectifs par médecin et par gravité portent sur les consultations terminées. L'attente vaut début moins arrivée. La durée vaut fin moins début. La première fiche initialise le minimum et le maximum. Sans fiche, les mesures restent à zéro.

`afficherHistorique`, `exporterCSV` et `detruireHistorique` coûtent chacun O(k). L'affichage utilise HH:MM et l'export des minutes entières. La fiche la plus récente apparaît en premier.

## À l'oral

Lancer `make test-history test-console`. Expliquer les attentes de 5 et 10 minutes du test, soit 7,5 minutes en moyenne. Dans le scénario console, lire `build/data/historique_2.csv` et montrer pourquoi le transfert de Sara conserve ses 10 minutes d'attente.
