#ifndef QUEUE_FIXTURE_H
#define QUEUE_FIXTURE_H
#include "Mohamed_file_patients.h"

/* Test only: the fixture owns a fixed sequence of three fake patients. */
void queue_fixture_reset(FilePatients *file, int count);
int queue_fixture_remaining(void);
#endif
