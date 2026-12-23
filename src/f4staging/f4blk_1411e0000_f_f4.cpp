// src/f4staging/f4blk_1411e0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1411ef140
namespace f4m_1411ef140 {
extern "C" void FUN_141b10fd0(void* apAllocator);
extern "C" void FUN_141b10d00(void* apBase);

extern long DAT_145c08e70;

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arRHS);
    void* pData;
};

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    long m_uiRefCount;
};

struct DebugArray_1411ef140 {
    DebugArray_1411ef140()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class CombatPathingDebugData : public NiRefObject {
public:
    CombatPathingDebugData(const BSFixedString& arName);
    virtual ~CombatPathingDebugData();

    DebugArray_1411ef140 kArray;
    void* pUnk28;
    struct Named {
        Named(const BSFixedString& arName) : uiUnk30(0), kName(arName) {}
        uint32_t uiUnk30;
        BSFixedString kName;
    } kNamed;
};

// src: PC_PDB_2019 0x1411ef140
CombatPathingDebugData::CombatPathingDebugData(const BSFixedString& arName) : pUnk28(0), kNamed(arName)
{
}
}   // namespace f4m_1411ef140
