CC = gcc
CPPFLAGS = -Iinclude
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
BUILD = build
APP = $(BUILD)/EmergencyManagement

QUEUE = src/Mohamed_file_patients.c
RESEAU = src/Mohamed_reseau.c
DOCTORS = src/Nassime_medecins.c
CONSOLE = src/Nassime_main.c src/Marwa_saisie.c
HISTORY = src/Marwa_historique.c
MODULES = $(QUEUE) $(RESEAU) $(DOCTORS) $(HISTORY)
TESTS = test-queue test-doctors test-history test-reseau
COMPILE = $(CC) $(CPPFLAGS) $(CFLAGS)
CHECK = $(COMPILE) -Itests/stubs -Werror -fsyntax-only

.PHONY: app run check-contracts test $(TESTS) test-console clean

app: $(APP)

$(BUILD):
	mkdir -p $@

$(APP): $(CONSOLE) $(MODULES) $(wildcard include/*.h) | $(BUILD)
	$(COMPILE) $(CONSOLE) $(MODULES) -o $@

run: $(APP)
	./$(APP)

check-contracts:
	@set -e; for h in include/*.h tests/stubs/*.h; do \
		printf '#include "%s"\n#include "%s"\n' "$$h" "$$h" | $(CHECK) -x c -; \
	done
	$(CHECK) -Wmissing-prototypes tests/check_contracts.c $(CONSOLE) $(MODULES)

test: check-contracts $(TESTS) test-console

test-queue: tests/Mohamed_test_file_patients.c $(QUEUE)
test-doctors: tests/Nassime_test_medecins.c $(DOCTORS) tests/stubs/Nassime_file_queue_stub.c
test-history: tests/Marwa_test_historique.c $(HISTORY)
test-reseau: tests/Mohamed_test_reseau.c $(MODULES) src/Marwa_saisie.c
$(TESTS): | $(BUILD)
	$(COMPILE) -UNDEBUG -Itests/stubs $^ -o $(BUILD)/$@
	./$(BUILD)/$@

test-console: $(APP)
	mkdir -p $(BUILD)/data
	$(RM) $(BUILD)/data/historique_1.csv $(BUILD)/data/historique_2.csv
	cd $(BUILD) && ./EmergencyManagement < ../tests/Marwa_test_integration.txt > console.txt
	grep -Fq "Médecin 1 : 0" $(BUILD)/console.txt
	grep -Fq "Ligne trop longue" $(BUILD)/console.txt
	grep -Fq "Nom trop long" $(BUILD)/console.txt
	grep -Fq "Patient introuvable" $(BUILD)/console.txt
	grep -Fq "Fin refusée" $(BUILD)/console.txt
	grep -Fq "Transfert refusé" $(BUILD)/console.txt
	grep -Fq "Transfert vers Nord" $(BUILD)/console.txt
	grep -Fq "Sara | G2 | 09:10 | terminé" $(BUILD)/console.txt
	grep -Fq "Adam | G1 | 09:15 | en consultation" $(BUILD)/console.txt
	grep -Fq "Durée moyenne de consultation : 10.0 min" $(BUILD)/console.txt
	grep -Fq "3. Sud | En attente : 0" $(BUILD)/console.txt
	grep -Fq "Historique exporté dans data/historique_1.csv" $(BUILD)/console.txt
	grep -Fq "Historique exporté dans data/historique_2.csv" $(BUILD)/console.txt
	test "$$(wc -l < $(BUILD)/data/historique_1.csv)" -eq 1
	grep -qx "2,1,2,550,560,570" $(BUILD)/data/historique_2.csv
	printf '1\nCentre\n2\nAmal\n' | ./$(APP) > /dev/null
	printf '1\nCentre\n1\n\v\nAmal\n3\n0\n' | ./$(APP) > $(BUILD)/nom.txt
	grep -Fq "Amal | disponible" $(BUILD)/nom.txt

clean:
	$(RM) $(APP) $(addprefix $(BUILD)/,$(TESTS)) $(BUILD)/Marwa_test.csv \
	      $(BUILD)/nom.txt $(BUILD)/console.txt $(BUILD)/data/historique_1.csv $(BUILD)/data/historique_2.csv
