# Hospital Emergency Management

**Course:** Structures de Données et Algorithmique Avancée (SDA)\
**Institution:** ENSA Al Hoceima\
**Team:** Mohamed, Nassime, Marwa\
**Language:** C

This README is the shared project reference. It records the agreed
scope, architecture, interfaces, individual workstreams, integration
sequence, and demonstration scenario.

------------------------------------------------------------------------

## 1. Project brief

The professor's entire brief is:

> Gestion des urgences hospitalières\
> Ordonner les patients selon la gravité et l'heure d'arrivée, puis
> affecter les médecins disponibles.

The program will be a small console application that:

1.  Registers patients with a severity level and arrival time.
2.  Maintains patients in priority order.
3.  Assigns the highest-priority waiting patients to available doctors.
4.  Allows a consultation to be completed, making that doctor available
    again.
5.  Displays the waiting list and doctors' statuses.

The project is an educational simulation, **not a clinical triage
system**.

### Requirements versus design decisions

  -----------------------------------------------------------------------
  Professor explicitly requires       Our design decision
  ----------------------------------- -----------------------------------
  Order patients by severity          Severity levels 1--5; 1 is the most
                                      urgent

  Consider arrival time               Store arrival time as minutes since
                                      midnight

  Assign available doctors            Assign the first waiting patient to
                                      each available doctor, in doctor
                                      registration order

  Manage hospital emergencies         Console-based C application
  -----------------------------------------------------------------------

The following are project assumptions, not additional professor
requirements:

-   Severity 1 is the highest priority; severity 5 is the lowest.
-   Earlier arrival wins when severity is equal.
-   If severity and arrival time are both equal, the lower patient ID
    wins. IDs are assigned in registration order.
-   All doctors are interchangeable.
-   Each doctor handles at most one patient at a time.
-   Consultation completion is triggered manually through the menu.
-   Data remains in memory; file/database persistence is out of scope.
-   The simulation uses one day. Valid arrival times are `00:00` through
    `23:59`.

------------------------------------------------------------------------

## 2. Architecture

### 2.1 Data flow

![Marwa’s menu registers patients in Mohamed’s queue and requests assignments from Nassime’s module. The module takes the highest-priority patient and updates doctor availability.](docs/diagrams/05-data-flow.png)

``` text
Register patient
      |
      v
Validate patient input
      |
      v
Insert patient into priority-ordered linked list
      |
      v
Find available doctors (array, registration order)
      |
      v
Remove first patient from waiting list
and assign that patient to the available doctor
      |
      +--------------------------+
      |                          |
      v                          v
Doctor becomes occupied     No doctor available
      |                          |
      v                          v
Consultation completed      Patient stays waiting
      |
      v
Doctor becomes available
      |
      v
Allocation can run again
```

### 2.2 Chosen data structures

#### Patients: sorted singly linked list

Each node contains a `Patient` and a pointer to the next node.

The list is kept sorted when each patient is inserted. We do not sort
the whole list after every registration.

**Ordering rule:**

1.  Lower severity number first.
2.  Earlier arrival time first.
3.  Lower patient ID first.

Example:

  Patient     Severity Arrival
  --------- ---------- ---------
  P2                 1 09:25
  P3                 2 09:05
  P4                 2 09:05
  P1                 2 09:10

Expected order: `P2 -> P3 -> P4 -> P1`.

![The queue links Youssef (2), Imane (3), Adam (4) and Sara (1) in priority order, ending at NULL.](docs/diagrams/02-file.png)

Expected operation costs:

-   Insert in priority order: `O(n)` worst case.
-   Remove first patient: `O(1)`.
-   Display/traverse waiting list: `O(n)`.

**Why:** The available SDA linked-list material covers nodes, pointers,
dynamic allocation, traversal, insertion, deletion, and complexity. A
sorted linked list is sufficient for this small project and avoids
introducing a heap or another unstudied structure.

#### Doctors: fixed-size array

Use an array of at most 10 doctors.

Each doctor stores:

-   ID.
-   Name.
-   Availability (`1` = available, `0` = occupied).
-   Current patient.

The allocation function scans the array in registration order. This is
simple and appropriate for a small, fixed doctor list.

Scanning for available doctors costs `O(d)`, where `d` is the number of
doctors.

### 2.3 Module layout

![Marwa’s menu adds patients to Mohamed’s queue and starts Nassime’s doctor assignment module, which requests the next patient.](docs/diagrams/01-equipe.png)

