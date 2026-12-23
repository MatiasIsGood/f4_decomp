// src/f4staging/f4blk_1403c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <new>

// @f4 0x1403c23e0
namespace f4m_1403c23e0 {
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


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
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

// A cell of the world.  src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    // src: f4decomp_symbols.json (TESObjectCELL::AttachObjectToMultibounds)
    void AttachObjectToMultibounds(TESObjectREFR* apRef, bool aForceRoomTest, bool aMultipleRoomTest);
    void AttachObjectToMultibounds(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool aForceRoomTest, bool aMultipleRoomTest);
};

// Attaches the handle's reference to the cell's multibounds.
// src: PC_PDB_2019 0x1403c23e0
void TESObjectCELL::AttachObjectToMultibounds(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool aForceRoomTest, bool aMultipleRoomTest)
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(ahRef);
    AttachObjectToMultibounds(spref, aForceRoomTest, aMultipleRoomTest);
}
}   // namespace f4m_1403c23e0

// @f4 0x1403c2470
namespace f4m_1403c2470 {
class NiNode;
class NiAVObject {
public:
  char objectState[0x28];
  NiNode *m_parent;
};
class TESObjectREFR;
class BSOcclusionShape;
class BSPortalGraph {
public:
  void AddOccluder(BSOcclusionShape *);
};
class ExtraDataList {
public:
  TESObjectREFR *GetMultiBoundRef() const;
  BSOcclusionShape *GetOcclusionShape();
};
class TESObjectREFR : public TESForm {
public:
  char referenceState[0xc0];
  TESForm *pObjectReference;
  char loadedState[0x18];
  ExtraDataList *spExtraList;
  NiAVObject *GetCurrent3D() {
    struct Methods {
      void *referenceMethods[178];
      NiAVObject *(*getCurrent3D)(TESObjectREFR *);
    };
    return (*reinterpret_cast<Methods **>(this))->getCurrent3D(this);
  }
  bool HasFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};
extern TESForm *DAT_1459d6f08, *DAT_1459d6f00;
extern bool DAT_1436e9c30;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned saved;
  MemoryContext() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 103; }
  ~MemoryContext() { DAT_146a8c9c0 = saved; }
};
struct BSTObjectArenaScrapAllocBase {
  void *heap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
struct RoomNode {
  char keys[32];
  RoomNode *next;
  char handles[64];
  unsigned occupied;
  char children[20];
};
struct RoomSet {
  BSTObjectArenaScrapAlloc allocator;
  unsigned count, capacity;
  RoomNode *root;
  RoomNode *freeNode;
  ~RoomSet();
  RoomSet() : count(0), capacity(8), root(0), freeNode(0) {
    RoomNode *node =
        static_cast<RoomNode *>(allocator.Allocate(sizeof(RoomNode)));
    node->occupied = 0;
    node->next = 0;
    root = node;
  }
};
extern void FUN_1400ab100(RoomSet *);
inline RoomSet::~RoomSet() { FUN_1400ab100(this); }
struct MultiboundMap {
  void *traits;
  char table[40];
};
struct LoadedCellData {
  char nodes[0x60];
  MultiboundMap multibounds;
};
class TESWorldSpace {
public:
  char worldData[0x168];
  MultiboundMap *pMultiboundRefMap;
};
class TESObjectCELL;
struct RoomVisitor {
  RoomSet &examined;
  bool &forceTest;
  bool &testRooms;
  TESObjectREFR *&ref;
  NiAVObject *&child;
  TESObjectCELL *cell;
  bool &attached;
  bool &foundRoom;
  bool &multipleRoomTest;
};
extern void FUN_1403cf750(void *, RoomVisitor &);
extern bool FUN_1403c4460(TESObjectCELL *, TESObjectREFR *, NiAVObject *,
                          RoomSet &, bool &);
extern bool FUN_1403c8920(TESObjectCELL *, TESObjectREFR *, NiAVObject *);
extern void FUN_1403c8a90(TESObjectCELL *, TESObjectREFR *, NiAVObject *);
class TESObjectCELL : public TESForm {
public:
  char cellComponents[0x20];
  unsigned short sCellFlags;
  char references[0x86];
  TESWorldSpace *pWorldSpace;
  LoadedCellData *pLoadedData;
  NiNode *DynamicNode() const;
  BSPortalGraph *GetPortalGraph() const;
  bool AttemptMultiboundRefMapAttach(TESObjectREFR *apRef, NiAVObject *apRef3D,
                                     bool aFindMultibound, bool aForceRoomTest,
                                     bool aMultipleRoomTest,
                                     RoomSet &arMultiboundsExamined,
                                     bool &arFoundRoom) {
    bool attached = false;
    RoomVisitor visitor = {arMultiboundsExamined,
                           aForceRoomTest,
                           aFindMultibound,
                           apRef,
                           apRef3D,
                           this,
                           attached,
                           arFoundRoom,
                           aMultipleRoomTest};
    MultiboundMap *map = (sCellFlags & 1) ? &pLoadedData->multibounds
                                          : pWorldSpace->pMultiboundRefMap;
    FUN_1403cf750(map->table, visitor);
    return attached;
  }
  void AttachObjectToMultibounds(TESObjectREFR *, bool, bool);
};
// src: PC_PDB_2019 0x1403c2470
void TESObjectCELL::AttachObjectToMultibounds(TESObjectREFR *apRef,
                                              bool aForceRoomTest,
                                              bool aMultipleRoomTest) {
  MemoryContext context;
  if (!apRef)
    return;
  NiAVObject *child = apRef->GetCurrent3D();
  if (!child || !pLoadedData || apRef->HasFlag(14))
    return;
  TESForm *object = apRef->pObjectReference;
  if (object == DAT_1459d6f08 || object == DAT_1459d6f00 ||
      child->m_parent == DynamicNode())
    return;
  bool testRooms = false;
  if (DAT_1436e9c30 && !apRef->spExtraList->GetMultiBoundRef()) {
    unsigned type = object->cFormType;
    switch (type) {
    case 45:
    case 46:
    case 51:
    case 52:
    case 90:
      break;
    default:
      testRooms = true;
      break;
    }
  }
  if (testRooms || aForceRoomTest) {
    bool foundRoom = false;
    RoomSet multiboundsExamined;
    if (aMultipleRoomTest ||
        !FUN_1403c4460(this, apRef, child, multiboundsExamined, foundRoom)) {
      bool attached = AttemptMultiboundRefMapAttach(
          apRef, child, testRooms, aForceRoomTest, aMultipleRoomTest,
          multiboundsExamined, foundRoom);
      if (!attached && !foundRoom && !FUN_1403c8920(this, apRef, child) &&
          !foundRoom)
        FUN_1403c8a90(this, apRef, child);
    }
  }
  if (apRef->spExtraList->GetOcclusionShape() && object->cFormType != 34)
    GetPortalGraph()->AddOccluder(apRef->spExtraList->GetOcclusionShape());
}
}   // namespace f4m_1403c2470

