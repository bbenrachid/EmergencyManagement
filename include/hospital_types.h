#ifndef HOSPITAL_TYPES_H
#define HOSPITAL_TYPES_H

#define NOM_MAX 50
#define NB_GRAVITES 5
#define MAX_MEDECINS 10
#define TAILLE_HACHAGE 101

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
    int heure_arrivee;  /* Minutes depuis minuit, inchangées après réévaluation. */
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
    File niveaux[NB_GRAVITES]; /* Indice gravité moins un. */
    int total;
} FilePrioritaire;

typedef struct CelluleHachage {
    Patient *patient;
    struct CelluleHachage *suivant; /* Chaînage distinct de la file. */
} CelluleHachage;

typedef struct {
    CelluleHachage *cases[TAILLE_HACHAGE];
} TableHachage;

typedef struct {
    int id;
    char nom[NOM_MAX];
    int disponible; /* 1 si et seulement si patient_actuel vaut NULL. */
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
    struct Consultation *suivant;
} Consultation;

typedef struct {
    FilePrioritaire file;
    TableHachage index;
    Medecin medecins[MAX_MEDECINS];
    int nb_medecins;
    Consultation *historique;
    int heure_actuelle;
    int prochain_id; /* Premier ID disponible, initialement 1. */
} Hopital;

typedef struct {
    int par_etat[3]; /* Indice EtatPatient. */
    int par_medecin[MAX_MEDECINS]; /* ID moins un. */
    int par_gravite[NB_GRAVITES]; /* Gravité moins un. */
    double attente_moyenne;
    int attente_min;
    int attente_max;
    double duree_moyenne;
} Statistiques;

#endif