``` text
EmergencyManagement/
|
|-- docs/START_HERE.md
|
|-- include/
|   |-- hospital_types.h
|   |-- Mohamed_file_patients.h
|   |-- Nassime_medecins.h
|   `-- Marwa_saisie.h
|
|-- src/
|   |-- Marwa_main.c
|   |-- Mohamed_file_patients.c
|   |-- Nassime_medecins.c
|   `-- Marwa_saisie.c
|
|-- tests/
|   |-- check_contracts.c
|   |-- Mohamed_test_file_patients.c
|   |-- Nassime_test_medecins.c
|   |-- Marwa_test_integration.txt
|   `-- stubs/
|
|-- Makefile
`-- README.md
```

Files start with the name of their owner. Shared files and standard
project filenames keep their original names.

| Owner | Files and responsibilities |
|---|---|
| Mohamed | `Mohamed_*` for the patient queue and its tests |
| Nassime | `Nassime_*` for doctor assignment, tests and the queue fixture |
| Marwa | `Marwa_*` for the console, input, application stubs and integration scenario |
| Marwa with team review | `Makefile` and `README.md` |
| All three | `include/hospital_types.h`, `tests/check_contracts.c` and shared setup |

------------------------------------------------------------------------

## 3. Shared contracts --- agree before implementation

These structures and function signatures are the common interface. Do
not independently change field names, parameter types, or return-value
meanings.

### 3.1 `include/hospital_types.h`

``` c
#ifndef HOSPITAL_TYPES_H
#define HOSPITAL_TYPES_H

#define NOM_MAX 50
#define MAX_MEDECINS 10

typedef struct {
    int id;
    char nom[NOM_MAX];
    int gravite;
    int heure_arrivee; /* Minutes since midnight */
} Patient;

typedef struct {
    int id;
    char nom[NOM_MAX];
    int disponible; /* 1 = available, 0 = occupied */
    Patient patient_en_cours;
} Medecin;

#endif
```

When a doctor is available, `patient_en_cours` must not be treated as a
valid assignment. Initialize it consistently; for example, use patient
ID `-1` to indicate that there is no current patient.

### 3.2 `include/Mohamed_file_patients.h`

``` c
#ifndef FILE_PATIENTS_H
#define FILE_PATIENTS_H

#include "hospital_types.h"

typedef struct CellulePatient {
    Patient patient;
    struct CellulePatient *suivant;
} CellulePatient;

typedef struct {
    CellulePatient *tete;
    int taille;
} FilePatients;

void initialiserFile(FilePatients *file);

int insererPatientPrioritaire(
    FilePatients *file,
    Patient patient
);

int defilerPatient(
    FilePatients *file,
    Patient *patient
);

void afficherFilePatients(const FilePatients *file);

void detruireFilePatients(FilePatients *file);

#endif
```

### 3.3 `include/Nassime_medecins.h`

``` c
#ifndef MEDECINS_H
#define MEDECINS_H

#include "Mohamed_file_patients.h"

void initialiserMedecin(
    Medecin *medecin,
    int id,
    const char *nom
);

int affecterPatients(
    FilePatients *file,
    Medecin medecins[],
    int nbMedecins
);

int terminerConsultation(
    Medecin medecins[],
    int nbMedecins,
    int idMedecin
);

void afficherMedecins(
    const Medecin medecins[],
    int nbMedecins
);

#endif
```

### 3.4 Return-value conventions

  -----------------------------------------------------------------------
  Function                            Meaning
  ----------------------------------- -----------------------------------
  `insererPatientPrioritaire`         `1` = inserted; `0` = allocation
                                      failure or invalid input

  `defilerPatient`                    `1` = patient returned; `0` = list
                                      empty or invalid arguments

  `affecterPatients`                  Number of successful assignments

  `terminerConsultation`              `1` = consultation completed; `0` =
                                      invalid ID or doctor already
                                      available
  -----------------------------------------------------------------------

Additional invariants:

-   An empty list has `tete == NULL` and `taille == 0`.
-   Every successful insertion increases `taille` exactly once.
-   Every successful removal decreases `taille` exactly once.
-   The last linked-list node has `suivant == NULL`.
-   A patient is removed only after an available doctor has been
    identified.
-   A busy doctor must never be overwritten with another patient.
-   A doctor can be marked available again only through a valid
    completion operation.
-   Patient IDs must be unique.
-   `affecterPatients` returns the number assigned during that call.

------------------------------------------------------------------------

## 4. Workstream 1 --- Mohamed: patient priority management

**Objective:** Implement and test the priority-ordered singly linked
list.

**First work block:** 75 minutes.

