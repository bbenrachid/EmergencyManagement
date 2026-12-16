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
    int gravite;        /* 1 is the highest priority. */
    int heure_arrivee;  /* Minutes since midnight. Reassessment preserves this value. */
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
    File niveaux[NB_GRAVITES]; /* Index by severity minus one. */
    int total;
} FilePrioritaire;

typedef struct CelluleHachage {
    Patient *patient;
    struct CelluleHachage *suivant; /* Hash chains use separate links. */
} CelluleHachage;

typedef struct {
    CelluleHachage *cases[TAILLE_HACHAGE];
} TableHachage;

typedef struct {
    int id;
    char nom[NOM_MAX];
    int disponible; /* 1 exactly when patient_actuel is NULL. */
    int debut_consultation;
    int nb_consultations; /* Completed consultations. */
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
    int prochain_id; /* Next available ID, initially 1. */
} Hopital;

typedef struct {
    int par_etat[3]; /* Indexed by EtatPatient. */
    int par_medecin[MAX_MEDECINS]; /* Doctor ID minus one. */
    int par_gravite[NB_GRAVITES]; /* Severity minus one. */
    double attente_moyenne;
    int attente_min;
    int attente_max;
    double duree_moyenne;
} Statistiques;

#endif
