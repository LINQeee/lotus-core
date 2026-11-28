#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include "functions.h"

int randomNum(int min, int max) {
    static bool seeded;
    if (!seeded) {
        srand((unsigned)time(NULL));
        seeded = true;
    }
    return rand() % (max - min + 1) + min;
}
