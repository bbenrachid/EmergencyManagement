CC = gcc
CPPFLAGS = -Iinclude
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
BUILD = build
ETAPE ?= 2
ifneq ($(ETAPE),1)
ifneq ($(ETAPE),2)
$(error ETAPE doit valoir 1 ou 2)
endif
endif

QUEUE = src/Mohamed_file_patients.c
HASH = src/Mohamed_hachage.c
DOCTORS = src/Nassime_medecins.c
CONSOLE = src/Nassime_main.c src/Marwa_saisie.c
HISTORY = src/Marwa_historique.c
BASE = $(CONSOLE) $(QUEUE) $(DOCTORS)
EXT = $(HASH) $(HISTORY)
TESTS = test-queue test-doctors $(if $(filter 2,$(ETAPE)),test-hash test-history)
COMPILE = $(CC) $(CPPFLAGS) $(CFLAGS)
CHECK = $(COMPILE) -Itests/stubs -Werror -fsyntax-only
.DEFAULT_GOAL := check-contracts
.PHONY: help check-contracts check-scaffold check-queue check-doctors check-console \
        test test-queue test-hash test-doctors test-history test-doctors-stub app app-stub clean

help:
	@echo "Contrats et syntaxe : check-contracts check-scaffold"
	@echo "Après implémentation : test-queue test-hash test-doctors test-history test app"
	@echo "ETAPE=1 pour le socle, ETAPE=2 par défaut. Console isolée : app-stub. Nettoyage : clean."

$(BUILD):
	mkdir -p $@

check-contracts:
	@set -e; for h in include/*.h tests/stubs/*.h; do \
		printf '#include "%s"\n#include "%s"\n' "$$h" "$$h" | $(CHECK) -x c -; \
	done
	$(CHECK) tests/check_contracts.c

check-queue: $(QUEUE) $(HASH) tests/Mohamed_test_file_patients.c tests/Mohamed_test_hachage.c
check-doctors: $(DOCTORS) tests/Nassime_test_medecins.c tests/stubs/Nassime_file_queue_stub.c
check-console: $(CONSOLE) $(HISTORY) tests/Marwa_test_historique.c tests/stubs/Marwa_app_stubs.c
check-queue check-doctors check-console:
	$(CHECK) -DETAPE=1 $^
	$(CHECK) -DETAPE=2 $^

check-scaffold: check-contracts check-queue check-doctors check-console
	@echo "Contrats et syntaxe uniquement. Aucun test fonctionnel exécuté."

test: $(TESTS)
test-doctors-stub: test-doctors
test-queue: tests/Mohamed_test_file_patients.c $(QUEUE) $(if $(filter 2,$(ETAPE)),$(HASH))
test-hash: tests/Mohamed_test_hachage.c $(HASH)
test-doctors: tests/Nassime_test_medecins.c $(DOCTORS) tests/stubs/Nassime_file_queue_stub.c
test-history: tests/Marwa_test_historique.c $(HISTORY)
test-queue test-hash test-doctors test-history: | $(BUILD)
	@echo "$@ exige les fonctions étudiantes utilisées par les assertions."
	$(COMPILE) -UNDEBUG -DETAPE=$(ETAPE) -Itests/stubs $^ -o $(BUILD)/$@
	./$(BUILD)/$@

app: $(BASE) $(if $(filter 2,$(ETAPE)),$(EXT)) | $(BUILD)
	$(COMPILE) -DETAPE=$(ETAPE) $^ -o $(BUILD)/EmergencyManagement

app-stub: $(CONSOLE) tests/stubs/Marwa_app_stubs.c | $(BUILD)
	$(COMPILE) -DETAPE=1 $^ -o $(BUILD)/Marwa_console

clean:
	$(RM) $(BUILD)/EmergencyManagement $(BUILD)/Marwa_console $(BUILD)/Marwa_test.csv \
	      $(BUILD)/test-queue $(BUILD)/test-hash $(BUILD)/test-doctors $(BUILD)/test-history
