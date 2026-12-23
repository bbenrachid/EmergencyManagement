CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
APP = build/EmergencyManagement
SOURCES = $(wildcard src/*.c)

.PHONY: app run clean

app: $(APP)
	@mkdir -p data

$(APP): $(SOURCES) $(wildcard include/*.h) Makefile
	@mkdir -p build
	$(CC) $(CFLAGS) -Iinclude $(SOURCES) -o $@

run: app
	./$(APP)

clean:
	$(RM) $(APP)
