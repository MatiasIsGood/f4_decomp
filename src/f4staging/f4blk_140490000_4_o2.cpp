// src/f4staging/f4blk_140490000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1404940f0
namespace f4m_1404940f0 {
class TESWorldSpace;

class TESObjectCELL {
public:
    bool IsInterior() const { return (cellFlags & 1) != 0; }
    void GetDataXandY(int& x, int& y) const;
    void SetWorldSpace(TESWorldSpace* world);

    uint8_t unknown00[0x40];
    uint16_t cellFlags;
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t input, uint32_t initial);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern BSSpinLock DAT_1459d97d8;

class MemoryContextChange {
public:
    explicit MemoryContextChange(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() const { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

class TESWorldSpace {
public:
    void ReleaseCell(TESObjectCELL* cell);

private:
    struct CellTable {
        struct Entry {
            uint32_t key;
            TESObjectCELL* cell;
            Entry* next;
        };

        uint32_t unknown00;
        uint32_t capacity;
        uint32_t freeCount;
        uint32_t lastFree;
        Entry* sentinel;
        uint8_t unknown18[8];
        Entry* entries;
    };

    uint8_t unknown00[0x48];
    CellTable exteriorCells;
};

// src: PC_PDB_2019 0x1404940f0
void TESWorldSpace::ReleaseCell(TESObjectCELL* cell) {
    const MemoryContextChange context(0x68);
    if (cell && !cell->IsInterior()) {
        int x;
        int y;
        cell->GetDataXandY(x, y);
        const uint32_t key = (static_cast<uint32_t>(static_cast<int16_t>(x)) << 16) | static_cast<uint16_t>(y);
        DAT_1459d97d8.Lock();
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        if (exteriorCells.entries) {
            CellTable::Entry* entry = &exteriorCells.entries[hash & (exteriorCells.capacity - 1)];
            if (entry->next) {
                CellTable::Entry* previous = nullptr;
                bool matches = false;
                do {
                    if (entry->key == key) {
                        matches = entry->cell == cell;
                        if (matches) {
                            break;
                        }
                        entry = exteriorCells.sentinel;
                    } else {
                        previous = entry;
                        entry = entry->next;
                    }
                } while (entry != exteriorCells.sentinel);

                if (matches) {
                    CellTable::Entry* next = entry->next;
                    if (next == exteriorCells.sentinel) {
                        if (previous) {
                            previous->next = exteriorCells.sentinel;
                        }
                        entry->next = nullptr;
                    } else {
                        entry->next = nullptr;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = nullptr;
                    }
                    ++exteriorCells.freeCount;
                    cell->SetWorldSpace(nullptr);
                }
            }
        }
        DAT_1459d97d8.Unlock();
    }
    context.Restore();
}
}   // namespace f4m_1404940f0

// @f4 0x140494320
namespace f4m_140494320 {
uint64_t FUN_140374cc0(uint64_t);
uint64_t FUN_140498fe0(uint64_t, uint64_t, uint32_t);

uint64_t FUN_140494320(uint64_t arg1)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    FUN_140374cc0(arg1 + 0x258);
    outputValue2 = reinterpret_cast<uintptr_t>(&outputValue1);
    outputValue1 = arg1 + 0x258;
    const uint64_t callResult2 = FUN_140498fe0(arg1, reinterpret_cast<uintptr_t>(&outputValue2), 0);
    return callResult2;
}
}   // namespace f4m_140494320

// @f4 0x140494370
namespace f4m_140494370 {
class TESObjectREFR;

class TESObjectCELL {
public:
    void GetDataXandY(int& aiX, int& aiY) const;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

// Only what the lookup reads (names are guesses except those from the symbols).
class TESWorldSpace {
public:
    struct Entry {
        unsigned int uiKey;                  // 00
        BSSimpleList<TESObjectREFR*>* pValue;  // 08
        Entry* pNext;                        // 10
    };

