// src/f4staging/f4blk_1403b0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSimpleList.h"

// @f4 0x1403b8330
namespace f4m_1403b8330 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct Global1458cf080 {
    uint8_t unk0[0x100d];
    uint8_t flag100d;
};

struct SubE0 {
    uint8_t unk0[0x1a];
    uint8_t type1a;
};

struct Item1403b8330 {
    virtual void vf0();
    uint8_t unk8[0x18];
    struct Ref {
        virtual void vf0();
        virtual void vf8();
        volatile long refCount;
        void DecRef() {
            long prev = _InterlockedExchangeAdd(&refCount, -1);
            if (((prev - 1) & 0x3ff) == 0) {
                vf8();
            }
        }
    } ref;
    uint8_t unk30[0xb0];
    SubE0* subE0;
    uint8_t unkE8[0x28];
    virtual bool vf110();
};

struct ItemBase1403b8330 {
    virtual void vf0();
    uint8_t unk8[0x18];
    struct Ref {
        virtual void vf0();
        virtual void vf8();
        volatile long refCount;
        void DecRef() {
            long prev = _InterlockedExchangeAdd(&refCount, -1);
            if (((prev - 1) & 0x3ff) == 0) {
                vf8();
            }
        }
    } ref;
    uint8_t unk30[0xb0];
    SubE0* subE0;

    bool Check110() {
        typedef bool (__fastcall *Fn)(ItemBase1403b8330*);
        void** vt = *(void***)this;
        return ((Fn)vt[0x110 / 8])(this);
    }
};

template <typename T>
struct Arr1403b8330 {
    T* data;
    uint32_t capacity;
    uint32_t unk;
    uint32_t size;
    uint32_t pad;
};

struct Self1403b8330 {
    uint8_t unk0[0x70];
    Arr1403b8330<ItemBase1403b8330*> arr;
    uint8_t unk88[0x38];
    BSSpinLock lock;
};

extern void* DAT_1458d0af8;
extern Global1458cf080* DAT_1458cf080;
extern "C" void FUN_140757260(void* g, ItemBase1403b8330* item);
extern "C" void FUN_140757710(void* g, ItemBase1403b8330* item);

void fun_1403b8330(Self1403b8330* self) {
    if (!DAT_1458d0af8 || DAT_1458cf080->flag100d != 0) {
        return;
    }
    LockGuard guard(&self->lock);
    for (int64_t i = (int32_t)(self->arr.size - 1); i >= 0; --i) {
        ItemBase1403b8330* item = self->arr.data[i];
        if (item) {
            _InterlockedIncrement(&item->ref.refCount);
            if (item->Check110()) {
                FUN_140757260(DAT_1458d0af8, item);
            }
            if (item->subE0->type1a == 0x20) {
                FUN_140757710(DAT_1458d0af8, item);
            }
            item->ref.DecRef();
        }
    }
}
}   // namespace f4m_1403b8330

// @f4 0x1403b8440
namespace f4m_1403b8440 {
struct BSIntrusiveRefCounted {
    virtual void Unk0() throw();
    virtual void DeleteThis() throw();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

struct Item {
    void* unk00[4];
    BSIntrusiveRefCounted ref;
};

template <class T>
struct Ref {
    T* ptr;
    Ref(T* p) : ptr(p) {}
    ~Ref() {
        if (ptr) {
            ptr->ref.DecRef();
        }
    }
};

struct Node {
    void* unk00;
    Node* next;
};

struct Actor {
    uint8_t pad0[0xd0];
    uint8_t* process;
};

Node* FUN_1403e2690(Actor* actor) throw();
void FUN_141b10930(BSSpinLock* lock) throw();
void FUN_141b10bf0(BSSpinLock* lock) throw();
void FUN_14000ac90(Node* node, Item** out) throw();
void FUN_1404109b0(Item* item) throw();

struct Guard {
    BSSpinLock* lock;
    Guard(BSSpinLock* l) : lock(l) {
        FUN_141b10930(l);
    }
    ~Guard() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

void FUN_1403b8440(Actor* actor)
{
    uint8_t* process = actor->process;
    if (process) {
        Guard guard((BSSpinLock*)(process + 0x180));
        Node* node = FUN_1403e2690(actor);
        if (node) {
            do {
                Item* item = nullptr;
                FUN_14000ac90(node, &item);
                Ref<Item> cur(item);
                if (cur.ptr) {
                    FUN_1404109b0(cur.ptr);
                }
                node = node->next;
            } while (node);
        }
    }
}
}   // namespace f4m_1403b8440

// @f4 0x1403b8510
namespace f4m_1403b8510 {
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
public:
    // src: f4decomp_symbols.json (TESObjectREFR::RemoveWaterRefFromWaterSystem)
    void RemoveWaterRefFromWaterSystem();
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


// A NiPointer that takes its object from a handle.
// src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};


// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock, f4decomp_symbols.json
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for reading.  src: PC_PDB_2019 (BSAutoLockReadLockPolicy)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// A BSTHashMap.  src: PC_PDB_2019 (BSTHashMap<K,V,BSTDefaultScatterTable> layout, 0x30 bytes)
struct Unknown1403b8510HashMap {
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
struct Unknown1403b8510Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The data a loaded cell keeps.  src: PC_PDB_2019 LOADED_CELL_DATA
struct LOADED_CELL_DATA {
    Unknown1403b8510HashMap EmittanceSourceRefMap;
    Unknown1403b8510HashMap EmittanceLightRefMap;
    Unknown1403b8510HashMap MultiboundRefMap;
    Unknown1403b8510HashMap RefMultiboundMap;
    Unknown1403b8510Array PreCombinedA;
    Unknown1403b8510Array AttachedTransitionCellA;
    Unknown1403b8510Array AnimatedRefA;
    Unknown1403b8510Array FlickeringLightA;
    Unknown1403b8510Array MovingRefs;
    Unknown1403b8510Array DecalRefsA;
    Unknown1403b8510Array SkyActorsA;
    Unknown1403b8510Array FlightAvoidAreasA;
    BSReadWriteLock kWaterLock;
};

// A cell of the world.  src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    // src: f4decomp_symbols.json (TESObjectCELL::GetWaterRefList)
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >* GetWaterRefList();
    void UnregisterAllWaterRefs();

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
    Unknown1403b8510Array ReferencesA;
    void* spAutoWater;
    Unknown1403b8510HashMap WaterSet;
    BSSpinLock kSpinLock;
    void* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
};

// Takes every water reference of the loaded cell out of the water system.
// src: PC_PDB_2019 0x1403b8510
void TESObjectCELL::UnregisterAllWaterRefs()
{
    if (pLoadedData) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(pLoadedData->kWaterLock);
        BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >* pNode = GetWaterRefList();
        while (pNode) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(pNode->m_item);
            if (spref) {
                spref->RemoveWaterRefFromWaterSystem();
            }
            pNode = pNode->m_pkNext;
        }
    }
}
}   // namespace f4m_1403b8510

