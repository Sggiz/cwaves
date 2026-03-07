
#include <stdlib.h>
// #include <stdio.h>

#include "data.h"
#include "Audio/audio.h"
#include "Interface/interface.h"

static paTestData data;

int main() {
    data.freq = 144.f;
    for (int k = 0; k < NB_HARMONICS; k++) {
        data.amp[k] = 0.5f;
    }

    paStartup(&data);

    interfaceLoop(&data);

    paCleanup();

    return 0;
}


