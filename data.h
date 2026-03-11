#ifndef DATA_H
#define DATA_H

#define NB_HARMONICS 40
#define PI 3.1415926535

typedef struct {
    float freq;
    float amp[NB_HARMONICS];
    float phase[NB_HARMONICS];
} fourierSeries;

typedef struct {
    fourierSeries *fs;
    float t;
    float master;
} globalData;

#endif
