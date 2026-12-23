# EmergencyManagement

ENSA Al Hoceima · ID-1 Data Engineering · Structures de données et algorithmique avancée · C11

## Sujet et objectif

« Gestion des urgences hospitalières : ordonner les patients selon la gravité et l'heure d'arrivée, puis affecter les médecins disponibles. »

La console simule une journée dans plusieurs hôpitaux avec des données fictives. Chaque hôpital organise ses consultations. Quand une file s'allonge, l'utilisateur peut transférer un patient en attente vers un autre hôpital moins chargé.

## Compilation et exécution

Depuis la racine du projet, avec GCC et GNU Make, utiliser les commandes suivantes.

| Commande | Résultat |
|---|---|
| `make` | Compile `build/EmergencyManagement` en C11 avec `-Wall -Wextra -Wpedantic -g` |
| `make run` | Compile si nécessaire et lance la console |
| `make test` | Vérifie les en-têtes, les files, les médecins, l'historique, le réseau et la console |
| `make clean` | Retire les exécutables et les sorties des tests, conserve les exports dans `data/` |

## Répartition des tâches

| Guide | Fichiers dans `src/` | Responsabilités |
|---|---|---|
| [Mohamed](docs/Mohamed_TASKS.md) | `Mohamed_file_patients.c`, `Mohamed_reseau.c` | Inscription, files, recherche, hôpitaux et transferts |
| [Nassime](docs/Nassime_TASKS.md) | `Nassime_medecins.c`, `Nassime_main.c` | Médecins, affectation, fin de consultation, réévaluation, menu et horloge |
| [Marwa](docs/Marwa_TASKS.md) | `Marwa_saisie.c`, `Marwa_historique.c` | Saisie, validation, historique, statistiques et export CSV |

## Structures et fonctionnement

Les [types communs](include/hospital_types.h) décrivent les structures suivantes.

- `Reseau` relie les hôpitaux par une liste simplement chaînée. Le premier pointeur permet le parcours et le dernier permet l'ajout direct. Le réseau fournit le prochain ID patient et l'heure à tous les hôpitaux.
- Chaque `Hopital` possède cinq files doublement chaînées, de G1 (priorité maximale) à G5. Dans une file, l'arrivée la plus ancienne passe en premier. À heure égale, le plus petit ID passe en premier. Les deux liens permettent de retirer un patient connu sans chercher son prédécesseur.
- Le tableau de 10 médecins au maximum se parcourt par ID croissant. Un médecin libre prend la première personne prioritaire. Une nouvelle urgence ne coupe jamais une consultation en cours.
- La liste simple des consultations terminées reçoit chaque fiche en tête. Elle garde l'ID et le nom du patient, sa gravité, le médecin et les trois horaires.

Au démarrage, saisir le nombre d'hôpitaux, puis pour chacun son nom et 1 à 10 médecins. Le premier hôpital est sélectionné. Le bandeau rappelle son ID, son nom, l'heure et le nombre de patients en attente. Le choix 12 change la sélection. Le choix 5 cherche un patient dans tout le réseau.

L'horloge commence à 00:00. Inscription, réévaluation et fin de consultation demandent une heure entre 00:00 et 23:59. Elle peut rester identique. Seule une opération réussie la fait avancer. Une réévaluation conserve l'arrivée initiale.

Le choix 13 indique l'autre hôpital ayant le moins de patients en attente. En cas d'égalité, le plus petit ID gagne. Le choix 14 transfère à l'heure courante uniquement si la destination a **strictement moins** de patients en attente avant le départ. Le patient garde sa place selon son heure d'arrivée et son ID. Le programme tente aussitôt une affectation à destination.

## Exemple d'utilisation

1. Créer Centre avec Amal et Nord avec Yassine. À Centre, inscrire Imane en G2 à 09:05, Sara en G3 à 09:10 et Adam en G1 à 09:15 (choix 1). Imane est en consultation. Adam attend devant Sara.
2. Réévaluer Sara, ID 2, en G2 à 09:20 (choix 6). Transférer le patient 2 (choix 14). Yassine reçoit Sara à Nord à 09:20.
3. Sélectionner Nord, ID 2 (choix 12). Terminer la consultation du médecin 1 à 09:30 (choix 4). Les statistiques (choix 8) indiquent 10 minutes d'attente et 10 minutes de consultation.
4. Exporter (choix 9). La ligne de Sara est `2,1,2,550,560,570`. Quitter avec 0.

L'export remplace `data/historique_<ID de l'hôpital>.csv`. Les colonnes sont `patient_id,medecin_id,gravite,arrivee,debut,fin`. Les heures sont en minutes depuis minuit. Le programme ne recharge pas les données à la prochaine exécution.

## Complexités

H désigne le nombre d'hôpitaux, n le nombre de patients en attente dans l'hôpital étudié, d ses médecins et k ses consultations terminées. Pour le transfert, m est la taille de la file de gravité à destination et d′ le nombre de médecins à destination.

| Opération | Coût au pire | Justification |
|---|---|---|
| Ajouter un hôpital vide ou lire sa charge | O(1) | Dernier hôpital et compteur `file.total` |
| Chercher un hôpital, choisir le moins chargé ou afficher le réseau | O(H) | Un parcours, sans trier |
| Insérer une arrivée chronologique | O(1) | Ajout en queue, ID croissant |
| Extraire le patient prioritaire ou retirer un patient connu | O(1) | Au plus cinq têtes, puis mise à jour des liens |
| Chercher dans les files ou réinsérer en ordre | O(n) | Parcours séquentiel |
| Chercher dans un hôpital | O(n + d + k) | Files, médecins puis historique |
| Chercher dans le réseau | O(H + N) | N patients tous états confondus, au plus 10 médecins par hôpital |
| Affecter ou terminer puis réaffecter | O(d) | Parcours du tableau, ajout en tête de l'historique |
| Réévaluer et tenter l'affectation | O(n + d) | Recherche, réinsertion éventuelle et affectation |
| Transférer et tenter l'affectation | O(n + H + m + d′) | Recherche à la source, choix, retrait constant, insertion et affectation |
| Calculer les statistiques | O(d + k) | Compteur d'attente, médecins et un parcours de l'historique |
| Afficher ou exporter l'historique | O(k) | Une ligne par consultation |

## Gestion de la mémoire

Une seule file possède le patient en attente. Un transfert déplace le même nœud. Après extraction, un seul médecin possède le patient. Si la copie dans l'historique échoue, le médecin garde son patient et l'heure et les compteurs restent inchangés. Sinon, le médecin libère la fiche patient après avoir effacé sa référence. À la sortie, même en fin de saisie, le programme libère les patients restants, les historiques puis les hôpitaux.
