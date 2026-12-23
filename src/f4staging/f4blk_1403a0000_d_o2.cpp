// src/f4staging/f4blk_1403a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403ad000
namespace f4m_1403ad000 {
struct MemoryManager;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern bool DAT_1436e9c18;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);

inline void DeallocateMemory(void* ptr)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

class ExtraDataList
{
public:
    void RemoveNonPersistentCellData();
};

struct EXTERIOR_DATA
{
    ~EXTERIOR_DATA();
};

void FUN_1403acb40(EXTERIOR_DATA* data);

struct INTERIOR_DATA;
class BGSLightingTemplate;

class TESObjectCELL
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void ClearData();

    uint8_t unk08[0x38];
    uint16_t sCellFlags;                    // 0x40
    uint16_t sCellGameFlags;                // 0x42
    uint8_t cCellState;                     // 0x44
    bool bAutoWaterLoaded;                  // 0x45
    bool bCellDetached;                     // 0x46
    ExtraDataList* spExtraList;             // 0x48
    union
    {
        void* pCellData;
        EXTERIOR_DATA* pCellDataExterior;
        INTERIOR_DATA* pCellDataInterior;
    };                                      // 0x50
    uint8_t unk58[0xd8 - 0x58];
    BGSLightingTemplate* pLightingTemplate; // 0xd8
    uint8_t unkE0[0xec - 0xe0];
    uint16_t usVisCalcDate;                 // 0xec
    uint16_t usPreCombineDate;              // 0xee
};

// src: PC_PDB_2019 0x1403ad000
void TESObjectCELL::ClearData()
{
    AllocationContextScope scope;
    scope.Enter(0x67);

    spExtraList->RemoveNonPersistentCellData();

    if ((sCellFlags & 1) != 0)
    {
        DeallocateMemory(pCellDataInterior);
    }
    else
    {
        EXTERIOR_DATA* exterior = pCellDataExterior;
        if (exterior)
        {
            FUN_1403acb40(exterior);
            DeallocateMemory(exterior);
        }
    }

    pCellData = 0;
    pLightingTemplate = 0;
    if (DAT_1436e9c18)
    {
        usVisCalcDate = 0;
        usPreCombineDate = 0;
    }

    scope.Leave();
}
}   // namespace f4m_1403ad000

// @f4 0x1403ad0d0
namespace f4m_1403ad0d0 {
class TESObjectCELL;

int FUN_1403ad0d0(const TESObjectCELL*)
{
    return 0;
}
}   // namespace f4m_1403ad0d0

// @f4 0x1403add10
namespace f4m_1403add10 {
struct TESObjectCELL;

struct LoadGameBuffer
{
    void* const* vtable;
    char* data;
    void* heap;
    uint32_t capacity;
    void* loadContext;
};

struct FormLoadState
{
    void* form;
    uint32_t changeFlags;
    void* source;
    void* referenceTable;
    uint16_t version;
    uint8_t formType;
};

struct LoadFormBuffer : LoadGameBuffer
{
    FormLoadState formState;
};

extern void* const DAT_142c56c68[];
void FUN_140d069a0(LoadGameBuffer* buffer);
void FUN_140d06340(FormLoadState* state);
void FUN_1403add60(TESObjectCELL* cell, LoadFormBuffer* buffer);
void FUN_140d069d0(LoadGameBuffer* buffer);

void FUN_1403add10(TESObjectCELL* cell)
{
    LoadFormBuffer buffer;
    FUN_140d069a0(&buffer);
    FUN_140d06340(&buffer.formState);
    buffer.vtable = DAT_142c56c68;
    FUN_1403add60(cell, &buffer);
    FUN_140d069d0(&buffer);
}
}   // namespace f4m_1403add10
