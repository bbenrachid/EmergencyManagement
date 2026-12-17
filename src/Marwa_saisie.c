#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Marwa_saisie.h"

#define LIGNE_MAX 128

static int lireLigne(const char *invite, char ligne[LIGNE_MAX])
{
    printf("%s : ", invite);
    fflush(stdout);

    if (fgets(ligne, LIGNE_MAX, stdin) == NULL) {
        printf("\nFin de la saisie.\n");
        return -1;
    }

    char *fin = strchr(ligne, '\n');
    if (fin == NULL && !feof(stdin)) {
        int c = getchar();
        while (c != '\n' && c != EOF)
            c = getchar();
        printf("Ligne trop longue.\n");
        return 0;
    }

    if (fin != NULL)
        *fin = '\0';

    size_t longueur = strlen(ligne);
    if (longueur > 0 && ligne[longueur - 1] == '\r')
        ligne[longueur - 1] = '\0';

    return 1;
}

static int estEspace(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f';
}

static int estChiffre(char c)
{
    return c >= '0' && c <= '9';
}

static int estBlanc(const char *texte)
{
    for (int i = 0; texte[i] != '\0'; i++) {
        if (!estEspace(texte[i]))
            return 0;
    }
    return 1;
}

int lireEntier(const char *invite, int min, int max, int *valeur)
{
    char ligne[LIGNE_MAX];

    while (1) {
        int lu = lireLigne(invite, ligne);
        if (lu == -1)
            return 0;
        if (lu == 0)
            continue;

        char *fin;
        long nombre = strtol(ligne, &fin, 10);

        while (estEspace(*fin))
            fin++;

        if (fin == ligne || *fin != '\0') {
            printf("Entrez un nombre entier.\n");
            continue;
        }
        if (nombre < min || nombre > max) {
            printf("Valeur attendue entre %d et %d.\n", min, max);
            continue;
        }

        *valeur = (int)nombre;
        return 1;
    }
}

int lireNom(const char *invite, char nom[NOM_MAX])
{
    char ligne[LIGNE_MAX];
    while (1) {
        int lu = lireLigne(invite, ligne);
        if (lu == -1)
            return 0;
        if (lu == 0)
            continue;

        if (estBlanc(ligne)) {
            printf("Le nom ne peut pas être vide.\n");
            continue;
        }
        if (strlen(ligne) >= NOM_MAX) {
            printf("Nom trop long (%d caractères maximum).\n", NOM_MAX - 1);
            continue;
        }

        strcpy(nom, ligne);
        return 1;
    }
}

int convertirHeure(const char *texte, int *minutes)
{
    if (texte == NULL || strlen(texte) != 5 || texte[2] != ':')
        return 0;
    if (!estChiffre(texte[0]) || !estChiffre(texte[1]) ||
        !estChiffre(texte[3]) || !estChiffre(texte[4]))
        return 0;

    int heures = (texte[0] - '0') * 10 + (texte[1] - '0');
    int mins = (texte[3] - '0') * 10 + (texte[4] - '0');
    if (heures > 23 || mins > 59)
        return 0;

    *minutes = heures * 60 + mins;
    return 1;
}

int lireHeure(const char *invite, int minimum, int *minutes)
{
    char ligne[LIGNE_MAX];

    while (1) {
        int lu = lireLigne(invite, ligne);
        if (lu == -1)
            return 0;
        if (lu == 0)
            continue;

        int resultat;
        if (!convertirHeure(ligne, &resultat)) {
            printf("Format attendu HH:MM, entre 00:00 et 23:59.\n");
            continue;
        }
        if (resultat < minimum) {
            printf("L'heure ne peut pas être avant %02d:%02d.\n",
                   minimum / 60, minimum % 60);
            continue;
        }

        *minutes = resultat;
        return 1;
    }
}

int saisirPatient(int minimum, SaisiePatient *saisie)
{
    SaisiePatient tmp;

    if (!lireNom("Nom du patient", tmp.nom))
        return 0;
    if (!lireEntier("Gravité (1 = urgent, 5 = léger)", 1, NB_GRAVITES, &tmp.gravite))
        return 0;
    if (!lireHeure("Heure d'arrivée (HH:MM)", minimum, &tmp.heure_arrivee))
        return 0;

    *saisie = tmp;
    return 1;
}

int saisirMedecin(char nom[NOM_MAX])
{
    char tmp[NOM_MAX];

    if (!lireNom("Nom du médecin", tmp))
        return 0;

    strcpy(nom, tmp);
    return 1;
}
