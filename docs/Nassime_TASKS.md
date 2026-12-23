# Nassime — Médecins, consultations et console

Le [programme principal](../src/Nassime_main.c) coordonne la [gestion des médecins](../src/Nassime_medecins.c), les files, le réseau, la saisie et l'historique.

## Déroulement

1. `main` initialise le réseau. `saisirHopital` demande le nom et les médecins. `gererMenu` démarre au premier hôpital. Changer la sélection conserve l'heure du réseau. Le choix 0 et la fin de saisie conduisent à `detruireReseau`.
2. `initialiserMedecin` prépare une fiche libre. `ajouterMedecin` utilise la prochaine case du tableau et attribue l'ID correspondant en O(1). La limite est de dix médecins par hôpital.
3. `affecterPatients` parcourt les d médecins par ID croissant en O(d). Chaque médecin libre reçoit au plus un patient. Une inscription, un ajout de médecin, un transfert à destination, une réévaluation ou une fin de consultation déclenchent une tentative d'affectation.
4. `terminerConsultation` vérifie l'heure et le médecin, puis copie la consultation dans l'historique. Après succès, le médecin devient libre, son compteur augmente, la fiche patient est libérée et l'heure avance. La nouvelle affectation porte le coût à O(d).
5. `modifierGravite` cherche parmi les n patients en attente. En cas de changement, retirer avec l'ancienne gravité puis réinsérer avec la nouvelle en gardant l'arrivée. Coût maximal en O(n + d) avec l'affectation.

## À l'oral

Lancer `make test-doctors test-reseau`. Le premier test simule un refus d'ajout à l'historique, puis une réussite. Montrer pourquoi le médecin doit garder son patient après le refus. Le second test utilise les vrais modules. Expliquer pourquoi une arrivée en G1 ne remplace jamais un patient déjà en consultation.
