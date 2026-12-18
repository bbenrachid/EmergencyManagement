# EmergencyManagement

ENSA Al Hoceima · ID-1 Data Engineering · Structures de données et algorithmes avancés · C11

> Classer les patients par gravité et heure d’arrivée, puis les affecter aux médecins disponibles.

La simulation couvre une journée avec des données fictives. Chaque membre doit pouvoir expliquer l’ordre de prise en charge, le coût des opérations et la gestion de la mémoire.

## Répartition des tâches

| Guide et branche | Responsabilités | Sources dans `src/` |
|---|---|---|
| [Mohamed](docs/Mohamed_TASKS.md) · `feature/patient-queue` | Inscription, files de priorité des patients et table de hachage | `Mohamed_file_patients.c`, `Mohamed_hachage.c` |
| [Nassime](docs/Nassime_TASKS.md) · `feature/doctor-assignment` | Gestion des médecins, affectation, fin de consultation, réévaluation et fonction principale | `Nassime_medecins.c`, `Nassime_main.c` |
| [Marwa](docs/Marwa_TASKS.md) · `feature/console-app` | Saisie et validation des données, historique des consultations, statistiques et export CSV | `Marwa_saisie.c`, `Marwa_historique.c` |

Les [types communs](include/hospital_types.h) sont indépendants des modules. Les en-têtes dans `include/` précisent les entrées et sorties. [Marwa_saisie.h](include/Marwa_saisie.h) déclare aussi les fonctions de démarrage, de menu et de fermeture de Nassime. Le programme principal coordonne les trois modules. Les médecins utilisent les files puis, à l’étape 2, l’index et l’historique. L’historique se teste séparément.

Les fichiers individuels portent le prénom du responsable suivi de `_`. Toute modification des contrats communs se décide en équipe. Les assertions et scénarios figurent dans `tests/`, les doublures dans `tests/stubs/`, les exécutables dans `build/` et les exports dans `data/`.

## Étapes et critères de réussite

La fonction principale et la table de hachage restent à implémenter. Leur absence empêche respectivement de lier les applications et les tests qui utilisent l’index.

1. **Socle obligatoire.** Réussir `make ETAPE=1 test app`. Saisir les médecins au démarrage, attribuer les identifiants des patients, afficher les files et les médecins. Respecter l’horloge manuelle lors des affectations et fins de consultation. Une saisie invalide laisse l’état intact. Libérer toute la mémoire à la fermeture.
2. **Extensions obligatoires.** Réussir `make test app`. Démontrer la recherche dans les trois états, la réévaluation, l’historique, les statistiques et l’export CSV. Un échec ne laisse aucune modification partielle.
3. **Extensions facultatives.** Après les deux étapes obligatoires, vérifier chaque option par un exemple reproductible et relancer les tests. Les options sont le tri fusion des attentes, les alertes d’attente prolongée et la sauvegarde avec restauration complète.

Utiliser la console et la bibliothèque standard C. Le projet exclut la simulation automatique d’une journée, les absences, la planification avancée, les tas, les arbres de recherche, la programmation dynamique, le redimensionnement de la table, les bancs d’essai, les bases de données et les interfaces graphiques.

## Règles communes

- L’horloge démarre à 00:00. Chaque inscription, fin de consultation ou réévaluation fournit une heure HH:MM, stockée en minutes depuis minuit (0 à 1439). Accepter les heures identiques et refuser les retours en arrière. Seuls les événements acceptés modifient l’heure. La consultation des données et l’export la préservent.
- Trier par gravité croissante (G1 prioritaire, G5 en dernier), puis par arrivée et identifiant. Les identifiants commencent à 1 et progressent à chaque inscription réussie. Chaque patient en attente appartient à une seule file d’indice `gravite - 1`.
- Les cinq files doublement chaînées suivent l’ordre FIFO pour les arrivées chronologiques. Vérifier heure et identifiant avant un ajout direct en queue. La réévaluation conserve l’arrivée et peut imposer une insertion en tête ou au milieu. Extraire de G1 à G5. Maintenir tête, queue, taille et total cohérents. Les deux extrémités d’une file vide et les deux liens d’un patient détaché valent `NULL`.
- Saisir au démarrage 1 à 10 médecins interchangeables par identifiant croissant. Nassime appelle `affecterPatients` après chaque inscription, fin ou réévaluation réussie. Les consultations commencent à l’heure courante. Ne jamais interrompre une consultation ni remplacer son patient. Seuls les patients en attente peuvent changer de gravité.
- Utiliser 101 cases fixes et `id % TAILLE_HACHAGE`. Résoudre les collisions par chaînage externe indépendant des files. Refuser les doublons. Le patient reste accessible pendant et après la consultation.

## Mémoire et échecs

Nassime initialise un nouvel `Hopital` et les modules actifs. Mohamed alloue chaque patient une fois. Une inscription refusée préserve le prochain identifiant et l’heure sans laisser de fiche partielle. L’extraction détache sans libérer. La console emprunte les pointeurs.

**Étape 1.** La file possède le patient en attente puis transfère cette responsabilité au médecin. À la fin réussie, Nassime efface la référence du médecin et libère le patient. À la fermeture, il appelle `detruirePatients` pour libérer une seule fois chaque patient en attente ou en consultation.

**Étape 2.** Mohamed gère l’allocation jusqu’au succès de `ajouterIndex`. L’index devient seul propriétaire. Files et médecins empruntent la même adresse. Le patient terminé reste dans l’état `TERMINE`. L’historique possède des nœuds distincts contenant des copies. Si l’ajout échoue, conserver la consultation active, l’heure, la file et les compteurs. À la fermeture, `detruirePatients` efface les références et appelle une fois `detruireIndex`. Nassime appelle aussi `detruireHistorique`.

