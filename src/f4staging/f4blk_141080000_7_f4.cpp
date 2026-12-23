// src/f4staging/f4blk_141080000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x141087360
namespace f4m_141087360 {
// src: PC_PDB_2019 0x141087360
// CombatUpdateJob

class HandleManager;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// The smart pointer the handle manager fills
template <class T>
class NiPointer
{
public:
    NiPointer() : _ptr(nullptr) {}
    ~NiPointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    T* _ptr;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The handle and the smart pointer never alias
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& a_handle, NiPointer<T>& a_ptr);
};

// The actor resolved from the handle
struct ActorSlot
{
    NiPointer<Actor> sp;
    unsigned int unused008[2];
};

void CombatUpdateJob(void* apData)
{
    // The job's argument carries the actor handle's bits
    ActorHandle handle;
    handle.iBits = (unsigned int)(unsigned __int64)apData;
    ActorSlot slot;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, slot.sp);
    NiPointer<Actor>& spactor = slot.sp;
    if (spactor._ptr)
    {
        // Actor::UpdateCombat
        (*reinterpret_cast<void (**)(Actor*)>(*reinterpret_cast<void***>(spactor._ptr) + 0xff))(spactor._ptr);
    }
}
}   // namespace f4m_141087360

// @f4 0x141087600
namespace f4m_141087600 {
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

// The captures of the lambda: the save-game buffer, by reference.
struct Unknown141087600Lambda {
    // Saves the actor of one targeting entry.
    BSContainer::ForEachResult FUN_141087600(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& hactor, uint32_t itargetingBitfield) const;

    BGSSaveGameBuffer*& rpBuffer;
};

// src: PC_PDB_2019 0x141087600 (a lambda's operator())
BSContainer::ForEachResult Unknown141087600Lambda::FUN_141087600(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& hactor, uint32_t itargetingBitfield) const
{
    rpBuffer->SaveFormID(hactor, 0);
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace f4m_141087600

// @f4 0x141087a10
namespace f4m_141087a10 {
// src: PC_PDB_2019 0x141087a10

class Actor : public TESObjectREFR {};

// A counted reference.  src: PC_PDB_2019 (NiPointer<T> { T* m_pObject; })
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& arOther)
    {
        T* pObject = arOther.m_pObject;
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

// A counted reference plus the raw pointer it was taken from.  src: PC_PDB_2019 (layout)
template <class T>
class CombatHandlePtr {
public:
    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { return uiUsingInternalBuffer ? &pBuffer : pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    uint32_t QAllocSize() const { return ExtendedBuffer.Core.uiAllocSize; }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(Allocator::QBuffer()); }

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0)
    {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

// Appends an element built in place from aP0; returns its index, or -1.  src: PC_PDB_2019 0x141087a10
template <>
template <>
unsigned int BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024> >::Add<CombatHandlePtr<Actor> >(CombatHandlePtr<Actor> aP0)
{
    unsigned int uiCapacity = QAllocSize();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(NiPointer<Actor>));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<CombatHandlePtr<Actor> >(uiIndex, 1, aP0);
    }
    return uiIndex;
}
}   // namespace f4m_141087a10

// @f4 0x141087e30
namespace f4m_141087e30 {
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
    NiPointer(NiPointer&& arOther) : m_pObject(arOther.m_pObject) { arOther.m_pObject = 0; }
    NiPointer& operator=(NiPointer&& arOther)
    {
        if (this != &arOther)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = arOther.m_pObject;
            arOther.m_pObject = 0;
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// The CombatManager lambda that saves the form id of each actor in the table (inlined into ForEachImpl).
struct SaveActorFormIDs
{
    void operator()(const ActorHandle& arHandle, __int64) const
    {
        ActorHandle kHandle = arHandle;
        BGSSaveGameBuffer* pBuffer = *ppBuffer;
        NiPointer<Actor> spActor;
        // Q14: the smart pointer is fetched into an inner temporary and moved out, so the actor stays in a register
        // across SaveFormID (the game never reloads it) and the moved-from temporary dies before the call.
        {
            NiPointer<Actor> spTemp;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(kHandle, spTemp);
            spActor = static_cast<NiPointer<Actor>&&>(spTemp);
        }
        pBuffer->SaveFormID(spActor, 0);
    }

    BGSSaveGameBuffer** ppBuffer;  // 0x00
};

// Actor handle -> value, kept as a scatter table.
class ActorHandleTable
{
public:
    struct Entry
    {
        ActorHandle kKey;    // 0x00
        __int64 iValue;      // 0x08
        Entry* pNext;        // 0x10
    };

    void FUN_141087e30(const SaveActorFormIDs& aFunctor) const;

    unsigned int uiUnk00;     // 0x00
    unsigned int uiCapacity;  // 0x04
    unsigned int uiFree;      // 0x08
    unsigned int uiLastFree;  // 0x0C
    Entry* pSentinel;         // 0x10
    unsigned __int64 uiUnk18; // 0x18
    Entry* pEntries;          // 0x20
};

// src: PC_PDB_2019 0x141087e30
void ActorHandleTable::FUN_141087e30(const SaveActorFormIDs& aFunctor) const
{
    const Entry* pEntry = 0;
    const Entry* pEnd = 0;
    if (pEntries)
    {
        pEntry = pEntries;
        pEnd = pEntries + uiCapacity;
        while (true)
        {
            const bool bSkip = pEntry < pEnd && !pEntry->pNext;
            if (!bSkip)
                break;
            ++pEntry;
        }
    }
    const Entry* pStop = pEntries ? pEntries + uiCapacity : 0;
    for (; pEntry != pStop; )
    {
        aFunctor(pEntry->kKey, pEntry->iValue);
        do
            ++pEntry;
        while (pEntry < pEnd && !pEntry->pNext);
    }
}
}   // namespace f4m_141087e30