### Learn first

  -----------------------------------------------------------------------
  Course source                       Focus
  ----------------------------------- -----------------------------------
  Chapter 0 --- Rappel                Structures, pointers, `malloc`,
                                      `free`

  Ch5 linked-list memo                Node representation,
                                      initialization, traversal,
                                      insertion, deletion

  TD/TP linked-list material          Creating, traversing, inserting
                                      into, and deleting from linked
                                      lists

  Chapter 4 --- Tri et recherche      Ordering by keys and comparing
                                      records
  -----------------------------------------------------------------------

Start with the linked-list memo's sections on the node representation,
list initialization, traversal, insertion, and complexity. Give
particular attention to sorted insertion.

### Build

You own:

``` text
include/Mohamed_file_patients.h
src/Mohamed_file_patients.c
tests/Mohamed_test_file_patients.c
```

Implement:

1.  `initialiserFile`
2.  `insererPatientPrioritaire`
3.  `defilerPatient`
4.  `afficherFilePatients`
5.  `detruireFilePatients`

### Required cases

-   Empty list.
-   One-element list.
-   Insertion at the beginning.
-   Insertion in the middle.
-   Insertion at the end.
-   Same severity but different arrival times.
-   Same severity and arrival time, resolved by patient ID.
-   Allocation failure.
-   Removal until the list is empty.
-   Destruction of an empty and a non-empty list.

### Independent start and fixture

You do not need the doctor module or the menu. Create a test program
that inserts:

``` text
P1: severity 2, arrival 09:10, ID 1
P2: severity 1, arrival 09:25, ID 2
P3: severity 2, arrival 09:05, ID 3
P4: severity 2, arrival 09:05, ID 4
```

Expected removal order:

``` text
P2
P3
P4
P1
```

Convert times to minutes since midnight in the test data:

-   `09:05` = `545`
-   `09:10` = `550`
-   `09:25` = `565`

### Done means

-   All five functions work.
-   Ordering and tie-breaking are correct.
-   Edge cases are tested.
-   Allocated nodes are freed.
-   Mohamed can draw and explain pointer changes during insertion and
    removal.

### First-block plan

-   15 min: study the linked-list representation.
-   15 min: draw sorted insertion on paper.
-   30 min: implement initialization, insertion, and removal.
-   15 min: compile and run basic tests.

------------------------------------------------------------------------

## 5. Workstream 2 --- Nassime: doctor management and allocation

**Objective:** Implement doctor operations and assign waiting patients
to available doctors.

**First work block:** 75 minutes.

### Learn first

  -----------------------------------------------------------------------
  Course source                       Focus
  ----------------------------------- -----------------------------------
  Chapter 0 --- Rappel                Arrays, structures, functions,
                                      pointers

  TD-TP1                              Defining and manipulating
                                      structures; arrays of structures

  Chapter 3 --- Complexité            Counting operations and expressing
                                      complexity

  Chapter 4 --- Tri et recherche      Ordering criteria and tie-breaking
  -----------------------------------------------------------------------

### Build

You own:

``` text
include/Nassime_medecins.h
src/Nassime_medecins.c
tests/Nassime_test_medecins.c
tests/stubs/Nassime_file_queue_stub.c
tests/stubs/Nassime_queue_fixture.h
```

Implement:

1.  `initialiserMedecin`
2.  `afficherMedecins`
3.  `affecterPatients`
4.  `terminerConsultation`

Allocation logic:

``` text
For each doctor, in registration order:

    If the doctor is available:

        Try to remove the first patient
        from the priority list.

        If a patient was returned:

            Assign the patient to the doctor.
            Mark the doctor as occupied.

        Otherwise:

            Stop; the waiting list is empty.
```

Do not implement the linked list yourself.

### Independent start and fixture

Do not wait for Mohamed. Use the supplied queue fixture in `tests/stubs/Nassime_file_queue_stub.c`.

![Nassime’s allocation tests use a simulated queue with make test-doctors-stub. The application uses Mohamed’s queue with make app.](docs/diagrams/04-tests.png)

The fixture will:

-   Return three predefined patients in a known priority order.
-   Return `0` when no patients remain.
-   Match the exact `defilerPatient` function signature.

This lets you test doctor allocation independently. Do not include the
stub in the final application build.

### Required cases

  -----------------------------------------------------------------------
  Scenario                            Expected result
  ----------------------------------- -----------------------------------
  Two available doctors, two patients Two assignments

  One available doctor, three         One assignment
  patients

  No available doctors                No patient removed

  Empty waiting list                  No doctor assignment

  Finish a valid consultation         Doctor becomes available

  Invalid doctor ID                   Return `0`

  Doctor already available            Return `0`

  Busy doctor during allocation       Existing assignment remains
                                      unchanged
  -----------------------------------------------------------------------

