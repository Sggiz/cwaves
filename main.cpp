
#include <stdlib.h>
// #include <stdio.h>

#include "data.h"
#include "Audio/audio.h"
#include "Interface/interface.h"

static paTestData data = { 120.f, {0.5f} };

int main() {
    paStartup(&data);

    interfaceLoop(&data);

    paCleanup();

    return 0;
}


