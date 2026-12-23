#include "f4_common.h"
#include <intrin.h>

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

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

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // TESObjectREFR::GetPersistFlagValue.  src: PC_PDB_2019 0x1403f4da0
    bool FUN_1403f4da0() const;
};

#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown140d2d160Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A primitive array.  src: PC_PDB_2019 (NiTPrimitiveArray layout, 24 bytes)
template <class T>
class Unknown140d2d160PrimitiveArray {
public:
    virtual ~Unknown140d2d160PrimitiveArray();

    T* pBase;
    uint16_t usMaxSize;
    uint16_t usSize;
    uint16_t usESize;
    uint16_t usGrowBy;
};

// A pointer list.  src: PC_PDB_2019 (NiTList layout, 24 bytes)
template <class T>
class Unknown140d2d160List {
public:
    void* pHead;
    void* pTail;
    uint32_t uiCount;
};

class BGSHotloadCompletedEvent;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
class BSTEventSource {
public:
    BSSpinLock lock;
    Unknown140d2d160Array<BSTEventSink<T>*> sinks;
    Unknown140d2d160Array<BSTEventSink<T>*> pendingRegisters;
    Unknown140d2d160Array<BSTEventSink<T>*> pendingUnregisters;
    int8_t notifying;
};

// src: PC_PDB_2019 BSTSingletonSDMBase, BSTSDMTraits, BSTSingletonSDMOpStaticBuffer
template <class T>
struct BSTSDMTraits {
};
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};
template <class T, class Buffer>
struct BSTSingletonSDMBase : public BSTSDMTraits<T>, public Buffer {
};
template <class T, template <class> class Buffer>
struct BSTSingletonSDM : public BSTSingletonSDMBase<T, Buffer<T> > {
};

class TESObjectList;
class TESRegionList;
class TESObjectCELL;
class BGSAddonNode;
class TESFile;

// The loaded plugin files, full and small.  src: PC_PDB_2019 TESFileCollection
class TESFileCollection {
public:
    Unknown140d2d160Array<TESFile*> FileA;
    Unknown140d2d160Array<TESFile*> SmallFileA;
};

// The game's data: forms and plugin files; the members up to the load flags.  src: PC_PDB_2019 TESDataHandler
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    TESObjectList* pObjectList;
    Unknown140d2d160Array<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    Unknown140d2d160PrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    Unknown140d2d160PrimitiveArray<BGSAddonNode*> arrayAddonNodes;
    Unknown140d2d160List<TESForm*> listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
    TESFileCollection CompiledFileCollection;
    Unknown140d2d160Array<unsigned int> ReleasedFormIDArray;
    bool bMasterSave;
    bool bBlockSave;
    bool bSaveLoadGame;
    bool bAutoSaving;
    bool bExportingPlugin;
    bool bClearingData;
};

// The data handler singleton.
extern TESDataHandler* DAT_1458cf080;


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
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
    // src: f4decomp_symbols.json (BSPointerHandleManagerInterface::Destroy)
    static void Destroy(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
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


namespace {

// src: PC_PDB_2019 (anonymous namespace)::ReferenceQueuePolicy
struct ReferenceQueuePolicy {
};

// Frees the handles of the queued references once nothing else holds them.
// src: PC_PDB_2019 (anonymous namespace)::ReferenceHandleCleanupPolicy<ReferenceQueuePolicy>
template <class Policy>
class ReferenceHandleCleanupPolicy {
public:
    bool CleanupItem(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arObj);
};

// src: PC_PDB_2019 0x140d2d160
template <class Policy>
bool ReferenceHandleCleanupPolicy<Policy>::CleanupItem(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arObj)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arObj, spref);
    bool bResult = false;
    if (!spref || (spref->uiRefCount & 0x3ff) <= 2 || spref->FUN_1403f4da0()) {
        if (!spref || !spref->FUN_1403f4da0() || !DAT_1458cf080 || DAT_1458cf080->bClearingData) {
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(arObj);
        }
        bResult = true;
    }
    return bResult;
}

template class ReferenceHandleCleanupPolicy<ReferenceQueuePolicy>;

}
