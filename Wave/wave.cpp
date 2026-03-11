#include "wave.h"

#include <cmath>
// #include <fftw3.h>

// Helpers

static float arrayMax(float *array, int n) {
    float max = 0.f;
    for (int k = 0; k < n; k++) {
        if (array[k] > max) max = array[k];
    }
    return max;
}

static int arrayArgmax(float *array, int n) {
    if (n == 1) return 1;
    int maxi = 0;
    for (int k = 1; k < n; k++) {
        if (array[k] > array[maxi]) maxi = k;
    }
    return maxi;
}

// Fourier Series manipulation

void normaliseFS(fourierSeries *fs) {
    float max = arrayMax(fs->amp, NB_HARMONICS);
    for (int k = 0; k < NB_HARMONICS; k++) {
        fs->amp[k] = fs->amp[k] / max;
    }
}

float evaluateFS(fourierSeries *fs, float t) {
    float s = 0.;
    for (int k = 0; k < NB_HARMONICS; k++) {
        s += fs->amp[k] * sin( 2 * PI * fs->freq * (k+1) * t + fs->phase[k] );
    }
    return s;
}
 

