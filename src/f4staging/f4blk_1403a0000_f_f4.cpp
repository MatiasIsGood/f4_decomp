// src/f4staging/f4blk_1403a0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x1403af440
namespace f4m_1403af440 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1403af440
{
    explicit ScopedMemoryContext_1403af440(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1403af440() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Target_1403af440;
void FUN_140095f90(Target_1403af440* target, const char* name);

struct Cell_1403af440 {
    char pad[0x48];
    Target_1403af440* target;
};

bool FUN_1403af440(Cell_1403af440* self, const char* name)
{
    ScopedMemoryContext_1403af440 context(0x62);
    if (strlen(name))
        FUN_140095f90(self->target, name);
    return true;
}
}   // namespace f4m_1403af440

// @f4 0x1403aff30
namespace f4m_1403aff30 {
// src: PC_PDB_2019 0x1403aff30

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class EXTERIOR_DATA {
public:
    EXTERIOR_DATA() : iCellX(0), iCellY(0), pUnknown08(0), pUnknown10(0), pUnknown18(0), fUnknown20(0.0f), bUnknown24(false) {}
    ~EXTERIOR_DATA();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    int32_t iCellX;        // 0x00
    int32_t iCellY;        // 0x04
    void* pUnknown08;      // 0x08
    void* pUnknown10;      // 0x10
    void* pUnknown18;      // 0x18
    float fUnknown20;      // 0x20
    bool bUnknown24;       // 0x24
};

class INTERIOR_DATA {
public:
    INTERIOR_DATA();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char pad000[0x8c];
};

class TESObjectCELL {
public:
    void CreateCellData();
    bool IsInterior() const { return (sCellFlags & 1) != 0; }

    unsigned char pad000[0x40];
    unsigned short sCellFlags;   // 0x40
    unsigned char pad042[0xe];
    union {
        void* pCellData;
        EXTERIOR_DATA* pCellDataExterior;
        INTERIOR_DATA* pCellDataInterior;
    };                           // 0x50
};

void TESObjectCELL::CreateCellData()
{
    MemoryContextScope kContext(0x67);
    if (pCellData) {
        if (IsInterior())
            delete pCellDataInterior;
        else
            delete pCellDataExterior;
        pCellData = 0;
    }
    if (IsInterior())
        pCellDataInterior = new INTERIOR_DATA;
    else
        pCellDataExterior = new EXTERIOR_DATA;
}
}   // namespace f4m_1403aff30