// @f4 0x1403c2a00
namespace f4m_1403c2a00 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1403c2a00
{
    explicit ScopedMemoryContext_1403c2a00(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1403c2a00() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

extern char DAT_1438cc980;        // MemoryManager cbuffer (the singleton's storage)
extern uint32_t DAT_1438cce00;    // MemoryManager uiInitFence (2 = ready)

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)&DAT_1438cc980;
    }
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence) throw();
};

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (AtomicDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSPortalGraph : public NiRefObject
{
public:
    BSPortalGraph() throw();

    char pad10[0xc0 - 0x10];
    uint32_t uiWorldID;   // +0xc0
};

class TESWorldSpace
{
public:
    BSPortalGraph* CreatePortalGraph() throw();
};

struct LOADED_CELL_DATA
{
    char pad000[0x1b8];
    NiPointer<BSPortalGraph> spPortalGraph;   // +0x1b8
};

class TESObjectCELL
{
public:
    BSPortalGraph* CreatePortalGraph();

    char pad00[0x14];
    uint32_t formID;             // +0x14 (TESForm)
    char pad18[0x40 - 0x18];
    uint16_t sCellFlags;         // +0x40
    char pad42[0xc8 - 0x42];
    TESWorldSpace* pWorldSpace;  // +0xc8
    LOADED_CELL_DATA* pLoadedData;   // +0xd0
};

// src: PC_PDB_2019 0x1403c2a00
BSPortalGraph* TESObjectCELL::CreatePortalGraph()
{
    ScopedMemoryContext_1403c2a00 scope(0x18);
    if (!pLoadedData->spPortalGraph) {
        if (sCellFlags & 1) {
            void* memory = MemoryManager::GetSingleton().Allocate(sizeof(BSPortalGraph), 0, false);
            pLoadedData->spPortalGraph = memory ? new (memory) BSPortalGraph : 0;
            pLoadedData->spPortalGraph->uiWorldID = formID;
        } else {
            pWorldSpace->CreatePortalGraph();
            pLoadedData->spPortalGraph = 0;
        }
    }
    return pLoadedData->spPortalGraph;
}
}   // namespace f4m_1403c2a00

// @f4 0x1403c2b40
namespace f4m_1403c2b40 {
class BSPortalGraph;
class ShadowSceneNode;
class TESObjectCELL;
class TESWorldSpace;
class ShadowSceneNode {
public:
    void SetPortalGraph(BSPortalGraph *);
};
class TESObjectCELL {
public:
    void ClearPortalGraph();
};
class TESWorldSpace {
public:
    void ClearPortalGraph();
};

extern uint8_t * DAT_146721b70;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_13(int64_t * v1, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v4 + 8))(v4);
    }
    return count;
}

// src: PC_PDB_2019 0x1403c2b40
void TESObjectCELL::ClearPortalGraph()
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    int64_t v3;
    int64_t *v4;

    MemoryContextScope ctx0(0x18);
    if ((*(int64_t *)(self + 0xd0) != 0) && (v3 = *(int64_t *)(*(int64_t *)(self + 0xd0) + 0x1b8), v3 != 0)) {
        if ((((uint8_t)self[0x40] & 1) != 0) && (*(int64_t *)(DAT_146721b70 + 0x238) == v3)) {
            ((ShadowSceneNode *)(DAT_146721b70))->SetPortalGraph((BSPortalGraph *)((uint8_t *)0x0));
        }
        v4 = *(int64_t **)(*(int64_t *)(self + 0xd0) + 0x1b8);
        if (v4 != (int64_t *)0x0) {
            *(uint64_t *)(*(int64_t *)(self + 0xd0) + 0x1b8) = 0;
            v1 = v4 + 1;
            decref_13(v1, v4);
        }
        if ((((uint8_t)self[0x40] & 1) == 0) && (*(uint8_t **)(self + 200) != (uint8_t *)0x0)) {
            ((TESWorldSpace *)(*(uint8_t **)(self + 200)))->ClearPortalGraph();
        }
    }
    return;
}
}   // namespace f4m_1403c2b40
