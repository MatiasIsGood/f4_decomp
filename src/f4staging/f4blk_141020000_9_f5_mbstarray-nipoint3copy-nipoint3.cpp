// src/f4staging/f4blk_141020000_9_f5_mbstarray-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include <DirectXMath.h>
#include <new>

// @f4 0x141029750
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NDEBUG")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141029750 {
#define NDEBUG
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

extern SettingT<GameSettingCollection> fMovementTargetAvoidRadiusMult;
extern SettingT<GameSettingCollection> fMovementTargetAvoidRadius;
extern SettingT<GameSettingCollection> fMovementTargetAvoidCost;

namespace Private {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    unsigned char pad_000c[0x4];
};
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* p = m_pObject;
        if (p)
            p->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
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

class HandleManager;

struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


class CombatUtilities {
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);
};

class BSPathingAvoidNode {
public:
    NiPoint3 Position;
    NiPoint3 Direction;
    float fRadius;
    float fCost;
    unsigned int uiFlags;
};

namespace Private {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& arItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        T* pItem = static_cast<T*>(this->data) + uiIndex;
        if (pItem)
            new (pItem) T(arItem);
        return uiIndex;
    }
    T& operator[](unsigned int i) const { return static_cast<T*>(this->data)[i]; }
};
}

class BSPathingAvoidNodeArray : public Private::BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator> {
public:
    BSPathingAvoidNodeArray() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void*) {}

    unsigned int uiRefCount;
};

class CombatTarget {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    char pad_0004[0xd0 - 4];
};

template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spPtr);
        pPtr = spPtr;
    }
    operator T*() const { return pPtr; }
    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatGroup {
public:
    BSPathingAvoidNodeArray* CreateMovementAvoidNodeArray(Actor* apActor, const NiPoint3& arDestination, float afExtraRadius,
                                                          BSPathingAvoidNodeArray* apExistingAvoidNodeArray, Actor* apIgnoreActor) const;

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    Private::BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
};

// src: PC_PDB_2019 0x141029750
BSPathingAvoidNodeArray* CombatGroup::CreateMovementAvoidNodeArray(Actor* apActor, const NiPoint3& arDestination, float afExtraRadius,
                                                                   BSPathingAvoidNodeArray* apExistingAvoidNodeArray, Actor* apIgnoreActor) const
{
    Private::NiPoint3A destination;
    destination.x = arDestination.x;
    destination.y = arDestination.y;
    destination.z = arDestination.z;
    Private::NiPoint3A sum;
    _mm_store_ps(&sum.x, DirectX::XMVectorAdd(_mm_load_ps(&apActor->data.Location.x), _mm_load_ps(&destination.x)));
    Private::NiPoint3A half;
    _mm_store_ps(&half.x, DirectX::XMVectorMultiply(DirectX::XMVectorReciprocal(DirectX::XMVectorReplicate(2.0f)), _mm_load_ps(&sum.x)));
    NiPoint3 center = half;

    float fX = arDestination.x - center.x;
    float fZ = arDestination.z - center.z;
    float fY = arDestination.y - center.y;
    float fRadiusMult = fMovementTargetAvoidRadiusMult.uValue.f;
    float fRadiusSquared = (fY * fY + fX * fX + fZ * fZ + afExtraRadius * afExtraRadius) * (fRadiusMult * fRadiusMult);

    BSPathingAvoidNodeArray* pArray = apExistingAvoidNodeArray;
    unsigned int uiCount = TargetArray.size;
    for (unsigned int i = 0; i < uiCount; ++i) {
        CombatHandlePtr<Actor> sptarget(TargetArray[i].hTarget);
        if (sptarget && sptarget != apIgnoreActor &&
            CombatUtilities::CalculateDistanceSquared(sptarget, center) < fRadiusSquared) {
            if (!pArray)
                pArray = new BSPathingAvoidNodeArray;
            BSPathingAvoidNode node;
            node.Position = static_cast<Actor*>(sptarget)->data.Location;
            node.fRadius = fMovementTargetAvoidRadius.uValue.f;
            node.fCost = fMovementTargetAvoidCost.uValue.f;
            node.uiFlags = 0;
            pArray->Add(node);
        }
    }
    return pArray;
}
}   // namespace f4m_141029750
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NDEBUG")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
