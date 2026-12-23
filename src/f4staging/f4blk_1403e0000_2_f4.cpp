// src/f4staging/f4blk_1403e0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "NiRefObject.h"

// @f4 0x1403e2160
namespace f4m_1403e2160 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    // src: PC_PDB_2019 0x1401529b0 (TESForm::RemoveChange)
    virtual void RemoveChange(int aiChangeFlags);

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
struct Unknown1403e2160ContextScope {
    explicit Unknown1403e2160ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1403e2160ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// BSSimpleList<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::Remove.  src: f4decomp_symbols.json 0x1400b4530
void FUN_1400b4530(BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >* apList,
                   const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arItem,
                   void (*apFreeFunc)(BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >*, void*),
                   void* apUserData);

// A BSTHashMap.  src: PC_PDB_2019 (BSTHashMap<K,V,BSTDefaultScatterTable> layout, 0x30 bytes)
struct Unknown1403e2160HashMap {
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
struct Unknown1403e2160Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The data a loaded cell keeps.  src: PC_PDB_2019 LOADED_CELL_DATA
struct LOADED_CELL_DATA {
    Unknown1403e2160HashMap EmittanceSourceRefMap;
    Unknown1403e2160HashMap EmittanceLightRefMap;
    Unknown1403e2160HashMap MultiboundRefMap;
    Unknown1403e2160HashMap RefMultiboundMap;
    Unknown1403e2160Array PreCombinedA;
    Unknown1403e2160Array AttachedTransitionCellA;
    Unknown1403e2160Array AnimatedRefA;
    Unknown1403e2160Array FlickeringLightA;
    Unknown1403e2160Array MovingRefs;
    Unknown1403e2160Array DecalRefsA;
    Unknown1403e2160Array SkyActorsA;
    Unknown1403e2160Array FlightAvoidAreasA;
    void* kWaterLock;
    void* hCombinedGeometry;
    void* spCombinedGeometryTask;
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > ActivatingRefs;
};

// A cell of the world.  src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    void RemoveActivatingRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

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
    Unknown1403e2160Array ReferencesA;
    void* spAutoWater;
    Unknown1403e2160HashMap WaterSet;
    BSSpinLock kSpinLock;
    void* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
};

// Takes the reference off the cell's list of activating references.
// src: PC_PDB_2019 0x1403e2160
void TESObjectCELL::RemoveActivatingRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    Unknown1403e2160ContextScope scope(0x67);
    if (pLoadedData) {
        FUN_1400b4530(&pLoadedData->ActivatingRefs, ahRef, nullptr, nullptr);
    }
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref) {
        spref->RemoveChange(0x4000000);
    }
}
}   // namespace f4m_1403e2160

// @f4 0x1403e2240
namespace f4m_1403e2240 {
// src: PC_PDB_2019 0x1403e2240

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    int32_t iLock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

class TESObjectREFR;

template <class T, class Base>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs) { uiHandle = aRhs.uiHandle; return *this; }
    bool IsNull() const { return uiHandle == 0; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

template <int A, int B>
class BSUntypedPointerHandle {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The engine's list, with the members this function needs.
template <class T>
class BSSimpleListT {
public:
    BSSimpleListT() : m_item(), m_pkNext(0) {}
    BSSimpleListT(const T& aItem) : m_item(aItem), m_pkNext(0) {}
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    bool IsEmpty() const { return !m_item; }
    __forceinline void AddHeadIfValid(const T& aItem)
    {
        if (aItem) {
            AddHead(aItem);
        }
    }
    __forceinline void AddHead(const T& aItem)
    {
        if (IsEmpty()) {
            m_item = aItem;
        } else {
            BSSimpleListT<T>* pNode = new BSSimpleListT<T>(m_item);
            pNode->m_pkNext = m_pkNext;
            m_pkNext = pNode;
            m_item = aItem;
        }
    }

    T m_item;
    BSSimpleListT<T>* m_pkNext;
};

struct LOADED_CELL_DATA {
    unsigned char unknown0[0x180];
    BSReadWriteLock WaterLock;                       // 0x180
    unsigned char unknown188[0x1a8 - 0x188];
    BSSimpleListT<ObjectRefHandle> WaterRefList;     // 0x1a8
};

class TESObjectCELL {
public:
    void AddWaterRef(ObjectRefHandle ahRef);

    unsigned char unknown0[0xd0];
    LOADED_CELL_DATA* pLoadedData;   // 0xd0
};

void TESObjectCELL::AddWaterRef(ObjectRefHandle ahRef)
{
    MemoryContextScope Context(0x67);
    if (pLoadedData) {
        BSAutoWriteLock Lock(&pLoadedData->WaterLock);
        pLoadedData->WaterRefList.AddHeadIfValid(ahRef);
    }
}
}   // namespace f4m_1403e2240

// @f4 0x1403e2350
namespace f4m_1403e2350 {
typedef uint64_t vfunc_t(...);

class BSReadWriteLock;
void FUN_1403e2350(uint8_t *self, uint8_t *a2);
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
void FUN_1400b4530(uint8_t *, uint8_t *, vfunc_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_1403e2350(uint8_t *self, uint8_t *a2)
{
    struct { uint8_t *v; } w_this_00;

    MemoryContextScope ctx0(0x67);
    if (*(int64_t *)(self + 0xd0) != 0) {
        w_this_00.v = (uint8_t *)(*(int64_t *)(self + 0xd0) + 0x180);
        ((BSReadWriteLock *)(w_this_00.v))->LockForWrite();
        FUN_1400b4530((uint8_t *)(*(int64_t *)(self + 0xd0) + 0x1a8),a2, (vfunc_t *)0x0,(uint8_t *)0x0);
        if (w_this_00.v != (uint8_t *)0x0) {
            ((BSReadWriteLock *)(w_this_00.v))->UnlockWrite();
        }
    }
    return;
}
}   // namespace f4m_1403e2350

// @f4 0x1403e2f50
namespace f4m_1403e2f50 {
// 0x1403e2f50 (375 B)
// src: PC_PDB_2019 0x1403e2f50
// src: fnv_decomp\src\fallout_shared\tesobjectcell.cpp:2974

extern __declspec(thread) int DAT_146a8c9c0;

struct AutoMemContext {
    int iOldContext;

    AutoMemContext(int a_iContext) {
        iOldContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = a_iContext;
    }

    ~AutoMemContext() {
        DAT_146a8c9c0 = iOldContext;
    }
};

class NiNode;

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* a_pObject = 0) : m_pObject(a_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& a_rPtr) : m_pObject(a_rPtr.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& a_rPtr) {
        if (m_pObject != a_rPtr.m_pObject) {
            if (m_pObject) {
                m_pObject->DecRefCount();
            }
            m_pObject = a_rPtr.m_pObject;
            if (m_pObject) {
                m_pObject->IncRefCount();
            }
        }
        return *this;
    }

    operator T*() const {
        return m_pObject;
    }

    T* operator->() const {
        return m_pObject;
    }
};

class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    unsigned char pad10[0x18];
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    T GetAt(unsigned int a_uiIndex) const {
        if (a_uiIndex >= m_usSize) {
            return 0;
        }
        return m_pBase[a_uiIndex];
    }
};