// @f4 0x1403b8680
namespace f4m_1403b8680 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    virtual ~TESForm();
};

class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetPersistentCell() const;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);

template <class T, class Allocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

typedef BSTArray<TESObjectREFR*, BSScrapArrayAllocator> TeleportDoorArray;

struct RandomTeleportDoorVisitor {
    TESForm* destination;
    TeleportDoorArray* matches;
};

// src: reasoned name; visits cell references with the destination and result array.
extern "C" uint32_t FUN_1403d0000(TESObjectCELL* cell, const RandomTeleportDoorVisitor& visitor);
// src: PC_PDB_2019 0x1403c4720; Locker::Lock receives the enclosing cell.
extern "C" void FUN_1403c4720(TESObjectCELL* cell);

namespace BSRandom {
    int Int(int first, int last);
}

class TESObjectCELL : public TESForm {
public:
    static TESObjectREFR* PickRandomTeleportDoorInSpace(TESForm* source, TESForm* destination,
                                                       TESObjectREFR** lastDoor);

private:
    uint8_t precedingReferenceLock[0xb8];
    BSSpinLock referenceLock;
};

// src: PC_PDB_2019 0x1403b8680
TESObjectREFR* TESObjectCELL::PickRandomTeleportDoorInSpace(TESForm* source, TESForm* destination,
                                                           TESObjectREFR** lastDoor) {
    TESObjectREFR* choice = nullptr;
    if (source && destination && lastDoor && source != destination) {
        TeleportDoorArray matches;
        TESObjectCELL* interior = dynamic_cast<TESObjectCELL*>(source);
        TESObjectCELL* cell = nullptr;
        if (interior) {
            cell = interior;
        } else if (TESWorldSpace* world = dynamic_cast<TESWorldSpace*>(source)) {
            if (world->GetPersistentCell()) {
                cell = world->GetPersistentCell();
            }
        }
        FUN_1403c4720(cell);
        RandomTeleportDoorVisitor visitor = {destination, &matches};
        FUN_1403d0000(cell, visitor);
        cell->referenceLock.Unlock();
        if (matches.GetSize()) {
            choice = matches[BSRandom::Int(0, matches.GetSize())];
        }
    }
    return choice;
}
}   // namespace f4m_1403b8680

// @f4 0x1403b88d0
namespace f4m_1403b88d0 {
// src: PC_PDB_2019 0x1403b88d0

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;
};

// Only the low 10 bits of the count (mask 0x3FF) are references.
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;  // 0x08
    void* pUnknown10;  // 0x10
    void* pUnknown18;  // 0x18
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool ShouldPlaySound();
    void AttachSound(bool abPlay);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(this->data)[uiIndex]; }
};

class TESObjectCELL {
public:
    virtual ~TESObjectCELL();

    void ResetSounds();

private:
    void CellRefLockEnter();
    void CellRefLockExit() { kSpinLock.Unlock(); }

public:

