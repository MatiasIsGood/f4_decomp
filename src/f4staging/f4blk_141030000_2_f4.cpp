// src/f4staging/f4blk_141030000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141032b80
namespace f4m_141032b80 {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// The save-game writer.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID)
class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

    // Saves the form ID of the handle's object.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID<T,H>)
    template <class T, class H>
    void SaveFormID(BSPointerHandle<T, H> ahHandle, unsigned int auiFlags)
    {
        NiPointer<T> spObject;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        SaveFormID(spObject, auiFlags);
    }
};

namespace CombatBlackboardUtilities {

// Saves one blackboard value.  src: f4decomp_symbols.json (CombatBlackboardUtilities::SaveObject<T>)
template <class T>
void SaveObject(BGSSaveGameBuffer* apSaveGameBuffer, T& arObject)
{
    apSaveGameBuffer->SaveFormID(arObject, 0);
}

}

// The captures of the lambda: the save-game buffer, by reference.
struct Unknown141032b80Lambda {
    // Saves one actor.
    BSContainer::ForEachResult FUN_141032b80(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& data) const;

    BGSSaveGameBuffer*& rpBuffer;
};

// src: PC_PDB_2019 0x141032b80 (a lambda's operator())
BSContainer::ForEachResult Unknown141032b80Lambda::FUN_141032b80(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& data) const
{
    CombatBlackboardUtilities::SaveObject(rpBuffer, data);
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace f4m_141032b80

// @f4 0x141032f90
namespace f4m_141032f90 {
// src: PC_PDB_2019 0x141032f90
// BSTArray<CombatStrengthActorData,BSScrapArrayAllocator>::Add<CombatMember*,CombatHandlePtr<Actor> >
// (Game/AI/Combat/CombatGroup.cpp): appends one entry built from a member and its actor handle.

// src: RTTI (BSHandleRefObject: NiRefObject with the handle count in the upper bits of the refcount)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;   // 08
};

// src: PC_PDB_2019 (reduced)
class TESObjectREFR
{
public:
    float GetHealth() const;

    char unk00[0x20];
    BSHandleRefObject handleRefObject;   // 20
};

class Actor : public TESObjectREFR
{
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& aRHS)
    {
        T* pNew = aRHS.pObject;
        if (pNew)
            pNew->handleRefObject.IncRefCount();
        pObject = pNew;
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->handleRefObject.DecRefCount();
    }

    T* pObject;
};

// src: PC_PDB_2019
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;   // 00
    T* pObject;              // 08
};

class CombatMember;

// src: PC_PDB_2019 (element of the combat group's strength array)
struct CombatStrengthActorData
{
    CombatStrengthActorData(CombatMember* apMember, const CombatHandlePtr<Actor>& aspActor)
        : pMember(apMember), pActor(aspActor.pObject), fHealth(aspActor.pObject->GetHealth())
    {
    }

    CombatMember* pMember;   // 00
    Actor* pActor;           // 08
    float fHealth;           // 10
};

// Builds one element in place.
template <class T, class A0, class A1>
inline void ConstructItem(T* apItem, A0 aP0, A1 aP1)
{
    new (apItem) T(aP0, aP1);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A0, class A1>
    uint32_t Add(A0 aP0, A1 aP1);
};

template <class T, class Allocator>
template <class A0, class A1>
uint32_t BSTArray<T, Allocator>::Add(A0 aP0, A1 aP1)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
    if (index != 0xFFFFFFFF)
        ConstructItem(&static_cast<T*>(data)[index], aP0, aP1);
    return index;
}

template uint32_t BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::Add<CombatMember*, CombatHandlePtr<Actor> >(
    CombatMember* aP0, CombatHandlePtr<Actor> aP1);
}   // namespace f4m_141032f90
