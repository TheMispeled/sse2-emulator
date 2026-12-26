#include <string>
#include <vector>
#include <cstdint>

namespace SSE2Wrapper {

    class CoreEngine {
    public:
        CoreEngine();
        ~CoreEngine();

        // Entry point for the wrapper
        void run(const std::string& guest_path);

    private:
        // Exception handling setup
        void setup_veh();
        
        // Memory management for guest
        void* allocate_guest_memory(size_t size);
    };

}
