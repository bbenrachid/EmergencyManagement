# EmergencyManagement

ENSA Al Hoceima · ID-1 Data Engineering · Advanced Data Structures and Algorithms · C11

**Professor’s brief, translated from French**

> Order patients by severity and arrival time, then assign available doctors.

**Team design**

This educational simulation covers one day and uses fictional data. Each student should be able to explain the order of care, the cost of each operation and who owns each allocation.

**Current status**

Shared types, contracts, build checks, test cases and test doubles are ready. Students still need to implement the functions in `src/`. Start with `make check-scaffold` to check the setup. Functional tests require the student implementations.

## Stages and completion criteria

| Stage | Ready when |
|---|---|
| 1 · Required foundation | `make ETAPE=1 test app` succeeds. The console registers doctors at startup, assigns patient IDs and displays queues and doctors. Assignment and completion respect the manual clock. Invalid input leaves state unchanged. Shutdown frees all allocations. |
| 2 · Required extensions | `make test app` succeeds. The demo verifies lookup in all three states, reassessment, history, statistics and CSV export. Failed operations leave no partial changes. |
| 3 · Optional extensions | After both required stages, verify each chosen extension with a reproducible example and rerun existing tests. Options are merge sort for waiting times, prolonged-wait alerts and full state save and restore. |

Use the console and the C standard library. The scope excludes automatic full-day simulation, doctor absences, advanced scheduling, heaps, search trees, dynamic programming, hash table resizing, benchmarks, databases and graphical interfaces.

## Repository and ownership

[Shared types](include/hospital_types.h) are independent of student modules. Each header in `include/` defines the inputs and outputs for its counterpart in `src/`. Marwa owns the entry point. Assertions and scenarios live in `tests/`, test doubles in `tests/stubs/`, build outputs in `build/` and exported data in `data/`.

| Guide and branch | Responsibilities | Dependencies |
|---|---|---|
| [Mohamed](docs/Mohamed_TASKS.md) · `feature/patient-queue` | Registration, queues and hash index | Shared types |
| [Nassime](docs/Nassime_TASKS.md) · `feature/doctor-assignment` | Doctors, assignment, completion and reassessment | Queues, then index and history |
| [Marwa](docs/Marwa_TASKS.md) · `feature/console-app` | Console, startup, shutdown, history, statistics and export | Console uses both other modules. History can be tested independently. |

Individual filenames start with the owner’s first name followed by `_`. Agree on shared contract changes as a team. The C interfaces and individual task guides use French.

## Shared rules

- **Time.** The manual clock starts at 00:00. Each registration, completion or reassessment supplies an HH:MM time, stored as 0–1439 minutes since midnight. Events may share a time. Reject earlier times. Only accepted events update the clock. Viewing and exporting leave it unchanged.
- **Priority.** Sort by ascending severity number, arrival time and ID. G1 has the highest priority and G5 the lowest. IDs start at 1 and increase with each successful registration. Each waiting patient belongs to exactly one queue at index `gravite - 1`.
- **Queues.** Five ordered doubly linked queues behave as FIFO queues for normal chronological arrivals. Check both arrival time and ID before appending directly. Reassessment preserves arrival time and may require insertion at the head or in the middle. Extract in G1–G5 order. Keep head, tail, size and total consistent. Empty queues have two NULL endpoints. Detached patients have two NULL links.
- **Doctors.** Register 1–10 interchangeable doctors at startup in ascending ID order. After successful registration, the console calls `affecterPatients`. Nassime’s module calls it after successful completion or reassessment. Consultations start at the current time. Never interrupt an active consultation or replace its patient. Only waiting patients can change severity.
- **Index.** Use 101 fixed buckets and `id % TAILLE_HACHAGE`. Resolve collisions by external chaining with links independent of queue links. Reject duplicate IDs. The same patient remains searchable during and after consultation.

## Memory ownership and failures

Marwa initializes a fresh `Hopital` and the modules active in the current stage. Mohamed allocates each patient once. If registration fails, leave no partial record and preserve the next ID and time. Extraction detaches without freeing. The console borrows patient pointers.

**Stage 1.** The queue owns a waiting patient. Ownership transfers to the doctor on assignment. On successful completion, Nassime clears the doctor’s reference and frees the patient. At shutdown, Marwa calls `detruirePatients` to free each remaining waiting or active patient exactly once.

