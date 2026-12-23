// src/f4staging/f4blk_140d10000_a_f4_mbstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "Actor.h"

// @f4 0x140d1ae30
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140d1ae30 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class HandleManager;

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// BSPointerHandleManager<>::HandleEntry (0x10)
struct HandleEntry {
    unsigned int iBits;            // 0x0
    unsigned int uiPad04;          // 0x4
    BSHandleRefObject* pObject;    // 0x8
};
extern HandleEntry DAT_1438cd030[];

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arSmartPointer)
{
    const unsigned int uiBits = arHandle.iBits;
    if (uiBits) {
        const unsigned int uiIndex = uiBits & 0x1FFFFF;
        const unsigned int uiAge = uiBits & 0x3E00000;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        arSmartPointer = static_cast<Actor*>(rEntry.pObject);
        if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
            || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        return FUN_140023870(arHandle, arSmartPointer);
    }
};

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    const T* pData = static_cast<const T*>(arArray.data);
    return pData[auiIndex];
}

class ProcessLists {
public:
    uint64_t uiUnk00;   // 0x0
    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandlesA;   // 0x40
};

class PlayerCharacter : public Actor {
};

extern ProcessLists* DAT_1458cee98;       // ProcessLists singleton
extern PlayerCharacter* DAT_145aa4388;    // PlayerCharacter singleton

class BGSImpactManager {
public:
    void KnockAreaEffect(TESObjectREFR* apRefObject, float afMagnitude, float afRadius);

private:
    void ApplyActorKnockEffect(Actor* apActor, const NiPoint3& arSourceLocation, float afMagnitude, float afRadiusSquared);
};

// src: PC_PDB_2019 0x140d1ae30
void BGSImpactManager::KnockAreaEffect(TESObjectREFR* apRefObject, float afMagnitude, float afRadius)
{
    const NiPoint3 sourceLocation = apRefObject->data.Location;
    const float fRadiusSquared = afRadius * afRadius;
    for (uint32_t i = 0; i < DAT_1458cee98->HighActorHandlesA.size; ++i) {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ArrayAt(DAT_1458cee98->HighActorHandlesA, i), spactor);
        if (spactor && spactor != apRefObject)
            ApplyActorKnockEffect(spactor, sourceLocation, afMagnitude, fRadiusSquared);
    }
    PlayerCharacter* pPlayer = DAT_145aa4388;
    if (pPlayer && apRefObject != pPlayer)
        ApplyActorKnockEffect(pPlayer, sourceLocation, afMagnitude, fRadiusSquared);
}
}   // namespace f4m_140d1ae30
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
