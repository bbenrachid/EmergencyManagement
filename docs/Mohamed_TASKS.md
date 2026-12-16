# Mohamed — Files et index

Branche `feature/patient-queue`. Tu fournis les opérations sur les patients. Nassime décide quand changer une gravité et Marwa déclenche l'affectation après inscription.

## Fichiers

- [Contrats des files](../include/Mohamed_file_patients.h) et [contrats de l'index](../include/Mohamed_hachage.h) pour les signatures exactes.
- `src/Mohamed_file_patients.c`, `src/Mohamed_hachage.c`.
- `tests/Mohamed_test_file_patients.c`, `tests/Mohamed_test_hachage.c`, `docs/Mohamed_TASKS.md`.

## Parcours

Revoir les structures et pointeurs (ch. 0), les listes (5), les files (6), la comparaison de clés (4), puis le hachage (9). Justifier chaque coût avec le ch. 3. Les numéros du TD-TP3 restent à vérifier selon le [README](../README.md).

- [ ] Sur une file vide puis à un élément, définir ce que doivent valoir les liens. `initialiserFiles` prépare les cinq niveaux. `verifierFiles` donne 1 si tous les invariants sont respectés, 0 sinon.
- [ ] `insererPatient` reçoit une fiche valide détachée et signale son insertion. Comparer aussi les ID à heure égale. `afficherFiles` présente les fiches dans l'ordre de passage, heures HH:MM.
- [ ] `retirerPatient` détache un membre connu. `extrairePrioritaire` rend une adresse ou NULL. Contrôler tête, milieu, fin et dernier élément. Aucune de ces fonctions ne libère la fiche.
- [ ] `enregistrerPatient` transforme une saisie valide en fiche unique ou renvoie NULL. Garantir l'absence d'effet sur échec, y compris mémoire. `detruirePatients` assure la fermeture selon l'étape.
- [ ] Étape 2, `initialiserIndex` prépare les cases. `ajouterIndex` signale le transfert de propriété. `rechercherPatient` renvoie une adresse empruntée ou NULL. `detruireIndex` libère les cellules et les fiches. Relier inscription et destruction à l'index.

## Validation et oral

Lancer `make check-queue`, puis `make ETAPE=1 test-queue`. Ensuite `make test-hash` et `make test-queue`. Aucun module externe requis. Vérifier les collisions 1, 102, 203, le doublon refusé, les trois états et un échec d'allocation. Terminer quand les assertions passent et la fermeture ne laisse aucune fiche allouée.

Pourquoi deux patients de même heure ne sont-ils pas interchangeables ? Pourquoi la recherche peut-elle être linéaire ? Montrer à Nassime comment reconnaître une fiche détachée et à Marwa quand l'adresse cesse d'être valide.
