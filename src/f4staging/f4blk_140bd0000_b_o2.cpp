// src/f4staging/f4blk_140bd0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140bdb7a0
namespace f4m_140bdb7a0 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long iRefCount;    // 0x08
};

class TESObjectREFR
{
public:
    char pad00[0x20];
    BSHandleRefObject kHandleRefObject;     // 0x20 (BSHandleRefObject base)
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->kHandleRefObject.IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->kHandleRefObject.DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->kHandleRefObject.IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->kHandleRefObject.DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

template <class T>
class BSTArray_140bdb7a0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

namespace VATSMenuPrivate {

struct TargetHeading
{
    uint32_t uiTargetIndex;
    float fHeading;
};

class VatsMenuObj
{
public:
    char pad000[0x220];
    BSTArray_140bdb7a0<NiPointer<TESObjectREFR> > TargetsA;          // 0x220
    BSTArray_140bdb7a0<TargetHeading> TargetsByHeadingA;             // 0x238
    char pad250[0x1230 - 0x250];
    unsigned int uiHeadingTargetIndex;                               // 0x1230

private:
    bool GetCurrentTarget(NiPointer<TESObjectREFR>& aspTarget);
};

// src: PC_PDB_2019 0x140bdb7a0
bool VatsMenuObj::GetCurrentTarget(NiPointer<TESObjectREFR>& aspTarget)
{
    if (uiHeadingTargetIndex < TargetsByHeadingA.size)
        aspTarget = TargetsA[TargetsByHeadingA[uiHeadingTargetIndex].uiTargetIndex];
    else
        aspTarget = 0;
    return aspTarget.m_pObject != 0;
}

}
}   // namespace f4m_140bdb7a0
