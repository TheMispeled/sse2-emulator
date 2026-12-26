#pragma once
#include <cstdint>

namespace SSE2Wrapper {

    struct CPUState {
        uint32_t eax, ebx, ecx, edx;
        uint32_t esi, edi, ebp, esp;
        uint32_t eflags;
        uint32_t ip;
        uint32_t mm0, mm1, mm2, mm3, mm4, mm5, mm6, mm7;
        uint32_t mm8, mm9, mm10, mm11, mm12, mm13, mm14, mm15;
    };

    class Arch {
    public:
        static void SaveContext(void* context);
        static void RestoreContext(void* context);
    };

}
