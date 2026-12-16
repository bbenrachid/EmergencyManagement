CC = gcc
CPPFLAGS = -Iinclude -Itests/stubs
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
BUILD = build

.DEFAULT_GOAL := check-contracts
.PHONY: check-contracts app app-stub test-queue test-doctors-stub clean

$(BUILD):
	mkdir -p $@

check-contracts:
	$(CC) $(CPPFLAGS) $(CFLAGS) -fsyntax-only tests/check_contracts.c tests/stubs/Nassime_file_queue_stub.c tests/stubs/Marwa_app_stubs.c

.PHONY: check-queue check-doctors check-console
check-queue: src/Mohamed_file_patients.c tests/Mohamed_test_file_patients.c
check-doctors: src/Nassime_medecins.c tests/Nassime_test_medecins.c tests/stubs/Nassime_file_queue_stub.c
check-console: src/Marwa_main.c src/Marwa_saisie.c tests/stubs/Marwa_app_stubs.c
check-queue check-doctors check-console:
	$(CC) $(CPPFLAGS) $(CFLAGS) -fsyntax-only $^

# These targets become runnable when their owners implement the TODOs.
app: | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/Marwa_main.c src/Marwa_saisie.c src/Mohamed_file_patients.c src/Nassime_medecins.c -o $(BUILD)/hospital

app-stub: | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/Marwa_main.c src/Marwa_saisie.c tests/stubs/Marwa_app_stubs.c -o $(BUILD)/hospital-stub

test-queue: | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/Mohamed_test_file_patients.c src/Mohamed_file_patients.c -o $(BUILD)/test-queue
	./$(BUILD)/test-queue

test-doctors-stub: | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/Nassime_test_medecins.c src/Nassime_medecins.c tests/stubs/Nassime_file_queue_stub.c -o $(BUILD)/test-doctors-stub
	./$(BUILD)/test-doctors-stub

clean:
	rm -rf $(BUILD)
