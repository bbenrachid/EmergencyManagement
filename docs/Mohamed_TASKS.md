# Mohamed — Files de patients et réseau

Les fonctions de [gestion des files](../src/Mohamed_file_patients.c) et du [réseau](../src/Mohamed_reseau.c) partagent les types de [hospital_types.h](../include/hospital_types.h).

## Files de priorité

1. `initialiserFiles` met à zéro les cinq files. `verifierFiles` contrôle les extrémités, les liens, les compteurs, les états et l'ordre en O(n) pour n patients en attente.
2. `enregistrerPatient` vérifie la saisie, alloue une fiche puis appelle `insererPatient`. L'heure et le prochain ID du réseau changent seulement après insertion. Une arrivée normale va directement en queue en O(1).
3. `retirerPatient` relie les deux voisins, ajuste les extrémités et isole la fiche en O(1). `extrairePrioritaire` examine au plus cinq têtes, de G1 à G5. Une réinsertion peut parcourir une file entière en O(n).
4. `rechercherEnAttente` donne l'adresse à déplacer. `rechercherPatient` copie le résultat pour l'affichage. Le parcours des files, des d médecins et des k fiches terminées coûte O(n + d + k).

## Réseau et transfert

`ajouterHopital` relie le dernier hôpital au nouveau en O(1). `rechercherHopital` et `hopitalMoinsCharge` parcourent au plus H hôpitaux. Pour le minimum, ignorer la source et comparer les compteurs `file.total`, puis les ID en cas d'égalité.

`transfererPatient` retrouve le patient en attente et vérifie la charge avant le retrait. La même fiche rejoint la bonne file à destination. En cas de refus d'insertion, elle reprend sa place à la source. Après succès, les médecins disponibles prennent les patients prioritaires. Coût maximal en O(n + H + m + d′) pour m patients dans la file visée et d′ médecins à destination.

`detruireReseau` garde le lien suivant avant de libérer chaque hôpital, ses patients et son historique.

## À l'oral

Avec `make test-queue test-reseau`, suivre le retrait du milieu puis la réinsertion de l'ID 4 entre 3 et 5 à la même heure. Expliquer pourquoi connaître l'adresse permet un retrait constant alors que retrouver cette adresse peut demander un parcours.
