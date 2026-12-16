CC = gcc
CPPFLAGS = -Iinclude -Itests/stubs
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
BUILD = build

.DEFAULT_GOAL := check-contracts
.PHONY: check-contracts app app-stub test-queue test-doctors-stub clean

$(BUILD):
	mkdir -p $@

check-contracts:
	$(CC) $(CPPFLAGS) $(CFLAGS) -fsyntax-only tests/check_contracts.c tests/stubs/file_queue_stub.c tests/stubs/app_stubs.c

.PHONY: check-queue check-doctors check-console
check-queue: src/file_patients.c tests/test_file_patients.c
check-doctors: src/medecins.c tests/test_medecins.c tests/stubs/file_queue_stub.c
check-console: src/main.c src/saisie.c tests/stubs/app_stubs.c
check-queue check-doctors check-console:
	$(CC) $(CPPFLAGS) $(CFLAGS) -fsyntax-only $^

# These targets become runnable when their owners implement the TODOs.
app: | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/main.c src/saisie.c src/file_patients.c src/medecins.c -o $(BUILD)/hospital

app-stub: | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/main.c src/saisie.c tests/stubs/app_stubs.c -o $(BUILD)/hospital-stub

test-queue: | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_file_patients.c src/file_patients.c -o $(BUILD)/test-queue
	./$(BUILD)/test-queue

test-doctors-stub: | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_medecins.c src/medecins.c tests/stubs/file_queue_stub.c -o $(BUILD)/test-doctors-stub
	./$(BUILD)/test-doctors-stub

clean:
	rm -rf $(BUILD)
