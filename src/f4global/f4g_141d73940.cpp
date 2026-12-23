#include "f4_common.h"

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

struct ScopedMemoryContext_141d73940
{
    explicit ScopedMemoryContext_141d73940(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141d73940() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void* bhkSystemMalloc(int nbytes, int align);

class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();
    friend void* ::bhkSystemMalloc(int nbytes, int align);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

// src: PC_PDB_2019 0x141d73940
void* bhkSystemMalloc(int nbytes, int align)
{
    ScopedMemoryContext_141d73940 scope(0x32);
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(nbytes, align, true);
}
