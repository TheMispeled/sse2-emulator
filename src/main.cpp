#include <stdio.h>
#include "loader/loader.h"
#include "core/core.h"
#include "translator/translator.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <path_to_guest_exe>\n", argv[0]);
        return 1;
    }

    const char* guest_path = argv[1];
    printf("[Main] Loading guest: %s\n", guest_path);

    SSE2Wrapper::CoreEngine engine;
    engine.run(guest_path);

    return 0;
}
