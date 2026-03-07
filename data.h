#ifndef DATA_H
#define DATA_H

#define NB_HARMONICS 20

typedef struct {
    float freq;
    float amp[NB_HARMONICS];
    float t;
} paTestData;

#endif
