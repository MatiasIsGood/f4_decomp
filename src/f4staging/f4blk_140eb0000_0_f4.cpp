// src/f4staging/f4blk_140eb0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "MemoryManager.h"

// @f4 0x140eb0c20
#pragma push_macro("VSLOT")
namespace f4m_140eb0c20 {
#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject;

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC,
        KEYFRAMED,
        FROZEN,
        DEBRIS,
        NUM_PRESETS
    };
};

class hknpBSWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abAllowActivate);
    static bool Activate(NiAVObject* apObject, bool abActivate, bool abRecurse, bool abForce);

    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator!() const { return kHandle.iHandle == 0; }
    bool operator==(const BSPointerHandle& arRhs) const { return kHandle.iHandle == arRhs.kHandle.iHandle; }
    void Reset() { kHandle.iHandle = 0; }

    Handle kHandle;
};

// BSSimpleList<T> (layout as include/BSSimpleList.h: m_item +0, m_pkNext +8). Written here because the shared header
// does not declare the destructor, RemoveAll, the heap operator delete or Remove yet.
template <class T>
class BSSimpleList
{
public:
    ~BSSimpleList() { RemoveAll(0, 0); }

    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool IsEmpty() const { return !m_pkNext && !m_item; }

    void RemoveAll(void (*apDeallocateFn)(BSSimpleList<T>*, void*), void* apArg);

    __forceinline void Remove(const T& item)
    {
        if (!item)
            return;
        if (IsEmpty())
            return;
        BSSimpleList<T>* pNode = this;
        BSSimpleList<T>* pPrev = this;
        for (; pNode; pPrev = pNode, pNode = pNode->m_pkNext)
        {
            if (pNode->m_item == item)
                break;
        }
        if (!pNode)
            return;
        if (pNode == this)
        {
            BSSimpleList<T>* pNext = m_pkNext;
            if (pNext)
            {
                m_pkNext = pNext->m_pkNext;
                m_item = pNext->m_item;
                pNext->m_pkNext = 0;
                delete pNext;
            }
            else
            {
                m_item.Reset();
            }
        }
        else
        {
            pPrev->m_pkNext = pNode->m_pkNext;
            pNode->m_pkNext = 0;
            delete pNode;
        }
    }

    T m_item;
    BSSimpleList<T>* m_pkNext;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // +0x460

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // B8
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // noalias: the caller never reloads the smart pointer after this call (NOALIAS-ON-ADDRESS-TAKER recipe, as verified 0x140811bc0)
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

class PlayerCharacter : public TESObjectREFR
{
public:
    void HavokActivateDroppedReference();

    uint8_t pad0c0[0x880 - 0xc0];
    BSSimpleList<BSPointerHandle<TESObjectREFR> > DroppedRefList;   // 880
};

// src: PC_PDB_2019 0x140eb0c20
void PlayerCharacter::HavokActivateDroppedReference()
{
    if (DroppedRefList.IsEmpty())
        return;
    hknpBSWorld* pWorld = (pParentCell && pParentCell->GetHavokWorld()) ? pParentCell->GetHavokWorld()->pWorld : 0;
    BSSimpleList<BSPointerHandle<TESObjectREFR> >* pPrev = &DroppedRefList;
    BSSimpleList<BSPointerHandle<TESObjectREFR> >* pNode = &DroppedRefList;
    while (pNode && !pNode->IsEmpty())
    {
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pNode->m_item, spRef);
        if (spRef && !spRef->Get3D())
        {
            pPrev = pNode;
            pNode = pNode->m_pkNext;
        }
        else
        {
            if (spRef)
            {
                NiAVObject* p3D = spRef->Get3D();
                bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
                bhkWorld::SetMotion(p3D, hknpMotionPropertiesId::DYNAMIC, true, true, true);
                bhkWorld::Activate(p3D, true, true, false);
            }
            DroppedRefList.Remove(pNode->m_item);
            pNode = pPrev->m_pkNext;
        }
    }
}
}   // namespace f4m_140eb0c20
#pragma pop_macro("VSLOT")
