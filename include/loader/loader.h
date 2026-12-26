#include <string>
#include <vector>
#include <windows.h>

namespace SSE2Wrapper {

    class PELoader {
    public:
        PELoader();
        ~PELoader();

        // Loads a PE file and maps its sections into memory
        bool load_executable(const std::string& path);

        // Resolves imports and handles relocations
        bool initialize_guest();

        // Returns the base address of the loaded image
        void* get_base_address() const;

        // Returns the entry point of the guest program
        uintptr_t get_entry_point() const;

    private:
        void* base_address;
        uintptr_t entry_point;
        IMAGE_NT_HEADERS ntHeaders;
    };

}
