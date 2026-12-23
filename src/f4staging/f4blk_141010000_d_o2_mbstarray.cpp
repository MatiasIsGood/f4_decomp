// src/f4staging/f4blk_141010000_d_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14101d270
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14101d270 {
#define BSTARRAY_SPECIAL_MEMBERS

extern volatile long DAT_145c08e70;

// src: PC_PDB_2019 class layouts
class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
protected:
    virtual void DeleteThis();
public:
    unsigned int m_uiRefCount;
    unsigned char pad_000c[0x4];
};

class CombatObjectBase : public NiRefObject {};

struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct Link { void* target; Link() : target(0) {} };

class CombatMantlePathController : public CombatObjectBase, public Link {
public:
    __forceinline CombatMantlePathController() throw() : pathData(0) {}
    PathArray waypoints;
    void* pathData;
    virtual ~CombatMantlePathController();
};

template <class T, class B> class BSTDerivedCreator {
public:
    virtual B* Create() const;
};

// src: PC_PDB_2019 0x14101d270
template <> CombatObjectBase* BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>::Create() const
{
    void* memory = MemoryManager::Instance().Allocate(sizeof(CombatMantlePathController), 0, false);
    CombatObjectBase* created = 0;
    if (memory)
        created = new (memory) CombatMantlePathController;
    return created;
}
}   // namespace f4m_14101d270
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
