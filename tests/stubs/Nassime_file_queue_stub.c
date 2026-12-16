#include <stddef.h>
#include "Nassime_queue_fixture.h"

/* TEST ONLY. Not a linked list and not a production queue. */
static const Patient fixture[] = {
    {2, "P2", 1, 565},
    {3, "P3", 2, 545},
    {4, "P4", 2, 545}
};
static int cursor;
static int total;

void queue_fixture_reset(FilePatients *file, int count)
{
    cursor = 0;
    total = count < 0 ? 0 : (count > 3 ? 3 : count);
    file->tete = NULL; /* Fake fixture; never traverse this as a real list. */
    file->taille = total;
}

int queue_fixture_remaining(void)
{
    return total - cursor;
}

int defilerPatient(FilePatients *file, Patient *patient)
{
    if (file == NULL || patient == NULL || cursor >= total) return 0;
    *patient = fixture[cursor++];
    file->taille = total - cursor;
    return 1;
}
