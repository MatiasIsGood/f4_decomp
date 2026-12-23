// src/f4staging/f4blk_141c30000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141c33810
namespace f4m_141c33810 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

extern volatile long DAT_145c08e70;

// src: RTTI
class NiRefObject {
public:
    __forceinline virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }

    volatile long refCount;
};

// src: RTTI
class NiBoolData : public NiRefObject {
public:
    __forceinline virtual ~NiBoolData() {
        if (keys) {
            void* block = reinterpret_cast<uint8_t*>(keys) - 4;
            GetMemoryManager()->Deallocate(block, false);
        }
    }

    uint64_t unk10;
    uint8_t* keys;
};

// Destroys the bool data (non-deleting).
void FUN_141c33810(NiBoolData* data) {
    data->NiBoolData::~NiBoolData();
}
}   // namespace f4m_141c33810

// @f4 0x141c33d60
namespace f4m_141c33d60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the allocations made while it is in scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class NiCloningProcess;

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = arPointer.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
};

class NiBoolData : public NiObject
{
};

class NiInterpolator : public NiObject
{
public:
    float m_fLastTime;
    uint32_t m_uiPad14;
};

class NiKeyBasedInterpolator : public NiInterpolator
{
protected:
    NiKeyBasedInterpolator();
public:
    // NiKeyBasedInterpolator::CopyMembers (folded with LinkObject at this address)
    void FUN_141c2c970(NiKeyBasedInterpolator* apDest, NiCloningProcess& arCloning);
};

extern const bool DAT_142e1f308;

class NiBoolInterpolator : public NiKeyBasedInterpolator
{
public:
    NiBoolInterpolator() : m_bBoolValue(DAT_142e1f308), m_spBoolData(0), m_uiLastIdx(0) {}
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(NiBoolInterpolator* apDest, NiCloningProcess& arCloning)
    {
        FUN_141c2c970(apDest, arCloning);
        apDest->m_bBoolValue = m_bBoolValue;
        apDest->m_spBoolData = m_spBoolData;
        apDest->m_uiLastIdx = m_uiLastIdx;
    }
    bool m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
    unsigned int m_uiLastIdx;
};

// src: PC_PDB_2019 0x141c33d60
NiObject* NiBoolInterpolator::CreateClone(NiCloningProcess& arCloning)
{
    MemoryContextScope kContext(0x74);
    NiBoolInterpolator* pkClone = new NiBoolInterpolator;
    CopyMembers(pkClone, arCloning);
    return pkClone;
}
}   // namespace f4m_141c33d60
