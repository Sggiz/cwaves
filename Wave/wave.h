#ifndef WAVE_H
#define WAVE_H

#include "../data.h"

void normaliseFS(fourierSeries *fs);
float evaluateFS(fourierSeries *fs, float t);

#endif
