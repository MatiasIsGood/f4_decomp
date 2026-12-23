#define _HAS_EXCEPTIONS 0
#include "f4_common.h"
#include <new>

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    // The engine heap lives in a static buffer that is constructed on first use.
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The game routes the global operators to its own heap.
inline void* __cdecl operator new(size_t aSize)
{
    return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
}

inline void __cdecl operator delete(void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

#include <vector>

// src: PC_PDB_2019 0x142933470
template void std::vector<short, std::allocator<short> >::_Reallocate(size_t _Count);