    struct OverlapTable {
        uint64_t uiHashPolicy;  // 00 (placeholder: the empty hash policy base)
        uint32_t uiPad08;       // 08 (placeholder)
        uint32_t uiCapacity;    // 0C
        uint32_t uiFree;        // 10
        uint32_t uiLastFree;    // 14
        Entry* pTerminator;     // 18
        uint64_t uiAllocator;   // 20 (placeholder: the allocator's state)
        Entry* pTable;          // 28

        // The number of live entries (the capacity minus the free slots).
        unsigned int size() const { return uiCapacity - uiFree; }

        Entry* Find(unsigned int auiHash, unsigned int auiKey) const
        {
            Entry* pFound = 0;
            if (pTable) {
                Entry* pEntry = &pTable[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext) {
                    do {
                        if (pEntry->uiKey == auiKey) {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pTerminator);
                }
            }
            return pFound;
        }
    };

    BSSimpleList<TESObjectREFR*>* GetOverlappedMultiBoundRefs(TESObjectCELL* apCell);

    uint64_t uiUnknown00;  // meaning unknown (TESForm, TESFullName, TESTexture bases, CellMap and other fields)
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    OverlapTable OverlappedMultiboundMap;  // E0
};

// src: PC_PDB_2019 0x140494370
BSSimpleList<TESObjectREFR*>* TESWorldSpace::GetOverlappedMultiBoundRefs(TESObjectCELL* apCell)
{
    BSSimpleList<TESObjectREFR*>* pResult = 0;
    if (OverlappedMultiboundMap.size() != 0) {
        int icellx;
        int icelly;
        apCell->GetDataXandY(icellx, icelly);
        unsigned int uiKey = ((short)icellx << 16) | (unsigned short)icelly;
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, uiKey, 0);
        Entry* pEntry = OverlappedMultiboundMap.Find(uiHash, uiKey);
        if (pEntry)
            pResult = pEntry->pValue;
    }
    return pResult;
}
}   // namespace f4m_140494370

// @f4 0x1404948c0
#pragma push_macro("MemoryManager_1404948c0")
namespace f4m_1404948c0 {
// addr: 0x1404948c0
// src: reasoned from PC_PDB_2019 0x1404948c0

#define MemoryManager_1404948c0 MemoryManager

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext_1404948c0 {
public:
    explicit ScopedMemoryContext_1404948c0(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext_1404948c0() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager_1404948c0 {
public:
    static MemoryManager_1404948c0& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager_1404948c0*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned) throw();

    static void Free(void* apMemory) { GetSingleton().Deallocate(apMemory, false); }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

class TESObjectCELL_1404948c0;
class TESObjectREFR_1404948c0;
class BGSTerrainManager_1404948c0;
class TESClimate_1404948c0;

template <class T>
class BSSimpleList_1404948c0;

template <class T>
class NiPointer_1404948c0 {
public:
    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray_1404948c0 : public Allocator, public BSTArrayBase {};

// BSTHashMap with the default scatter table: an open hash table with chained overflow entries.
template <class Key, class Value>
class BSTHashMap_1404948c0 {
public:
    struct Entry_1404948c0 {
        Key key;
        Value value;
        Entry_1404948c0* pNext;
    };

    uint64_t uiUnknown00;
    uint32_t uiUnknown08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry_1404948c0* pSentinel;
    void* pAllocator;
    Entry_1404948c0* pTable;
};

// The clearRefList lambda of TESWorldSpace::ClearMultiBoundRefs.
void FUN_1404985d0(const void* apLambda, unsigned int auiKey, BSSimpleList_1404948c0<TESObjectREFR_1404948c0*>* apList) throw();

struct ClearRefList_1404948c0 {
    void operator()(unsigned int auiKey, BSSimpleList_1404948c0<TESObjectREFR_1404948c0*>* apList) const {
        FUN_1404985d0(this, auiKey, apList);
    }
};

class TESForm_1404948c0 {
public:
    virtual ~TESForm_1404948c0();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t cUnknown1B;
    uint32_t uiUnknown1C;
};

class TESFullName_1404948c0 {
public:
    virtual ~TESFullName_1404948c0();

    const char* pFullName;
};

class TESTexture_1404948c0 {
public:
    virtual ~TESTexture_1404948c0();

    const char* pTextureName;
};

class TESWorldSpace_1404948c0 : public TESForm_1404948c0, public TESFullName_1404948c0, public TESTexture_1404948c0 {
public:
    struct ShortPoint_1404948c0 {
        short x;
        short y;
    };

    void FUN_1404948c0();

    BSTHashMap_1404948c0<int, TESObjectCELL_1404948c0*> CellMap;
    TESObjectCELL_1404948c0* pPersistentCell;
    BGSTerrainManager_1404948c0* pTerrainManager;
    TESClimate_1404948c0* pClimate;
    unsigned char cFlags;
    unsigned short sParentUseFlags;
    unsigned char cWorldFlags;
    ShortPoint_1404948c0 FixedCenter;
    BSTHashMap_1404948c0<unsigned int, BSTArray_1404948c0<NiPointer_1404948c0<TESObjectREFR_1404948c0>, BSTArrayHeapAllocator>*> FixedPersistentRefMap;
    BSTArray_1404948c0<NiPointer_1404948c0<TESObjectREFR_1404948c0>, BSTArrayHeapAllocator> MobilePersistentRefs;
    BSTHashMap_1404948c0<unsigned int, BSSimpleList_1404948c0<TESObjectREFR_1404948c0*>*> OverlappedMultiboundMap;
};

void TESWorldSpace_1404948c0::FUN_1404948c0() {
    ScopedMemoryContext_1404948c0 memoryContext(0x68);
    ClearRefList_1404948c0 clearRefList;
    if (OverlappedMultiboundMap.pTable) {
        BSTHashMap_1404948c0<unsigned int, BSSimpleList_1404948c0<TESObjectREFR_1404948c0*>*>::Entry_1404948c0* pEntry = OverlappedMultiboundMap.pTable;
        uint32_t uiCount = OverlappedMultiboundMap.uiCapacity;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                clearRefList(pEntry->key, pEntry->value);
                pEntry->pNext = nullptr;
            }
            ++pEntry;
        }
        MemoryManager_1404948c0::Free(OverlappedMultiboundMap.pTable);
        OverlappedMultiboundMap.pTable = nullptr;
        OverlappedMultiboundMap.uiCapacity = 0;
    } else {
        OverlappedMultiboundMap.uiCapacity = 0;
    }
    OverlappedMultiboundMap.uiFree = 0;
    OverlappedMultiboundMap.uiLastFree = 0;
}
}   // namespace f4m_1404948c0
#pragma pop_macro("MemoryManager_1404948c0")

// @f4 0x1404949c0
namespace f4m_1404949c0 {
struct Obj {
    char m_pad_0x0[0x160];
    void* m_value;
};

void* FUN_1404949c0(Obj* self) { return self->m_value; }
}   // namespace f4m_1404949c0

// @f4 0x1404949d0
namespace f4m_1404949d0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
inline void *allocate(size_t size, unsigned alignment = 0) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  return FUN_141b0efd0(&DAT_1438cc980, size, alignment, alignment != 0);
}

struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
};
template <class T> struct NiPointer {
  T *value;
  void reset(T *p) {
    T *old = value;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->references);
      value = p;
      if (old && !AtomicDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
struct NiNode : NiRefObject {};
struct BSPortalGraph : NiRefObject {
  char graphData[0x60];
  NiPointer<NiNode> sharedNode;
  char portalData[0x48];
  unsigned worldID;
};
extern BSPortalGraph *FUN_141cbc450(void *);
extern NiNode *FUN_141b98920(void *, unsigned);
struct FixedString {
  const char *text;
};
extern FixedString *FUN_141b41d40(FixedString *, const char *);
extern void FUN_141b41e60(FixedString *);
extern void FUN_141b97820(NiNode *, const FixedString *);
struct ShaderScene;
struct ShaderSceneMethods {
  void *slots[65];
  void (*setNode)(ShaderScene *, unsigned, NiNode *);
};
struct ShaderScene {
  const ShaderSceneMethods *methods;
};
extern ShaderScene *DAT_146721b70;
extern const unsigned DAT_1436e9e20, DAT_1436e9e24;
struct BoundMap {
  char policies[12];
  unsigned capacity, freeCount, lastFree;
  const unsigned *sentinel;
  void *allocator;
  void *entries;
  explicit BoundMap(const unsigned *end)
      : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
};
struct TESWorldSpace {
  char formHeader[0x14];
  unsigned formID;
  char worldData[0x148];
  NiPointer<BSPortalGraph> portalGraph;
  BoundMap *multiboundRefMap, *refMultiboundMap;
  NiPointer<NiNode> multiboundNode, portalSharedNode;
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() const { DAT_146a8c9c0 = previous; }
};
BSPortalGraph *FUN_1404949d0(TESWorldSpace *world) {
  MemoryContext category(24);
  if (!world->portalGraph.value) {
    void *block = allocate(0xc8);
    world->portalGraph.reset(block ? FUN_141cbc450(block) : 0);
    world->portalGraph.value->worldID = world->formID;
    if (!world->multiboundRefMap)
      world->multiboundRefMap =
          new (allocate(sizeof(BoundMap))) BoundMap(&DAT_1436e9e20);
    if (!world->refMultiboundMap)
      world->refMultiboundMap =
          new (allocate(sizeof(BoundMap))) BoundMap(&DAT_1436e9e24);
    block = allocate(0x140, 16);
    world->multiboundNode.reset(block ? FUN_141b98920(block, 0) : 0);
    NiNode *multi = world->multiboundNode.value;
    FixedString multiName;
    FUN_141b97820(multi, FUN_141b41d40(&multiName, "MultiBoundNode Node"));
    FUN_141b41e60(&multiName);
    DAT_146721b70->methods->setNode(DAT_146721b70, 8,
                                    world->multiboundNode.value);
    block = allocate(0x140, 16);
    world->portalSharedNode.reset(block ? FUN_141b98920(block, 0) : 0);
    NiNode *shared = world->portalSharedNode.value;
    FixedString sharedName;
    FUN_141b97820(shared, FUN_141b41d40(&sharedName, "Portal-shared Node"));
    FUN_141b41e60(&sharedName);
    DAT_146721b70->methods->setNode(DAT_146721b70, 9,
                                    world->portalSharedNode.value);
    world->portalGraph.value->sharedNode.reset(world->portalSharedNode.value);
  }
  BSPortalGraph *graph = world->portalGraph.value;
  category.restore();
  return graph;
}
}   // namespace f4m_1404949d0

// @f4 0x140494f90
namespace f4m_140494f90 {
// Release the two optional references held by the object through the global
// manager's dispatch table. The manager pointer and the table slot are fixed
// by the engine's layout.
struct DispatchTable;

struct Manager {
    DispatchTable* table;
};

struct DispatchTable {
    char pad[0x208];
    void (*dispatch)(Manager* manager, int code, void* item);
};

extern "C" Manager* DAT_146721b70;

struct Target {
    char pad[0x178];
    void* itemA;
    void* itemB;
};

void FUN_140494f90(Target* self)
{
    void* a = self->itemA;
    if (a) {
        Manager* manager = DAT_146721b70;
        manager->table->dispatch(manager, 8, a);
    }
    void* b = self->itemB;
    if (b) {
        Manager* manager = DAT_146721b70;
        manager->table->dispatch(manager, 9, b);
    }
}
}   // namespace f4m_140494f90

// @f4 0x140494ff0
namespace f4m_140494ff0 {
extern "C" void* DAT_146721b70;

struct Cls_140494ff0 {
    uint8_t unk00[0x178];
    void* ptr178;
    void* ptr180;
};

extern "C" void FUN_140494ff0(Cls_140494ff0* self)
{
    if (self->ptr178 != nullptr) {
        void* obj = DAT_146721b70;
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0x1e8 / 8])(obj, self->ptr178);
    }
    if (self->ptr180 != nullptr) {
        void* obj = DAT_146721b70;
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0x1e8 / 8])(obj, self->ptr180);
    }
}
}   // namespace f4m_140494ff0