    void* pUnknown008;      // 0x008 (TESForm)
    void* pUnknown010;      // 0x010
    void* pUnknown018;      // 0x018
    void* pUnknown020;      // 0x020 (TESFullName)
    void* pUnknown028;      // 0x028
    BSSpinLock GrassCreateLock;  // 0x030
    BSSpinLock GrassTaskLock;    // 0x038
    void* pUnknown040;      // 0x040 (flags, state)
    void* spExtraList;      // 0x048
    void* pCellData;        // 0x050
    void* pCellLand;        // 0x058
    float fWaterHeight;     // 0x060
    void* pNavMeshes;       // 0x068
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;  // 0x070
    void* spAutoWater;      // 0x088
    void* pUnknown090[6];   // 0x090 (WaterSet)
    BSSpinLock kSpinLock;   // 0x0C0
};

// Re-attaches the sound of every reference in the cell, last to first, under the cell's reference lock.
void TESObjectCELL::ResetSounds() {
    CellRefLockEnter();
    for (int i = ReferencesA.size - 1; i >= 0; --i) {
        NiPointer<TESObjectREFR> spRef = ReferencesA[i];
        if (spRef) {
            spRef->AttachSound(spRef->ShouldPlaySound());
        }
    }
    CellRefLockExit();
}
}   // namespace f4m_1403b88d0

// @f4 0x1403b8990
#pragma push_macro("V16")
#pragma push_macro("V4")
namespace f4m_1403b8990 {
class MemoryManager;
class NiAVObject;
extern char DAT_1438cc980[];          // MemoryManager instance
extern unsigned int DAT_1438cce00;    // MemoryManager init fence
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // thread memory context

class MemoryContext {
public:
  explicit MemoryContext(unsigned int context) throw() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
  unsigned int previous;
};

static inline void *MemAlloc(unsigned __int64 aSize) throw() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), aSize, 0, false);
}

struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();

  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }

  volatile long uiRefCount;
};

#define V4(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3();
#define V16(n) V4(n##0) V4(n##1) V4(n##2) V4(n##3)

class TESObjectREFR {
public:
  V16(0) V16(1) V16(2) V16(3) V16(4) V16(5) V16(6) V16(7)
  V4(80) V4(81) V4(82)
  virtual NiAVObject *Get3D() const;   // 0x8c

  void *pSourceFiles;
  uint32_t iFormFlags;
  uint32_t iFormID;
  char pad18[8];
  BSHandleRefObject handleRef;   // 0x20

  bool IsDestructible() const { return (iFormFlags & 0x1000000) != 0; }
  void IncRefCount() throw() { handleRef.IncRefCount(); }
  void DecRefCount() throw() { handleRef.DecRefCount(); }
};

template <class T> class NiPointer {
public:
  T *m_pObject;

  NiPointer(T *apObject) throw() : m_pObject(apObject) {
    if (apObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};

template <class T>
class RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned int i) const { return static_cast<T *>(data)[i]; }
};

typedef BSSimpleList<TESObjectREFR *> RefList;

static __forceinline RefList *InitRefList(RefList *apNode, TESObjectREFR *apItem) throw() {
  apNode->m_item = apItem;
  apNode->m_pkNext = 0;
  return apNode;
}

static __forceinline RefList *NewRefList(TESObjectREFR *apItem) throw() {
  void *pMem = MemAlloc(sizeof(RefList));
  return pMem ? InitRefList(static_cast<RefList *>(pMem), apItem) : 0;
}

static __forceinline void AddHead(RefList *apList, TESObjectREFR *apItem) throw() {
  if (apList->m_item) {
    void *pMem = MemAlloc(sizeof(RefList));
    RefList *pNode = pMem ? InitRefList(static_cast<RefList *>(pMem), apList->m_item) : 0;
    pNode->m_pkNext = apList->m_pkNext;
    apList->m_pkNext = pNode;
  }
  apList->m_item = apItem;
}

extern void FUN_1403c4720(class TESObjectCELL *self) throw();

class TESObjectCELL {
public:
  virtual ~TESObjectCELL();
  char pad08[0x68];
  RefArray<NiPointer<TESObjectREFR> > ReferencesA;   // 0x70
  char pad88[0x38];
  BSSpinLock kSpinLock;                              // 0xc0

  void CellRefLockEnter() throw() { FUN_1403c4720(this); }
  void CellRefLockExit() throw() { kSpinLock.Unlock(); }
  BSSimpleList<TESObjectREFR *> *GetDestructibleObjectList();
};

// src: PC_PDB_2019 0x1403b8990
BSSimpleList<TESObjectREFR *> *TESObjectCELL::GetDestructibleObjectList() {
  MemoryContext kContext(0x64);
  CellRefLockEnter();
  RefList *pList = NewRefList(0);
  for (int i = ReferencesA.size - 1; i >= 0; --i) {
    NiPointer<TESObjectREFR> spRef(ReferencesA[i].m_pObject);
    if (spRef) {
      if (spRef->IsDestructible() && spRef->Get3D())
        AddHead(pList, spRef);
    }
  }
  CellRefLockExit();
  return pList;
}
}   // namespace f4m_1403b8990
#pragma pop_macro("V16")
#pragma pop_macro("V4")
