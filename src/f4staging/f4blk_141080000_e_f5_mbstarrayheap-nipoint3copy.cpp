// src/f4staging/f4blk_141080000_e_f5_mbstarrayheap-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "AITimeStamp.h"

// @f4 0x14108e9c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14108e9c0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14108e9c0 (function name and parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases and layouts of the stand-in types)

class HandleManager;

// src: PDB 1.10.155 (the handle class template, its zeroing default constructor, its copy constructor and the bits member)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahObject) : iBits(ahObject.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class Actor;

// src: PDB 1.10.155 (the smart pointer: members, the constructor, the destructor, the assignment from a pointer,
// the conversion and the dereference, getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// src: PDB 1.10.155 (base, the size, 0x490)
class Actor : public TESForm, public BSHandleRefObject
{
public:
    ActorHandle GetActorHandle();

    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
// the handle table of BSPointerHandleManager<BSUntypedPointerHandle<21,5> > (src: PDB 1.10.155): one instance of a
// class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];
// src: PDB 1.10.155 (the interface and GetSmartPointer with its parameters); the body shown is the game's own copy
// of this instantiation: the handle's entry gives the object, kept only while the entry is in use, of the handle's
// age, and still names that entry
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// the null handle a proxy falls back on when it already carries its object (src: PDB 1.10.155,
// BSUntypedPointerHandle<21,5>::hNull): a global with no name in the shared map
extern const ActorHandle DAT_1438cce04;

// src: PDB 1.10.155 (members, the constructor from an object and a handle and its parameters): a cached pointer,
// or the handle to look it up by when there is no cached pointer
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;                                              // +00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;  // +08
};

// src: PDB 1.10.155 (members and the constructor from a proxy): holds the object of a proxy alive while it is used
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

// src: PDB 1.10.155 (class, bases, the size, 0x18)
class BGSWorldLocation
{
public:
    NiPoint3 Point;   // +00
    TESForm* pSpace;  // +10
};

// src: PDB 1.10.155 (class, members, QTarget, QDistance and SetLocation with their parameters; the size, 0x28)
class CombatUnreachableTarget
{
public:
    ActorHandle QTarget() const { return hTarget; }
    float QDistance() const { return fDistance; }
    void SetLocation(const BGSWorldLocation& arTargetLocation, float afDistance)
    {
        TargetLocation.Point = arTargetLocation.Point;
        TargetLocation.pSpace = arTargetLocation.pSpace;
        fDistance = afDistance;
    }
    ActorHandle hTarget;
    BGSWorldLocation TargetLocation;
    float fDistance;
    AITimeStamp fTimeStamp;
};

// src: PDB 1.10.155 (class, CombatEvent and its base with the size)
class CombatEvent
{
};

template <class T>
class CombatEventT : public CombatEvent
{
};

// src: PDB 1.10.155 (class, members and the constructor with its parameters; the size, 0x10)
class CombatUnreachableTargetAddedEvent : public CombatEventT<CombatUnreachableTargetAddedEvent>
{
public:
    CombatUnreachableTargetAddedEvent(Actor* apAttacker, Actor* apUnreachableTarget) : pAttacker(apAttacker), pUnreachableTarget(apUnreachableTarget) {}

    Actor* pAttacker;
    Actor* pUnreachableTarget;
};

// src: PDB 1.10.155 (class template, the allocator and base bases, operator[] and its parameter, the member
// template Add and Remove with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    template <class TFirst, class TSecond, class TThird>
    unsigned int Add(TFirst aP0, TSecond aP1, TThird aP2);

    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PDB 1.10.155 (class, the public Notify wrapper and the protected NotifyInternal with their parameters)
class CombatEventSource
{
public:
    template <class Event>
    bool Notify(const Event& arEvent)
    {
        return NotifyInternal<Event const>(arEvent);
    }
protected:
    template <class Event>
    bool NotifyInternal(const Event& arEvent);
    uint8_t unknown000[0x40];
};

// src: PDB 1.10.155 (the timer members and SetTargetTime with its parameter; the size, 0x8)
class AITimer
{
public:
    void SetTargetTime(float afTargetTime) { fTargetTime = afTargetTime; }
    float fStartTime;
    float fTargetTime;
};
// src: PDB 1.10.155 (class, the size, 0x1f8)
class CombatInventory
{
public:
    uint8_t unknown000[0x1a8];
    AITimer UpdateTimer;
    uint8_t unknown1b0[0x48];
};

// src: PDB 1.10.155 (base, members, GetAttacker, GetTarget and QTargetHandle; the size, 0x190)
class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget); }
    ActorHandle QTargetHandle() const { return hTarget; }

    uint8_t unknown040[0x10];
    CombatInventory* pCombatInventory;
    uint8_t unknown058[0x10];
    ActorHandle hAttacker;
    ActorHandle hTarget;
    uint8_t unknown070[0x108];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    uint8_t unknown188[0x8];
};

// src: PDB 1.10.155 (class and members; the size, 0xc0)
class CombatState
{
public:
    void ModifyUnreachableTargetDistance(Actor* apTarget, const BGSWorldLocation& arTargetWorldLoc, float afDistance, bool abMax);

    BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> UnreachableTargetArray;  // +00
    CombatController* pCombatController;                                             // +18
};

// src: PC_PDB_2019 0x14108e9c0
void CombatState::ModifyUnreachableTargetDistance(Actor* apTarget, const BGSWorldLocation& arTargetWorldLoc, float afDistance, bool abMax)
{
    ActorHandle hTarget = apTarget ? apTarget->GetActorHandle() : pCombatController->hTarget;

    unsigned int uiIndex = (unsigned int)-1;
    for (unsigned int i = 0; i < UnreachableTargetArray.size && uiIndex == (unsigned int)-1; ++i)
    {
        if (UnreachableTargetArray[i].QTarget().iBits == hTarget.iBits)
            uiIndex = i;
    }

    if (uiIndex >= (unsigned int)-1)
    {
        if (afDistance > 0.0f)
        {
            UnreachableTargetArray.Add(hTarget, arTargetWorldLoc, afDistance);
            pCombatController->Notify(CombatUnreachableTargetAddedEvent(
                CombatHandlePtr<Actor>(pCombatController->GetAttacker()).pObject,
                apTarget ? apTarget : CombatHandlePtr<Actor>(pCombatController->GetTarget()).pObject));
        }
    }
    else
    {
        float fDistance = (abMax && UnreachableTargetArray[uiIndex].QDistance() > afDistance) ? UnreachableTargetArray[uiIndex].QDistance() : afDistance;
        bool bChanged = fDistance != UnreachableTargetArray[uiIndex].QDistance();
        if (fDistance > 0.0f)
        {
            UnreachableTargetArray[uiIndex].SetLocation(arTargetWorldLoc, fDistance);
        }
        else
        {
            UnreachableTargetArray.Remove(uiIndex, 1);
        }
        if (!bChanged)
            return;
    }

    if (hTarget.iBits == pCombatController->QTargetHandle().iBits)
        pCombatController->pCombatInventory->UpdateTimer.SetTargetTime(-1.0f);
}
}   // namespace f4m_14108e9c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
