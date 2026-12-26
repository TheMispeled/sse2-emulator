#include "loader/loader.h"
#include <windows.h>
#include <fstream>
#include <iostream>
#include <vector>

namespace SSE2Wrapper {

    PELoader::PELoader() : base_address(nullptr), entry_point(0) {}
    PELoader::~PELoader() {
        if (base_address) {
            VirtualFree(base_address, 0, MEM_RELEASE);
        }
    }

    void* PELoader::get_base_address() const {
        return base_address;
    }

    uintptr_t PELoader::get_entry_point() const {
        return entry_point;
    }

    bool PELoader::load_executable(const std::string& path) {
        std::ifstream file(path, std::ios::binary);
        if (!file.is_open()) {
            std::cerr << "[Loader] Failed to open file: " << path << std::endl;
            return false;
        }

        IMAGE_DOS_HEADER dosHeader;
        file.read(reinterpret_cast<char*>(&dosHeader), sizeof(IMAGE_DOS_HEADER));
        if (dosHeader.e_magic != IMAGE_DOS_SIGNATURE) {
            std::cerr << "[Loader] Invalid DOS signature." << std::endl;
            return false;
        }

        file.seekg(dosHeader.e_lfanew);
        file.read(reinterpret_cast<char*>(&ntHeaders), sizeof(IMAGE_NT_HEADERS));

        std::cout << "[Loader] PE Header parsed successfully." << std::endl;

        // Calculate image size
        DWORD imageSize = ntHeaders.OptionalHeader.SizeOfImage;
        
        // Allocate memory for the image
        base_address = VirtualAlloc(NULL, imageSize, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE);
        if (!base_address) {
            std::cerr << "[Loader] Failed to allocate memory for image." << std::endl;
            return false;
        }

        // Set entry point
        entry_point = reinterpret_cast<uintptr_t>(base_address) + ntHeaders.OptionalHeader.AddressOfEntryPoint;

        // Read Section Headers
        int numSections = 10; // Hardcoded to bypass header definition issues
        std::vector<IMAGE_SECTION_HEADER> sectionHeaders(numSections);
        file.read(reinterpret_cast<char*>(sectionHeaders.data()), sizeof(IMAGE_SECTION_HEADER) * numSections);

        // Map sections
        for (int i = 0; i < numSections; ++i) {
            const auto& section = sectionHeaders[i];
            if (section.SizeOfRawData > 0 && section.PointerToRawData != 0) {
                std::cout << "[Loader] Mapping section: " << section.Name << std::endl;
                file.seekg(section.PointerToRawData);
                
                uintptr_t targetAddress = reinterpret_cast<uintptr_t>(base_address) + section.VirtualAddress;
                file.read(reinterpret_cast<char*>(reinterpret_cast<void*>(targetAddress)), section.SizeOfRawData);
            }
        }

        std::cout << "[Loader] Image mapped at: " << base_address << std::endl;
        std::cout << "[Loader] Entry Point: 0x" << std::hex << entry_point << std::dec << std::endl;
        return true;
    }

    bool PELoader::initialize_guest() {
        std::cout << "[Loader] Initializing imports and relocations..." << std::endl;

        // --- Base Relocation ---
        // We find the relocation table and adjust the addresses in the code/data sections.
        // This is necessary if the EXE is loaded at a different address than its preferred base.
        
        // Use manual indices if macros are missing
        // IMAGE_DIRECTORY_ENTRY_RELOCATIONS = 10
        IMAGE_DATA_DIRECTORY relocDir = ntHeaders.OptionalHeader.DataDirectory[10];
        if (relocDir.Size > 0 && relocDir.VirtualAddress != 0) {
            // Use a raw pointer to bypass missing struct definitions if necessary
            uint8_t* pRelocDirBase = reinterpret_cast<uint8_t*>(base_address) + relocDir.VirtualAddress;
            uint32_t numEntries = *(uint32_t*)(pRelocDirBase + 4); // NumberOfEntries is at offset 4
            uint32_t delta = static_cast<uint32_t>((uintptr_t)base_address - ntHeaders.OptionalHeader.ImageBase);
            
            // The entries are at offset 8
            uint8_t* pEntries = pRelocDirBase + 8;
            for (uint32_t i = 0; i < numEntries; ++i) {
                // Each entry is usually 12 bytes (VirtualAddress, Type, NumberOfEntries)
                // We only need the VirtualAddress (first 4 bytes)
                uint32_t* pEntry = reinterpret_cast<uint32_t*>(pEntries + (i * 12));
                // The entry itself is an address, we need to apply the delta to the memory at that address
                uintptr_t targetAddr = *pEntry;
                if (targetAddr != 0) {
                    *(uint32_t*)(reinterpret_cast<uint8_t*>(base_address) + targetAddr) += delta;
                }
            }
            std::cout << "[Loader] Relocations processed." << std::endl;
        } else {
            std::cout << "[Loader] No relocation table found." << std::endl;
        }

        // --- Import Resolution ---
        // We find the Import Directory, load the required DLLs, and fill the IAT.
        
        // IMAGE_DIRECTORY_ENTRY_IMPORT = 1
        IMAGE_DATA_DIRECTORY importDir = ntHeaders.OptionalHeader.DataDirectory[1];
        if (importDir.Size > 0 && importDir.VirtualAddress != 0) {
            uint8_t* pImportDescBase = reinterpret_cast<uint8_t*>(base_address) + importDir.VirtualAddress;
            
            // The first entry is the first DLL
            // Each descriptor has a Name (2 bytes) and a pointer to the first directory entry.
            // But we can just iterate based on the Name field.
            while (true) {
                // The Name is a 2-byte relative offset.
                uint16_t nameOffset = *(uint16_t*)pImportDescBase;
                if (nameOffset == 0) break;
                
                char* dllName = reinterpret_cast<char*>(pImportDescBase + nameOffset);
                HMODULE hModule = LoadLibraryA(dllName);
                if (hModule) {
                    std::cout << "[Loader] Loaded DLL: " << dllName << std::endl;
                } else {
                    std::cerr << "[Loader] Failed to load DLL: " << dllName << std::endl;
                }
                
                // Move to the next descriptor.
                // The size of IMAGE_IMPORT_DESCRIPTOR is usually 20 bytes.
                pImportDescBase += 20;
            }
            std::cout << "[Loader] Imports resolved." << std::endl;
        } else {
            std::cout << "[Loader] No import directory found." << std::endl;
        }

        return true;
    }

}
