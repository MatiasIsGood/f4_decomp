// src/f4staging/f4blk_140f50000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140f58110
namespace f4m_140f58110 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
struct LOADED_REF_DATA;

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown140f58110Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class Unknown140f58110SmartPointer {
public:
    T* operator->() const { return pObj; }
    operator T*() const { return pObj; }

    T* pObj;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown140f58110Array<void*> actorValueSinks;
    Unknown140f58110Array<void*> actorValuePendingRegisters;
    Unknown140f58110Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown140f58110SmartPointer<ExtraDataList> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A reference's extra data.  src: PC_PDB_2019 ExtraDataList
class ExtraDataList {
public:
    // src: f4decomp_symbols.json (ExtraDataList::SetPatrolRefInUse)
    bool SetPatrolRefInUse(TESObjectREFR* apRef);
};

class Actor;

// What a package keeps per actor.  src: PC_PDB_2019 ActorPackageData
class ActorPackageData {
public:
    virtual ~ActorPackageData();
};

// What a patrol package keeps per actor.  src: PC_PDB_2019 PatrolActorPackageData
class PatrolActorPackageData : public ActorPackageData {
public:
    // The value names are not known.
    enum PATROL_STATE {
        PATROL_STATE_0 = 0
    };

protected:
    void ClearReservedPatrolRef();

public:
    PATROL_STATE eState;
    float fCurrentTimeAtReference;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    Unknown140f58110Array<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > References;
    uint32_t iLoopAroundIndex;
    bool bCircularArray;
    bool bPatrolDirection;
    uint32_t iCurrentReference;
};

// Releases the patrol reference the actor had reserved.
// src: PC_PDB_2019 0x140f58110
void PatrolActorPackageData::ClearReservedPatrolRef()
{
    if (iCurrentReference < References.size) {
        NiPointer<TESObjectREFR> spoldRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(References[iCurrentReference], spoldRef);
        if (spoldRef) {
            spoldRef->spExtraList->SetPatrolRefInUse(nullptr);
        }
    }
}
}   // namespace f4m_140f58110

// @f4 0x140f58190
namespace f4m_140f58190 {
class ExtraDataList;
class PatrolActorPackageData;
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff))
            DeleteThis();
    }
};
struct TESObjectREFR {
    char formData[0x20];
    BSHandleRefObject handle;
    char referenceData[0xd0];
    ExtraDataList* extraList;
};
struct Actor : TESObjectREFR {};
template<class T> struct NiPointer {
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->handle.DecRef(); }
};
struct ReferenceArray : BSTArrayHeapAllocator, BSTArrayBase {};

extern bool FUN_140023740(void* aHandle, void* spSmartPointerOut);
extern bool FUN_14000ab60(void* aHandle, void* spSmartPointerOut);
extern bool FUN_1400941b0(ExtraDataList* self, TESObjectREFR* apUser);
extern void FUN_140f58110(PatrolActorPackageData* self);

class PatrolActorPackageData {
    void* vtable;
    int eState;
    float fCurrentTimeAtReference;
    unsigned hActor;
    ReferenceArray References;
    unsigned iLoopAroundIndex;
    bool bCircularArray, bPatrolDirection;
    unsigned iCurrentReference;
protected:
    bool SetCurrentReference(unsigned aiRefIndex, bool abWaitForOccupiedPoints);
};

// src: PC_PDB_2019 0x140f58190
bool PatrolActorPackageData::SetCurrentReference(unsigned aiRefIndex, bool abWaitForOccupiedPoints)
{
    bool success = false;
    NiPointer<Actor> spactor;
    FUN_140023740(&hActor, &spactor);
    unsigned last = (References.size > 1 ? References.size : 1) - 1;
    if (aiRefIndex > last)
        aiRefIndex = last;
    if (References.size && bCircularArray) {
        TESObjectREFR* resolved = 0;
        FUN_14000ab60(static_cast<unsigned*>(References.data) + aiRefIndex, &resolved);
        NiPointer<TESObjectREFR> spnewRef;
        spnewRef.ptr = resolved;
        if (!abWaitForOccupiedPoints ||
            (spnewRef.ptr && FUN_1400941b0(spnewRef.ptr->extraList, spactor.ptr))) {
            if (iCurrentReference != aiRefIndex) {
                FUN_140f58110(this);
                iCurrentReference = aiRefIndex;
            }
            success = true;
        }
    } else {
        iCurrentReference = aiRefIndex;
        success = true;
    }
    return success;
}
}   // namespace f4m_140f58190
