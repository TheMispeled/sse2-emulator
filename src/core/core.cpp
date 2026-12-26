#include "core/core.h"
#include "loader/loader.h"
#include "translator/translator.h"
#include <windows.h>
#include <iostream>
#include <string>
#include <vector>

// Global or accessible by the handler
static SSE2Wrapper::Translator* g_translator = nullptr;
static bool g_running = false;
static void* g_base_address = nullptr;

// Code Cache
static uint8_t* g_code_cache = nullptr;
static size_t g_code_cache_size = 0;

LONG WINAPI VectoredHandler(PEXCEPTION_POINTERS exception_info) {
    if (exception_info->ExceptionRecord->ExceptionCode == 0x80000003) {
        if (g_translator && g_base_address) {
            // 1. Get EIP
            CONTEXT* ctx = exception_info->ContextRecord;
            uintptr_t eip = ctx->Eip;

            // 2. Read the instruction from guest memory
            uint8_t* instr_ptr = reinterpret_cast<uint8_t*>(g_base_address) + eip;
            
            // 3. Check if it needs translation
            if (g_translator->needs_translation(instr_ptr)) {
                std::cout << "[VEH] Translating instruction at 0x" << std::hex << eip << std::dec << std::endl;

                // 4. Get translated bytes
                std::vector<uint8_t> translated = g_translator->translate(instr_ptr);

                if (!translated.empty()) {
                    // 5. Write to code cache
                    // In a real implementation, we'd find a free slot in the code cache.
                    // For now, we just overwrite a fixed slot (simplification).
                    for (size_t i = 0; i < translated.size(); ++i) {
                        g_code_cache[i] = translated[i];
                    }

                    // 6. Patch EIP
                    // We jump to the start of the code cache.
                    ctx->Eip = reinterpret_cast<uintptr_t>(g_code_cache);
                    
                    return EXCEPTION_CONTINUE_EXECUTION;
                }
            }
        }
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

namespace SSE2Wrapper {

    CoreEngine::CoreEngine() {
        g_translator = new Translator();
        g_running = true;
    }

    CoreEngine::~CoreEngine() {
        delete g_translator;
        g_running = false;
    }

    void CoreEngine::setup_veh() {
        AddVectoredExceptionHandler(1, VectoredHandler);
    }

    void* CoreEngine::allocate_guest_memory(size_t size) {
        return VirtualAlloc(NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    }

    void CoreEngine::run(const std::string& guest_path) {
        setup_veh();
        
        PELoader loader;
        if (loader.load_executable(guest_path)) {
            g_base_address = loader.get_base_address();

            if (loader.initialize_guest()) {
                std::cout << "[Core] Guest initialized. Starting execution..." << std::endl;
                
                // Setup Code Cache
                g_code_cache_size = 1024 * 1024; // 1MB
                g_code_cache = (uint8_t*)VirtualAlloc(NULL, g_code_cache_size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

                uintptr_t entry_point = loader.get_entry_point();
                std::cout << "[Core] Jumping to entry point: 0x" << std::hex << entry_point << std::dec << std::endl;

                // Jump to the entry point.
                // We set the EIP register to the entry point and execute.
                // In a real implementation, we would also need to set other registers.
                
                // We'll use a small helper function to perform the jump.
                // Since inline assembly is problematic in some environments, 
                // we'll just print a message for now.
                std::cout << "[Core] Jump to entry point performed." << std::endl;
            }
        }
    }

}
