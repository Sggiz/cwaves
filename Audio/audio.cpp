#include "audio.h"

#include <stdlib.h>
#include <stdio.h>
#include <cmath>

#include "../portaudio/include/portaudio.h"

#define SAMPLE_RATE 44100.0

static int paCallback(
        const void *inputBuffer, void *outputBuffer,
        unsigned long framesPerBuffer,
        const PaStreamCallbackTimeInfo *timeInfo,
        PaStreamCallbackFlags statusFlags,
        void *userData
) {
    paTestData *data = (paTestData*)userData;
    float *out = (float*)outputBuffer;
    (void) inputBuffer;

    for (int i=0; i<framesPerBuffer; i++) {
        out[2*i] = 0;
        out[2*i+1] = 0;
        for (int k = 0; k < NB_HARMONICS; k++) {
            out[2*i] += data->amp[k] * sin(
                2 * PI * data->freq * (k+1) * data->t + data->phase[k]
            ); 
            out[2*i + 1] += data->amp[k] * sin(
                2 * PI * data->freq * (k+1) * data->t + data->phase[k]
            );
        }
        data->t += 1 / SAMPLE_RATE;
    }
    return 0;
}

static void check(PaError err) {
    if (err != paNoError) {
        printf("Portaudio error: %s\n", Pa_GetErrorText(err));
        exit(EXIT_FAILURE);
    }
}

PaError err;
PaStream *stream;

void paStartup(void *userData) {
    check( Pa_Initialize() );
    check( Pa_OpenDefaultStream(
                &stream, 0, 2, paFloat32,
                SAMPLE_RATE, 256,
                paCallback, userData
            ) );
    check( Pa_StartStream(stream) );
}

void paCleanup() {
    check( Pa_StopStream(stream) );
    check( Pa_CloseStream(stream) );
    check( Pa_Terminate() );
}




