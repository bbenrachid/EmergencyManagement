#ifndef HOSPITAL_TYPES_H
#define HOSPITAL_TYPES_H

#define NOM_MAX 50
#define NB_GRAVITES 5
#define MAX_MEDECINS 10

typedef enum {
    EN_ATTENTE,
    EN_CONSULTATION,
    TERMINE
} EtatPatient;

typedef struct {
    char nom[NOM_MAX];
    int gravite;
    int heure_arrivee;
} SaisiePatient;

typedef struct Patient {
    int id;
    char nom[NOM_MAX];
    int gravite;        /* 1 est la priorité maximale. */
    int heure_arrivee;  /* Minutes depuis minuit, même après réévaluation. */
    EtatPatient etat;
    struct Patient *precedent;
    struct Patient *suivant;
} Patient;

typedef struct {
    Patient *tete;
    Patient *queue;
    int taille;
} File;

typedef struct {
    File niveaux[NB_GRAVITES]; /* Indice = gravité - 1. */
    int total;
} FilePrioritaire;

typedef struct {
    int id;
    char nom[NOM_MAX];
    int disponible; /* 1 si patient_actuel vaut NULL. */
    int debut_consultation;
    int nb_consultations; /* Consultations terminées. */
    Patient *patient_actuel;
} Medecin;

typedef struct Consultation {
    int patient_id;
    int medecin_id;
    int gravite;
    int arrivee;
    int debut;
    int fin;
    char nom[NOM_MAX];
    struct Consultation *suivant;
} Consultation;

typedef struct {
    struct Hopital *tete;
    struct Hopital *queue;
    int heure_actuelle;
    int prochain_id; /* Identifiant du prochain patient du réseau. */
} Reseau;

typedef struct Hopital {
    int id;
    char nom[NOM_MAX];
    FilePrioritaire file;
    Medecin medecins[MAX_MEDECINS];
    int nb_medecins;
    Consultation *historique;
    Reseau *reseau;
    struct Hopital *suivant;
} Hopital;

typedef struct {
    int nb_medecins;
    int par_etat[3]; /* Indice donné par EtatPatient. */
    int par_medecin[MAX_MEDECINS]; /* ID médecin - 1. */
    int par_gravite[NB_GRAVITES]; /* Gravité - 1. */
    double attente_moyenne;
    int attente_min;
    int attente_max;
    double duree_moyenne;
} Statistiques;

#endif
