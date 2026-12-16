# Marwa — Console et historique

Branche `feature/console-app`. Tu pilotes l'application et produis les résultats de la journée.

## Fichiers

- [Contrats de saisie et démarrage](../include/Marwa_saisie.h), [contrats d'historique](../include/Marwa_historique.h).
- `src/Marwa_main.c`, `src/Marwa_saisie.c`, `src/Marwa_historique.c`.
- `tests/Marwa_test_historique.c`, [recette](../tests/Marwa_test_integration.txt), `tests/stubs/Marwa_app_stubs.c`, `docs/Marwa_TASKS.md`.

## Parcours

Revoir chaînes, conversions et structures (ch. 0), listes (5), fichiers (8), lecture d'une table (9) et coût des parcours (3). Les pistes d'exercices figurent dans le [README](../README.md).

- [ ] `lireEntier` vérifie les bornes et toute la ligne. `lireNom` refuse un nom blanc ou trop long. Utiliser `fgets` et des conversions contrôlées. Reprendre après une erreur, quitter proprement sur fin de flux. Aucune lecture clavier hors console.
- [ ] `convertirHeure` valide HH:MM et produit des minutes. `lireHeure` respecte le minimum. `saisirPatient` produit une saisie sans ID, `saisirMedecin` un nom. Sur échec, ne pas écraser la sortie.
- [ ] Dans `int main(void)`, organiser `initialiserHopital`, la saisie des médecins, `gererMenu` et `fermerHopital`. Utiliser les services de Mohamed et Nassime. Après inscription réussie seulement, appeler l'affectation. Tester aussi une interruption au démarrage.
- [ ] `ajouterConsultation` copie une fiche en tête et signale un échec sans modifier la liste. `afficherHistorique` montre les horaires. `detruireHistorique` rend la liste vide.
- [ ] `calculerStatistiques` produit les effectifs par état dans l'index et les résultats des seules fiches terminées. Attente = début − arrivée, durée = fin − début. Sans fiche, mesures à zéro. `afficherStatistiques` indique les unités. `exporterCSV` écrit en minutes entières selon la recette et signale toute erreur.

## Validation et oral

Lancer `make check-console`. Après le socle, `make app-stub` puis `./build/Marwa_console` avec un seul médecin fictif. Les inscriptions sont volontairement refusées. Pour l'historique, `make test-history` fonctionne sans les autres modules. Valider les assertions, le refus d'un chemin de répertoire, puis la recette complète avec `make app`.

Pourquoi copier une fiche plutôt que conserver le patient ? Pourquoi séparer saisie et validation d'un événement ? Montrer à Nassime le retour en cas d'échec et à Mohamed le chemin de fermeture.
