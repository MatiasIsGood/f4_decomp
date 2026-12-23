// MemoryManager.h: the engine's memory manager (header wave 2, 1 Dec 2026; standards Q5: use it, do not redefine it).
// Members from PC_PDB_2019 (names, parameters, addresses); the class's fields are not modelled yet, so use it through a
// pointer or MemoryManager::Instance(). The game declares Allocate and Deallocate protected; they are public here, and
// the shared symbol map binds the public spelling to the same addresses, so a call by name resolves as before.
#pragma once
#include "f4_common.h"

class ScrapHeap;

class MemoryManager {
public:
    // A scrap-heap buffer released at scope exit.  src: PC_PDB_2019 (8 bytes: pPtr)
    struct AutoScrapBuffer {
        AutoScrapBuffer();                                                                 // 0x141b0ec90
        AutoScrapBuffer(uint64_t size, uint64_t alignment);                                // 0x141b0ecc0
        ~AutoScrapBuffer();                                                                // 0x141b0ed40
        void* QPtr() const;                                                                // 0x1400493d0

        void* pPtr;
    };

    // Inline, as in the game (2 Dec 2026, RedWatchWanderer): the PDB's function statics cbuffer and uiinitFence, bound in
    // the shared symbol map; the body compiles to the kept copy 0x1400048a0 byte for byte, and the 1,357 tree units that
    // include this header give the same bytes with it.
    static MemoryManager& Instance()                                                      // 0x1400048a0
    {
        static char cbuffer[0x480];                                                       // 0x1438cc980 (sizeof(MemoryManager) in the PDB)
        static unsigned int uiinitFence;                                                  // 0x1438cce00
        if (uiinitFence != 2)
            UpdateInitState(cbuffer, &uiinitFence);
        return *reinterpret_cast<MemoryManager*>(cbuffer);
    }
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);                      // 0x141b0efd0
    void Deallocate(void* memory, bool aligned);                                          // 0x141b0f2e0
    ScrapHeap* GetThreadScrapHeap();                                                      // 0x141b0e470

protected:
    // Instance()'s first-use set-up (2 Dec 2026, RedWatchWanderer; PC_PDB_2019: protected static)
    static void UpdateInitState(char* buffer, unsigned int* initFence);                   // 0x141b0f450
};