### Done means

-   All doctor functions work.
-   Multiple assignments work in one call.
-   Busy doctors are never overwritten.
-   No patient is removed without an available doctor.
-   Unit tests pass with the fake queue.
-   Nassime can explain the allocation loop and its complexity.

### First-block plan

-   20 min: study structures and arrays.
-   15 min: trace an allocation example on paper.
-   25 min: implement initialization and allocation.
-   15 min: test with the fake queue.

------------------------------------------------------------------------

## 6. Workstream 3 --- Marwa: console interface, validation, and integration

**Objective:** Build the console application that connects the two
modules.

**First work block:** 90 minutes.

### Learn first

  -----------------------------------------------------------------------
  Course source                       Focus
  ----------------------------------- -----------------------------------
  Chapter 0 --- Rappel                Functions, loops, conditions,
                                      arrays, structures

  TD-TP1                              Reading, displaying, and
                                      manipulating structured data

  Chapter 0 --- C basics              Input/output and function calls
  -----------------------------------------------------------------------

### Build

You own:

``` text
src/Marwa_main.c
src/Marwa_saisie.c
include/Marwa_saisie.h
Makefile
README.md
tests/Marwa_test_integration.txt
tests/stubs/Marwa_app_stubs.c
```

The application must:

1.  Ask for the number of doctors and their names at startup.
2.  Display a menu.
3.  Register patients.
4.  Display the waiting list.
5.  Trigger patient allocation.
6.  Display doctor availability and current assignments.
7.  Finish a consultation.
8.  Exit safely and destroy the waiting list.

Suggested menu:

``` text
==================================
  GESTION DES URGENCES HOSPITALIERES
==================================

1. Ajouter un patient
2. Afficher les patients en attente
3. Affecter les patients aux medecins
4. Afficher les medecins
5. Terminer une consultation
0. Quitter

Votre choix :
```

### Input validation

Reject:

-   Severity outside `1`--`5`.
-   Invalid times such as `25:70`.
-   Empty names.
-   Invalid menu selections.
-   Invalid doctor IDs.
-   More doctors than `MAX_MEDECINS`.

Read arrival time as `HH:MM`, validate hours and minutes, then convert
it to minutes since midnight. Example: `09:05` becomes `545`.

Use line-based input (`fgets`) consistently so invalid input does not
remain in the input buffer. Keep input validation separate from the
patient-ordering and allocation algorithms.

### Independent start and fixture

You depend on the other modules for the final executable, but you can
start immediately.

Use the supplied stubs in `tests/stubs/Marwa_app_stubs.c`. They cover:

-   `insererPatientPrioritaire`
-   `afficherFilePatients`
-   `detruireFilePatients`
-   `affecterPatients`
-   `terminerConsultation`
-   `afficherMedecins`

Use them to compile and test the menu. Replace them with the real
modules during integration. Keep stubs in a separate test-only location;
never link them into the final application.

### Done means

-   The menu works.
-   Invalid input is rejected safely.
-   Menu actions call the correct module functions.
-   The application compiles from a clean checkout.
-   The program destroys the waiting list before exiting.
-   The README explains how to compile and run the program.
-   Marwa can explain how data moves from input to the relevant module.

### First-block plan

-   15 min: review Chapter 0 and relevant TD-TP1 material.
-   20 min: design the menu and input functions.
-   35 min: implement the menu using stubs.
-   20 min: compile and test invalid inputs.

------------------------------------------------------------------------

## 7. Integration plan

Integrate in this order. Do not merge all three implementations
simultaneously.

1.  **All three --- shared contracts:** Agree on `hospital_types.h`,
    `Mohamed_file_patients.h`, `Nassime_medecins.h`, field names, function signatures,
    `Marwa_saisie.h`, and return-value conventions. These headers are in the baseline.
2.  **Mohamed --- patient list:** Merge the linked-list implementation
    and its unit tests.
3.  **Nassime --- doctor allocation:** Merge doctor management and
    allocation. Verify against Mohamed's real queue and keep the fixture for unit tests.
4.  **Marwa --- application:** Merge the menu, input validation, and
    build configuration. Use `make app` to link only production modules.
5.  **All three --- verification:** Run unit tests, integration tests,
    and the complete demonstration scenario.

![Nassime’s doctor assignment module uses a simulated queue for independent tests and Mohamed’s real queue in the final application.](docs/diagrams/06-doctor-builds.png)

### Minimal Git workflow

