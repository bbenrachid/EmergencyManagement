# Start here

## 1. Get your branch

Use Git, GCC with C11 support and GNU Make. You need GitHub SSH access
and write permission to push. Accept your repository invitation first.

For a fresh checkout, run these commands from the parent directory.
Skip this block if you already have the repository open.

```sh
git clone git@github.com:bbenrachid/EmergencyManagement.git
cd EmergencyManagement
```

From the repository root, run `git fetch origin`, then follow only your
section. Git tracks the matching remote branch on first switch.
Check the branch with `git status -sb`. Read your task in the [README](../README.md).

## 2. Work independently

The first two Make targets in each block check syntax immediately.
The commands below each block require your own implementation and entry
point. A missing `main` is expected until then.

### Mohamed — patient queue

```sh
git switch feature/patient-queue
make check-contracts check-queue
```

Own `include/Mohamed_file_patients.h`, `src/Mohamed_file_patients.c` and
`tests/Mohamed_test_file_patients.c`. Write the test entry point and queue operations.
Run `make test-queue` to build and execute the queue tests.

### Nassime — doctor assignment

```sh
git switch feature/doctor-assignment
make check-contracts check-doctors
```

Own `include/Nassime_medecins.h`, `src/Nassime_medecins.c`, `tests/Nassime_test_medecins.c`,
`tests/stubs/Nassime_file_queue_stub.c` and `tests/stubs/Nassime_queue_fixture.h`.
Write the test entry point and doctor operations. Run `make test-doctors-stub`
to build and execute tests with the supplied dequeue fixture. Reset it
between cases. Its head stays null even when patients remain.

### Marwa — console and integration

```sh
git switch feature/console-app
make check-contracts check-console
```

Own `src/Marwa_main.c`, `src/Marwa_saisie.c`, `include/Marwa_saisie.h`,
`tests/stubs/Marwa_app_stubs.c`, `tests/Marwa_test_integration.txt`, `Makefile` and
`README.md`. Write the console and input helpers. Run `make app-stub`
then `./build/hospital-stub`. Check invalid input and the printed stub calls.
The stubs simulate calls without maintaining a real waiting list.

## 3. Respect shared contracts

Review changes to headers, `tests/check_contracts.c`, setup files and
documentation together. All three share `include/hospital_types.h`.
Marwa assigns unique positive patient IDs in registration order.
Names must be nonempty and fit in `NOM_MAX` including the terminator.
Severity is 1–5 and arrival is 0–1439 minutes. A failed dequeue leaves
the output untouched. Doctors hold patient copies. Allocation is manual.

## 4. Contribute

Run your checks and relevant tests. Review changes with `git status -sb`
and `git diff`. From your feature branch, select only your own changes
in the existing files. Add new files individually by path if needed.

```sh
git add -p
git diff --cached --check
git diff --cached
git commit
git push origin HEAD
```

Use a short message describing one change. Open a pull request into
`main` on GitHub. Before integration, from a clean feature branch run
`git fetch origin` then `git merge origin/main`. Discuss conflicts with
the owner, rerun checks and push the updated feature branch for review.

## 5. Integrate in order

1. Confirm the shared headers from the baseline.
2. Merge Mohamed’s queue and run `make test-queue`.
3. Merge Nassime’s module, run `make test-doctors-stub` and check allocation
   with the real queue during integration. Retain the isolated fixture.
4. Merge Marwa’s console. Run `make app` to link production sources only.
5. Together rerun both unit targets, run `./build/hospital` and follow
   `tests/Marwa_test_integration.txt` and README section 8.
