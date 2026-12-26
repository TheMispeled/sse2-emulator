#include "core/core.h"
#include "loader/loader.h"
#include "translator/translator.h"
#include <iostream>
#include <vector>
#include <cassert>

// A simple test to verify that the translation logic correctly identifies and "translates" SSE2 opcodes.
void test_translation_logic() {
    SSE2Wrapper::Translator translator;

    // Test cases: (Opcode, Expected translation present)
    struct TestCase {
        uint8_t opcode;
        bool expected;
    };

    std::vector<TestCase> tests = {
        {0x5A, true},  // ADDPD
        {0x5C, true},  // MULPD
        {0x5D, true},  // DIVPD
        {0x58, true},  // MOVAPS
        {0x90, false}, // NOP (Not SSE2)
        {0x01, false}   // ADD (Not SSE2)
    };

    for (const auto& test : tests) {
        bool result = translator.needs_translation(&test.opcode);
        std::cout << "Opcode 0x" << std::hex << (int)test.opcode 
                  << " needs translation: " << (result ? "Yes" : "No") 
                  << (result == test.expected ? " [PASS]" : " [FAIL]") 
                  << std::dec << std::endl;
        assert(result == test.expected);
    }

    std::cout << "All translation tests passed!" << std::endl;
}

int main() {
    std::cout << "Running Translator Unit Tests..." << std::endl;
    test_translation_logic();
    return 0;
}