Use one repository and one feature branch per person:

  Person    Branch
  --------- -----------------------------
  Mohamed   `feature/patient-queue`
  Nassime   `feature/doctor-assignment`
  Marwa     `feature/console-app`

Follow [Start here](docs/START_HERE.md) to track your existing branch,
run your checks and submit a pull request against `main`.

Marwa coordinates the final application integration because she owns
`Marwa_main.c` and the build configuration. No one should silently change
another person's module to resolve an interface mismatch; discuss and
fix the contract together.

------------------------------------------------------------------------

## 8. End-to-end demonstration

Use this exact scenario for the first integrated demo.

### Initial doctors

  ID   Doctor    Status
  ---- --------- -----------
  1    Amal      Available
  2    Yassine   Available

### Register patients

  ID   Patient     Severity Arrival
  ---- --------- ---------- ---------
  1    Sara               2 09:10
  2    Youssef            1 09:25
  3    Imane              2 09:05
  4    Adam               2 09:05

### Step A --- display waiting list

Expected order:

    Order Patient     Severity Arrival
  ------- --------- ---------- ---------
        1 Youssef            1 09:25
        2 Imane              2 09:05
        3 Adam               2 09:05
        4 Sara               2 09:10

Youssef is first despite arriving later because severity takes
precedence. Imane is before Adam because their severity and arrival time
are equal, and Imane has the lower patient ID.

### Step B --- allocate patients

![Amal takes Youssef and Yassine takes Imane. Adam and Sara remain in the waiting list.](docs/diagrams/03-affectation.png)

Expected:

  Doctor    Assigned patient   Status
  --------- ------------------ ----------
  Amal      Youssef            Occupied
  Yassine   Imane              Occupied

Waiting list:

``` text
1. Adam
2. Sara
```

### Step C --- complete Amal's consultation

Amal becomes available. Run allocation again.

Expected:

  Doctor    Assigned patient   Status
  --------- ------------------ ----------
  Amal      Adam               Occupied
  Yassine   Imane              Occupied

Waiting list:

``` text
1. Sara
```

This demo checks priority ordering, both tie-breakers, linked-list
insertion/removal, doctor availability, assignment, consultation
completion, and reassignment.

------------------------------------------------------------------------

## 9. Five-minute teach-back

After integration, each person gets five minutes to teach the other two.
Each presentation must include one concept, one traced example, and one
bug caught by a test.

### Mohamed --- linked lists

-   **Explain:** What is a singly linked list, and how does sorted
    insertion work?
-   **Trace:** Insert three patients manually and draw the pointers
    after every insertion.
-   **Show a bug:** A test that catches incorrect ordering when severity
    and arrival times differ.

### Nassime --- doctor allocation

-   **Explain:** How does the program find available doctors and assign
    patients?
-   **Trace:** Two doctors and three waiting patients. Show each
    assignment.
-   **Show a bug:** A test that prevents a busy doctor from receiving
    another patient.

### Marwa --- interface and validation

-   **Explain:** How do the modules communicate, and why is input
    validation separate from business logic?
-   **Trace:** Enter a patient arriving at `09:05` and follow the data
    through the application.
-   **Show a bug:** A test that rejects an invalid arrival time such as
    `25:70`.

The goal is for all three students to understand the complete
application, not only their own files.

------------------------------------------------------------------------

## 10. Deliberately out of scope

To keep the project small and explainable, do not implement:

-   Binary heaps or advanced priority queues.
-   Binary search trees.
-   Hash tables.
-   Dynamic programming.
-   Recursive algorithms.
-   File or database persistence.
-   Medical diagnosis or real clinical triage.
-   A graphical interface.

The selected structures and algorithms are sufficient for the
professor's brief.

------------------------------------------------------------------------

## 11. Course references and verification notes

Use the team’s private course folder for Chapter 0, Chapters 3 and 4,
the linked-list memo, TD-TP1 through TD-TP3 and the project brief.
Keep course files and sharing links out of Git.

**Verification limitation:** A separate full file named
`ID1_SD_Chapitre_5.pdf` or `ID1_SD_Chapitre_6.pdf` was not located. The
linked-list design is grounded in the available Ch5 linked-list memo and
TD/TP material; do not claim that a missing chapter was verified. Before
citing a specific TD exercise number in a report, check that number
directly against the corresponding PDF.

------------------------------------------------------------------------

## 12. First action

Follow [Start here](docs/START_HERE.md) for SSH checkout, file ownership
and independent checks. Review Section 3 and `include/Marwa_saisie.h` together
before implementation. Source files and student tests are intentional TODOs.
