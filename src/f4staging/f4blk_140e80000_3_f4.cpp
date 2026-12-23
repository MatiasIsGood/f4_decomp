// src/f4staging/f4blk_140e80000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x140e83600
namespace f4m_140e83600 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiMoveCount = (size - auiIndex - auiCount) < auiCount ? (size - auiIndex - auiCount) : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};


// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESBoundObject;

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, its base object at 0xe0)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char cData030[0xb0];
    TESBoundObject* pObjectReference;   // 0xe0
};

enum PACKAGE_OBJECT_TYPE
{
    PACKAGE_OBJECT_TYPE_NONE = 0,
};

enum PACK_TARG_TYPE
{
    PACK_TARG_TYPE_REF = 0,
    PACK_TARG_TYPE_OBJECT = 1,
    PACK_TARG_TYPE_OBJECT_TYPE = 2,
    PACK_TARG_TYPE_ALIAS = 3,
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    bool HasObjects(TESBoundObject* apObject, PACKAGE_OBJECT_TYPE aeObjectType, int aiCount, unsigned int auiRefID, PACKAGE_OBJECT_TYPE& areFoundType) const;
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
};

TESBoundObject* FUN_140729530(const PackageTarget* apTarget);   // PackageTarget::GetTargObject

// src: PC_PDB_2019 (TESPackage: its target at 0x40)
class TESPackage
{
public:
    char cData00[0x40];
    PackageTarget* pPackTarg;   // 0x40
};

// src: PC_PDB_2019 (MiddleHighProcessData: the object type found at 0x490)
struct MiddleHighProcessData
{
    char cData000[0x490];
    PACKAGE_OBJECT_TYPE eFoundObjectType;   // 0x490
};

// src: PC_PDB_2019 (AIProcess: middleHigh at 0x08, the current package at 0x20, its target reference at 0x30)
class AIProcess
{
public:
    char cData00[0x08];
    MiddleHighProcessData* middleHigh;   // 0x08
    char cData10[0x10];
    TESPackage* pCurrentPackage;         // 0x20
    char cData28[0x08];
    BSPointerHandle<TESObjectREFR> hTarget;   // 0x30

private:
    bool CheckIfHasObject_LowOrMiddleHigh(Actor* apActor, int aiCount);
};

// Whether the actor has what its package targets (aiCount of an object or of an object type, or the target reference).
// src: PC_PDB_2019 0x140e83600
bool AIProcess::CheckIfHasObject_LowOrMiddleHigh(Actor* apActor, int aiCount)
{
    bool bResult = false;
    PackageTarget* pTarget = pCurrentPackage->pPackTarg;
    if (pTarget)
    {
        const PACK_TARG_TYPE eType = pTarget->GetTargType();
        PACKAGE_OBJECT_TYPE eLocalType = PACKAGE_OBJECT_TYPE_NONE;
        PACKAGE_OBJECT_TYPE& reFoundType = middleHigh ? middleHigh->eFoundObjectType : eLocalType;
        switch (eType)
        {
        case PACK_TARG_TYPE_REF:
        case PACK_TARG_TYPE_ALIAS:
        {
            BSPointerHandle<TESObjectREFR> hRef = hTarget;
            NiPointer<TESObjectREFR> spTarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spTarget);
            if (spTarget)
                bResult = apActor->HasObjects(spTarget->pObjectReference, PACKAGE_OBJECT_TYPE_NONE, 1, spTarget->iFormID, reFoundType);
            break;
        }
        case PACK_TARG_TYPE_OBJECT:
            bResult = apActor->HasObjects(FUN_140729530(pTarget), PACKAGE_OBJECT_TYPE_NONE, aiCount, 0, reFoundType);
            break;
        case PACK_TARG_TYPE_OBJECT_TYPE:
            bResult = apActor->HasObjects(0, pTarget->GetTargObjectType(), aiCount, 0, reFoundType);
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_140e83600
