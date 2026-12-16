# EmergencyManagement

ENSA Al Hoceima · ID-1 Data Engineering · Structures de données et algorithmique avancée · C11

**Consigne du professeur**
« Gestion des urgences hospitalières : Ordonner les patients selon la gravité et l’heure d’arrivée, puis affecter les médecins disponibles. »

**Choix de l'équipe**
Simulation pédagogique sur une journée, avec des données fictives. Le but est de justifier l'ordre de passage, le coût des opérations et la durée de vie des données.

**État du dépôt**
Les types, contrats, contrôles de compilation, jeux d'essai et doublures sont prêts. Les trois étudiants écrivent et expliquent les fonctions de `src/`. Aucun résultat fonctionnel n'est acquis.

## Étapes et critères de fin

| Étape | Quand peut-on la valider ? |
|---|---|
| 1, obligatoire | `make ETAPE=1 test app` réussit. Au clavier, les médecins sont saisis au démarrage, les patients reçoivent un ID, les files et médecins s'affichent, les affectations et fins respectent l'horloge. Une saisie invalide ne change rien et la sortie libère la mémoire. |
| 2, obligatoire | `make test app` réussit. La démonstration vérifie la recherche dans les trois états, le reclassement, l'historique, les statistiques et le CSV. Les échecs ne laissent aucune opération partielle. |
| 3, facultative | Après les deux étapes obligatoires, valider séparément chaque option retenue sur un exemple vérifiable, puis rejouer les tests existants. Options possibles : tri fusion des attentes, alertes d'attente prolongée, sauvegarde et restauration complètes. |

Le périmètre se limite à la console et à la bibliothèque standard C. Pas de simulation automatique de journée, de gestion des absences, de planification avancée, de tas, d'arbre de recherche, de programmation dynamique, de redimensionnement, de banc de performances, de base de données ou d'interface graphique.

## Organisation

[Les types partagés](include/hospital_types.h) sont indépendants des modules. Chaque en-tête de `include/` fixe les entrées et sorties du fichier correspondant dans `src/`. Le point d'entrée appartient à Marwa. Les assertions et scénarios sont dans `tests/`, les doublures dans `tests/stubs/`, les sorties de compilation dans `build/` et l'export dans `data/`.

| Guide et branche | Responsabilité | Dépendances |
|---|---|---|
| [Mohamed](docs/Mohamed_TASKS.md) · `feature/patient-queue` | Inscription, files et index | Types communs |
| [Nassime](docs/Nassime_TASKS.md) · `feature/doctor-assignment` | Médecins, affectation, fin et réévaluation | Files, puis index et historique |
| [Marwa](docs/Marwa_TASKS.md) · `feature/console-app` | Console, cycle de vie, historique, statistiques et export | Console reliée aux deux autres modules. Historique indépendant. |

Les fichiers individuels commencent par le prénom suivi de `_`. Toute évolution des contrats partagés se décide ensemble.

## Règles communes

- **Temps.** L'horloge manuelle commence à 00:00. Chaque inscription, fin ou réévaluation propose une heure HH:MM, stockée en minutes de 0 à 1439. L'égalité est permise, le recul interdit. Seul un événement accepté valide l'heure. Consulter ou exporter ne fait pas avancer le temps.
- **Ordre.** Comparer par gravité, heure d'arrivée puis ID croissants. G1 passe avant G5. Les ID positifs commencent à 1 et augmentent à chaque inscription réussie. Un patient en attente figure dans une seule file, à l'indice `gravite - 1`.
- **Files.** Cinq files doublement chaînées ordonnées, FIFO pour les arrivées chronologiques. Vérifier le couple (arrivée, ID) avant tout ajout direct en queue. Une réévaluation conserve l'arrivée et peut exiger une insertion en tête ou au milieu. Extraction de G1 à G5. Maintenir tête, queue, taille et total. Une file vide a deux extrémités NULL, un patient détaché a deux liens NULL.
- **Médecins.** De 1 à 10 au démarrage, interchangeables, rangés par ID croissant dès la création. La console appelle `affecterPatients` après inscription réussie. Nassime le fait après une fin ou une réévaluation réussie. Chaque consultation commence à l'heure courante. Aucun remplacement d'un patient en cours. Seul un patient en attente peut changer de gravité.
- **Index.** 101 cases fixes, indice `id % TAILLE_HACHAGE`. Les collisions utilisent une liste externe de cellules, indépendante des liens des files. Refuser tout ID déjà présent. Le même patient reste accessible en consultation et après sa fin.

## Mémoire et erreurs

Marwa initialise un `Hopital` vierge, puis appelle les initialisations des modules actifs. Mohamed alloue une seule fiche par inscription. En cas d'échec, aucune inscription partielle, aucun changement d'ID ou d'heure. L'extraction détache sans libérer. Les pointeurs renvoyés à la console sont empruntés.

**Étape 1.** La file possède le patient en attente, puis le médecin en devient responsable. Nassime libère la fiche à la fin validée après avoir retiré la référence du médecin. À la fermeture, Marwa appelle `detruirePatients` pour libérer les patients encore en file ou en consultation, chacun une fois.