class NiNode : public NiAVObject {
public:
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void AttachChild(NiAVObject* a_pkChild, bool a_bFirstAvail = true);

    unsigned char pad30[0xF0];
    NiTArray<NiAVObject*> m_kChildren;
};

class BSMultiBoundNode : public NiNode {
};

template <class Key, class Value>
class BSTHashMap {
public:
    struct Entry {
        Key first;
        Value second;
        Entry* next;
    };

    class iterator {
    public:
        Entry* m_entry;
        Entry* m_end;

        iterator(Entry* a_entry, Entry* a_end)
            : m_entry(a_entry), m_end(a_end) {
        }

        static void Advance(Entry*& a_entry, Entry* a_end) {
            do {
                ++a_entry;
            } while (a_entry < a_end && !a_entry->next);
        }

        iterator& operator++() {
            Advance(m_entry, m_end);
            return *this;
        }

        bool operator!=(const iterator& a_rhs) const {
            return m_entry != a_rhs.m_entry;
        }

        Value GetValue() const {
            Value result;
            if (m_entry) {
                result = m_entry->second;
            }
            return result;
        }
    };

    unsigned char pad00[0x0C];
    unsigned int m_size;
    unsigned char pad10[0x18];
    Entry* m_entries;

    static bool IsEmpty(const Entry* a_cur, const Entry* a_end) {
        return a_cur < a_end && !a_cur->next;
    }

    iterator begin() {
        Entry* entries = m_entries;
        Entry* cur = 0;
        Entry* last = 0;
        if (entries) {
            cur = entries;
            last = entries + m_size;
            while (IsEmpty(cur, last)) {
                ++cur;
            }
        }
        return iterator(cur, last);
    }

    iterator end() {
        Entry* entries = m_entries;
        Entry* last = entries ? entries + m_size : 0;
        return iterator(last, last);
    }
};

struct CELL_LOADED_DATA {
    unsigned char pad00[0x60];
    BSTHashMap<unsigned __int64, NiPointer<BSMultiBoundNode> > kMultiBoundMap;
};

class TESObjectCELL {
public:
    unsigned char pad00[0xD0];
    CELL_LOADED_DATA* pLoadedData;

    NiNode* Get3D() const;
    void AttachMultiBoundNodes();
};

void TESObjectCELL::AttachMultiBoundNodes() {
    AutoMemContext kMemContext(0x67);

    NiNode* pCell3D = Get3D();
    if (!pCell3D) {
        return;
    }

    NiNode* pMultiBoundNode = static_cast<NiNode*>(pCell3D->m_kChildren.GetAt(7));
    if (!pMultiBoundNode) {
        return;
    }

    CELL_LOADED_DATA* pData = pLoadedData;
    if (!pData) {
        return;
    }

    BSTHashMap<unsigned __int64, NiPointer<BSMultiBoundNode> >::iterator iter =
        pData->kMultiBoundMap.begin();
    BSTHashMap<unsigned __int64, NiPointer<BSMultiBoundNode> >::iterator end =
        pData->kMultiBoundMap.end();
    while (iter != end) {
        NiPointer<BSMultiBoundNode> spNode = iter.GetValue();
        ++iter;
        if (spNode) {
            if (!spNode->m_pkParent) {
                pMultiBoundNode->AttachChild(spNode, true);
            }
        }
    }
}
}   // namespace f4m_1403e2f50
