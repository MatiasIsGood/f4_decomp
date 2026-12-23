// src/f4staging/f4blk_1403b0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1403b6390
namespace f4m_1403b6390 {
// addr: 0x1403b6390
// src: RTTI, PC_PDB_2019 0x1403b6390

struct BSHandleRefObject_1403b6390
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_1403b6390
{
    char pad00[0x20];
    BSHandleRefObject_1403b6390 handleRefObject;

    void DecRefCount() throw()
    {
        BSHandleRefObject_1403b6390* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
};

struct NiPointer_1403b6390
{
    TESObjectREFR_1403b6390* m_pObject;
    NiPointer_1403b6390() throw() : m_pObject(0) {}
    ~NiPointer_1403b6390() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    operator TESObjectREFR_1403b6390*() const throw() { return m_pObject; }
};

bool FUN_14000ac90(const uint32_t* handle, TESObjectREFR_1403b6390** out) throw();

struct IDecalRefFunctor_1403b6390
{
    virtual void V00() throw();
    virtual int ProcessRef(TESObjectREFR_1403b6390* ref) throw();

    int FUN_1403b6390(const uint32_t& ahRef);
};

int IDecalRefFunctor_1403b6390::FUN_1403b6390(const uint32_t& ahRef)
{
    TESObjectREFR_1403b6390* ref = 0;
    FUN_14000ac90(&ahRef, &ref);
    NiPointer_1403b6390 spref;
    spref.m_pObject = ref;
    return ProcessRef(spref);
}
}   // namespace f4m_1403b6390

// @f4 0x1403b6850
namespace f4m_1403b6850 {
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
};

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


extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown1403b6850ContextScope {
    explicit Unknown1403b6850ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1403b6850ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// A BSTHashMap.  src: PC_PDB_2019 (BSTHashMap<K,V,BSTDefaultScatterTable> layout, 0x30 bytes)
struct Unknown1403b6850HashMap {
    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t uiAllocatorPad;
    void* pEntries;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
struct Unknown1403b6850Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LOADED_CELL_DATA;

// A cell of the world.  src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    void RemoveReference(TESObjectREFR* apRef);
    void RemoveReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

    void* fullNameVtable;
    void* strFullName;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    Unknown1403b6850Array ReferencesA;
    void* spAutoWater;
    Unknown1403b6850HashMap WaterSet;
    BSSpinLock kSpinLock;
    void* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
};

// Takes the handle's reference out of the cell.
// src: PC_PDB_2019 0x1403b6850
void TESObjectCELL::RemoveReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    Unknown1403b6850ContextScope scope(0x67);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    RemoveReference(spref);
}
}   // namespace f4m_1403b6850
