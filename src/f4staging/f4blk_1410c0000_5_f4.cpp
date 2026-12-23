// src/f4staging/f4blk_1410c0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1410c5810
namespace f4m_1410c5810 {
// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void FUN_141b10fd0(BSTArrayHeapAllocator* pAllocator);
void FUN_141b10d00(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
};


extern unsigned int DAT_145c08e70;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&DAT_145c08e70)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019 0x1410c5810
// Game/AI/Combat/CombatBehaviorResource.cpp

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& kOther);

    void* pData;  // BSStringPool::Entry*
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class CombatBehaviorThread;
class CombatBehaviorResource;

class CombatBehaviorController
{
public:
    void AddResource(CombatBehaviorResource* apResource);
};

class CombatBehaviorResource : public NiRefObject
{
public:
    CombatBehaviorResource(CombatBehaviorController* apController, const BSFixedString& arResourceID);

    CombatBehaviorController* pController;
    BSFixedString ResourceID;
    CombatBehaviorThread* pOwner;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> InterruptedThreadStack;
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*>, BSTArrayHeapAllocator> ThreadArray;
};

CombatBehaviorResource::CombatBehaviorResource(CombatBehaviorController* apController, const BSFixedString& arResourceID)
    : pController(apController), ResourceID(arResourceID), pOwner(0)
{
    pController->AddResource(this);
}
}   // namespace f4m_1410c5810