**Stage 2.** Mohamed is responsible for the allocation until `ajouterIndex` succeeds. The index then owns the patient exclusively. Queues and doctors borrow the same address. Completion leaves the record in state `TERMINE`. History owns separate nodes containing copied values. If history insertion fails, preserve the active consultation, clock, queue and counters. At shutdown, `detruirePatients` clears references and calls `detruireIndex` once. Marwa also calls `detruireHistorique`.

## Complexity

Let n be the number of registered patients, d the number of doctors, k the number of completed consultations and α = n / 101. A single queue holds at most n patients.

| Operation | Original sorted singly linked list | Revised design |
|---|---|---|
| Queue insertion | O(n) worst case | O(1) for chronological arrivals with increasing IDs, O(n) worst case for reinsertion |
| Priority extraction | O(1) | O(1) because the five levels are fixed |
| Remove a known member | O(n) without a known predecessor | O(1) using both links |
| ID lookup | O(n) sequential scan | Expected O(1 + α) with reasonably distributed IDs, O(n) worst case |

Expected lookup time stays constant only under controlled load. Queue insertion costs exclude the index duplicate check. Assignment costs O(d) because doctors are already ordered. History statistics cost O(k), counting patients by state costs O(101 + n) and scanning doctors costs O(d). Faster access requires an extra link per patient, hash nodes and more invariants to check.

## Build and test

From the repository root with GCC and GNU Make, run `make help`, `make check-contracts` and `make check-scaffold`. These commands check signatures and syntax without running student algorithms. Use `check-queue`, `check-doctors` or `check-console` for one group.

| Command after implementation | Expected result |
|---|---|
| `make ETAPE=1 test-queue test-doctors` | Foundation tests without hashing or history |
| `make test-queue test-hash` | Queues, indexed registration and collisions |
| `make test-doctors test-history` | Doctor tests with doubles and history tests with local fixtures |
| `make ETAPE=1 app` or `make app` | Run `./build/EmergencyManagement` without test doubles |
| `make test` then `make clean` | Run all four suites, then clean build outputs |

The default is `ETAPE=2`. Guard extension-only calls and definitions with `#if ETAPE == 2`. An undefined reference indicates a missing definition. After isolated tests, run the [integration scenario](tests/Marwa_test_integration.txt).

## Console and demonstration

Stage 1 offers choices 1–4 and 0. Stage 2 uses the full menu below. Keep these console labels in French.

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

1. Register Amal (1) and Yassine (2). At 09:05, Imane (ID 1, G2) and Adam (ID 2, G2) are assigned immediately in that order.
2. Sara (ID 3, G2) starts waiting at 09:10. Youssef (ID 4, G1) arrives at 09:25 and takes priority over her.
3. At 09:30, Amal finishes with Imane and automatically receives Youssef. Find Sara by ID and reassess her as G1 at 09:30. Her original arrival remains 09:10.
4. Verify one completed consultation, two active consultations and one waiting patient. Imane waited 0 minutes and her consultation lasted 25 minutes. Export to `data/historique.csv`.

**Queue-only example.** Insert the same four arrivals without doctors, assignment or reassessment. Before any extraction, the order is Youssef, Imane, Adam, Sara (4, 1, 2, 3).

## Git collaboration

Use SSH. For a fresh checkout, run `git clone git@github.com:bbenrachid/EmergencyManagement.git` followed by `cd EmergencyManagement`. Otherwise, use your existing checkout.

1. Check `git status -sb` and save local work before switching branches. Run **only the line for your branch**.
   ```sh
   branch=feature/patient-queue       # Mohamed
   branch=feature/doctor-assignment   # Nassime
   branch=feature/console-app         # Marwa
   ```
2. Bring the shared foundation into your existing branch. Discuss conflicts with the team before continuing.
   ```sh
   git fetch origin
   git switch "$branch"
   git merge --ff-only "origin/$branch"
   git merge origin/main
   make check-scaffold
   ```
3. Implement your functions and run the tests in your guide. Review `git diff`. For example, to commit changes to existing source files on your branch, run the following commands.
   ```sh
   git add -p -- src/
   git diff --cached
   git commit -m "Complete module"
   git push origin "$branch"
   ```
4. Open a GitHub pull request from your branch to `main`. List the tests you ran and request a review.

## Course references

Chapter 0 covers C fundamentals, 2 recursion and optional merge sort, 3 complexity, 4 sorting and searching, 5 linked lists, 6 queues, 8 files and 9 hash tables.

Keep the linked-list notes and TD-TP materials in the private course folder. Check the original TD-TP3 PDF before citing exercises 10, 13 and 15 for linked lists or 8 for merge sort. These references remain unverified because the original materials are outside this repository.