## Complexité

Soient n patients inscrits, d médecins, k consultations terminées et α = n / 101. Une file contient au plus n patients.

| Opération | Liste simple triée initiale | Architecture actuelle |
|---|---|---|
| Insertion | O(n) au pire | O(1) pour des arrivées chronologiques à identifiants croissants, O(n) au pire en réinsertion |
| Extraction prioritaire | O(1) | O(1) avec cinq niveaux fixes |
| Retrait d’un membre connu | O(n) sans prédécesseur connu | O(1) grâce aux deux liens |
| Recherche par identifiant | O(n) | O(1 + α) en moyenne si les clés sont bien réparties, O(n) au pire |

La recherche reste constante en moyenne si la charge reste maîtrisée. L’insertion exclut le contrôle des doublons dans l’index. L’affectation coûte O(d) car les médecins sont déjà ordonnés. Les statistiques de l’historique coûtent O(k), le décompte par état O(101 + n) et le parcours des médecins O(d). Ces accès exigent un lien supplémentaire par patient, des nœuds de hachage et davantage d’invariants à vérifier.

## Compilation et tests

À la racine, avec GCC et GNU Make, lancer `make help`, `make check-contracts` et `make check-scaffold`. Ces vérifications portent sur les signatures et la syntaxe. Pour cibler un groupe, utiliser `check-queue`, `check-doctors` ou `check-console`.

| Commande | Objectif |
|---|---|
| `make clean` | Nettoyer les produits de compilation |
| `make ETAPE=1 test-queue test-doctors` | Tester le socle sans index ni historique |
| `make test-queue test-hash` | Vérifier les files, l’inscription indexée et les collisions |
| `make test-doctors test-history` | Tester les médecins avec doublures et l’historique avec données locales |
| `make app-stub` | Compiler la console isolée |
| `make ETAPE=1 app` ou `make app` | Compiler puis lancer `./build/EmergencyManagement` sans doublures |
| `make test` | Exécuter les quatre suites |

Par défaut, `ETAPE=2`. Protéger les appels et définitions propres aux extensions par `#if ETAPE == 2`. Une référence indéfinie signale une définition manquante à l’édition des liens. Après les tests isolés, suivre la [recette d’intégration](tests/Marwa_test_integration.txt).

## Console et démonstration

L’étape 1 propose les choix 1 à 4 et 0. L’étape 2 utilise le menu complet en français.

```text
============= EmergencyManagement =============
 1. Enregistrer un patient
 2. Afficher les patients en attente
 3. Afficher les médecins
 4. Terminer une consultation
 5. Rechercher un patient par ID
 6. Réévaluer la gravité d'un patient
 7. Afficher l'historique
 8. Afficher les statistiques
 9. Exporter l'historique (CSV)
 0. Quitter
===============================================
```

1. Enregistrer Amal (1) et Yassine (2). À 09:05, affecter immédiatement Imane (1, G2) puis Adam (2, G2).
2. Sara (3, G2) attend depuis 09:10. Youssef (4, G1) arrive à 09:25 et passe devant elle.
3. À 09:30, Amal termine avec Imane et reçoit automatiquement Youssef. Rechercher Sara par identifiant et la réévaluer en G1 à 09:30. Son arrivée reste fixée à 09:10.
4. Vérifier une consultation terminée, deux en cours et un patient en attente. Imane a attendu 0 minute et sa consultation a duré 25 minutes. Exporter vers `data/historique.csv`.

Pour les files seules, insérer les quatre arrivées sans médecins, affectation ni réévaluation. Avant extraction, l’ordre attendu est Youssef, Imane, Adam, Sara (4, 1, 2, 3).

## Collaboration Git

En SSH, cloner avec `git clone git@github.com:bbenrachid/EmergencyManagement.git` puis lancer `cd EmergencyManagement`, ou utiliser le dépôt local existant.

1. Vérifier `git status -sb` et sauvegarder le travail local. Exécuter uniquement la ligne correspondant à sa branche.
   ```sh
   branch=feature/patient-queue       # Mohamed
   branch=feature/doctor-assignment   # Nassime
   branch=feature/console-app         # Marwa
   ```
2. Intégrer le socle commun et discuter des conflits en équipe.
   ```sh
   git fetch origin
   git switch "$branch"
   git merge --ff-only "origin/$branch"
   git merge origin/main
   make check-scaffold
   ```
3. Implémenter les fonctions, lancer les tests du guide et vérifier `git diff`. Pour les sources existantes, utiliser par exemple les commandes suivantes.
   ```sh
   git add -p -- src/
   git diff --cached
   git commit -m "Compléter le module"
   git push origin "$branch"
   ```
4. Ouvrir une demande de fusion vers `main` sur GitHub, indiquer les tests exécutés et demander une relecture.

## Références du cours

Les chapitres couvrent les bases du C (0), la récursivité et le tri fusion facultatif (2), la complexité (3), le tri et la recherche (4), les listes chaînées (5), les files (6), les fichiers (8) et les tables de hachage (9).

Conserver les notes sur les listes et les TD-TP dans le dossier privé du cours. Vérifier le PDF original du TD-TP3 avant de citer les exercices 10, 13 et 15 sur les listes ou 8 sur le tri fusion. Ces références restent à confirmer car les supports sont hors du dépôt.
