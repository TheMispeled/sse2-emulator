#include <iostream>
#include <string>
#include "core/core.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: sse2_wrapper.exe <path_to_guest_exe>" << std::endl;
        return 1;
    }

    std::string guest_path = argv[1];
    std::cout << "Loading guest: " << guest_path << std::endl;

    SSE2Wrapper::CoreEngine engine;
    engine.run(guest_path);

    return 0;
}