**Étape 2.** Dès que `ajouterIndex` réussit, l'index est l'unique propriétaire. Avant ce transfert, Mohamed reste responsable de toute allocation refusée. Files et médecins empruntent la même adresse. Une fin réussie laisse la fiche à l'état `TERMINE`. L'historique possède ses propres nœuds, avec des valeurs copiées. Si l'ajout échoue, conserver consultation, heure, file et compteurs. À la fermeture, `detruirePatients` détache les références puis appelle `detruireIndex` une seule fois. Marwa appelle aussi `detruireHistorique`.

## Coûts

On note n le nombre de patients enregistrés, d celui des médecins, k celui des consultations terminées et α = n / 101. La longueur d'une file est au plus n.

| Opération | Ancienne liste simple triée | Nouvelle architecture |
|---|---|---|
| Insérer dans la file | O(n) au pire | O(1) si arrivées chronologiques et ID croissants, O(n) au pire pour reclasser |
| Extraire le premier | O(1) | O(1), cinq niveaux fixes |
| Retirer un membre connu | O(n) sans prédécesseur connu | O(1) grâce aux deux liens |
| Rechercher par ID | O(n) séquentiel | O(1 + α) en moyenne si bonne répartition, O(n) au pire |

Le coût moyen de recherche reste constant seulement si la charge est maîtrisée. L'insertion en file ne comprend pas le contrôle des doublons de l'index. L'affectation coûte O(d) car les médecins sont déjà ordonnés. Les mesures sur l'historique coûtent O(k), le décompte par état O(101 + n) et le parcours des médecins O(d). Le gain en accès exige un lien supplémentaire par patient, des cellules d'index et davantage d'invariants à vérifier.

## Compilation et essais

Depuis la racine avec GCC et GNU Make, utiliser `make help`, puis `make check-contracts` et `make check-scaffold`. Ces contrôles vérifient les signatures et la syntaxe sans exécuter les algorithmes. Les cibles `check-queue`, `check-doctors` et `check-console` limitent le contrôle à un groupe.

| Commande après implémentation | Résultat attendu |
|---|---|
| `make ETAPE=1 test-queue test-doctors` | Socle sans hachage ni historique |
| `make test-queue test-hash` | Files, inscription indexée et collisions |
| `make test-doctors test-history` | Médecins avec doublures, historique avec données locales |
| `make ETAPE=1 app` ou `make app` | Lancer `./build/EmergencyManagement` sans doublures |
| `make test` puis `make clean` | Quatre suites, puis nettoyage des sorties de compilation |

Par défaut `ETAPE=2`. Isoler les appels et définitions propres aux extensions avec `#if ETAPE == 2`. Une référence indéfinie indique une fonction manquante. Les essais isolés ne remplacent pas le [scénario intégré](tests/Marwa_test_integration.txt).

## Console et démonstration

À l'étape 1, proposer uniquement 1 à 4 et 0. À l'étape 2, proposer le menu complet.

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

1. Saisir Amal (1) et Yassine (2). À 09:05, Imane (ID 1, G2) et Adam (ID 2, G2) sont affectés immédiatement, dans cet ordre.
2. Sara (ID 3, G2) attend dès 09:10. Youssef (ID 4, G1) arrive à 09:25 et passe devant elle.
3. À 09:30, Amal termine avec Imane et reçoit Youssef. Rechercher Sara par ID puis la passer en G1 à 09:30. Elle attend toujours depuis 09:10.
4. Vérifier une fiche terminée, deux consultations en cours et une attente. Imane a attendu 0 minute et sa consultation a duré 25 minutes. Exporter vers `data/historique.csv`.

**Files seules.** Sans médecin ni affectation, insérer les quatre arrivées initiales. Avant toute extraction et sans réévaluation, l'ordre est Youssef, Imane, Adam, Sara (4, 1, 2, 3).

## Collaboration Git

Accès SSH requis. Pour une première copie, utiliser `git clone git@github.com:bbenrachid/EmergencyManagement.git` puis `cd EmergencyManagement`. Sinon conserver la copie existante.

1. Vérifier `git status -sb`. Sauvegarder le travail local avant de changer de branche. Choisir **une** ligne selon le guide.
   ```sh
   branche=feature/patient-queue       # Mohamed
   branche=feature/doctor-assignment   # Nassime
   branche=feature/console-app         # Marwa
   ```
2. Intégrer le socle sur sa branche existante. En cas de conflit, se concerter avant de poursuivre.
   ```sh
   git fetch origin
   git switch "$branche"
   git merge --ff-only "origin/$branche"
   git merge origin/main
   make check-scaffold
   ```
3. Écrire ses fonctions et exécuter les commandes de son guide. Vérifier `git diff`. Exemple pour une modification de source sur sa branche.
   ```sh
   git add -p -- src/
   git diff --cached
   git commit -m "Compléter le module"
   git push origin "$branche"
   ```
4. Sur GitHub, ouvrir une demande de fusion de sa branche vers `main`. Indiquer les essais exécutés et demander une relecture.

## Repères du cours

Ch. 0, bases du C · 2, récursivité et tri fusion facultatif · 3, complexité · 4, tri et recherche · 5, listes chaînées · 6, files · 8, fichiers · 9, hachage.

Le mémo sur les listes et les TD-TP restent dans le dossier privé du cours. Pistes du TD-TP3 à confirmer sur le PDF avant citation : exercices 10, 13 et 15 pour les listes, 8 pour le tri fusion. Les supports originaux ne sont pas dans ce dépôt.
