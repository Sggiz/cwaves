
#include <stdlib.h>
// #include <stdio.h>

#include "data.h"
#include "Audio/audio.h"
#include "Interface/interface.h"

static globalData *data;

int main() {
    data = (globalData *)malloc(sizeof(globalData));

    data->t = 0.f;
    data->master = 0.3f;

    fourierSeries *fs = (fourierSeries *)malloc(sizeof(fourierSeries));
    fs->freq = 110.f;
    for (int k = 1; k < NB_HARMONICS; k++) {
        fs->amp[k] = 0.0f;
        fs->phase[k] = 0.f;
    }
    fs->amp[0] = 1.f;
    data->fs = fs;

    paStartup(data);

    interfaceLoop(data);

    paCleanup();

    free(fs);
    free(data);
    return 0;
}


