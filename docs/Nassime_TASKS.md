# Nassime — Médecins, affectation et fonction principale

Branche `feature/doctor-assignment`. Tu gères le passage de l'attente à la consultation, sa fin et la réévaluation.

## Fichiers

- `src/Nassime_main.c`, [contrats de démarrage et du menu](../include/Marwa_saisie.h).

- [Signatures et retours](../include/Nassime_medecins.h), `src/Nassime_medecins.c`.
- `tests/Nassime_test_medecins.c`, `tests/stubs/Nassime_queue_fixture.h`, `tests/stubs/Nassime_file_queue_stub.c`.
- `docs/Nassime_TASKS.md`.

## Parcours

Revoir tableaux, structures et pointeurs (ch. 0), coût d'un parcours (3), listes et files (5 et 6), puis recherche par clé (4 et 9). Voir les [références du cours](../README.md) avant de citer un exercice.

- [ ] Dans `int main(void)`, organiser `initialiserHopital`, la saisie des médecins, `gererMenu` et `fermerHopital`. Utiliser les services de Mohamed et Marwa. Après inscription réussie seulement, appeler l'affectation. Tester aussi une interruption au démarrage.
- [ ] `initialiserMedecin` reçoit ID et nom et prépare un médecin libre. `ajouterMedecin` reçoit le nom et garantit les ID croissants. Renvoyer 0 en cas de refus. Vérifier la limite de dix.
- [ ] `afficherMedecins` distingue médecin libre et occupé, sans lire une fiche absente. `affecterPatients` renvoie le nombre d'affectations à l'heure courante. Tester file vide et équipe entièrement occupée.
- [ ] `terminerConsultation` reçoit ID et heure. Refuser un médecin libre ou inconnu. Sur succès, compter la fin et tenter une affectation. Respecter la libération propre à l'étape 1.
- [ ] Étape 2, utiliser `ajouterConsultation` de Marwa. Une fiche refusée laisse toute la consultation intacte. L'index garde le patient terminé.
- [ ] `modifierGravite` reçoit ID patient, nouvelle gravité et heure. Réserver le changement aux patients en attente. Utiliser `rechercherPatient`, `retirerPatient` et `insererPatient` de Mohamed. Garantir l'arrivée initiale et l'affectation automatique sur succès.

## Validation et oral

Lancer `make check-console` et `make check-doctors`, puis `make ETAPE=1 test-doctors` et enfin `make test-doctors`. L'ancien nom `test-doctors-stub` reste disponible. Le scénario impose les réponses de `extrairePrioritaire` et simule un refus d'historisation. Il ne vérifie pas le tri. Valider les deux suites puis refaire la démonstration avec les vrais modules.

Pourquoi affecter en O(d) ? Que devient le patient si l'historique manque de mémoire ? Expliquer à Mohamed les préconditions du retrait et à Marwa quelles opérations déclenchent déjà l'affectation.
