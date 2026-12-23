// src/f4staging/f4blk_140190000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTSingletonSDM.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1401915b0
namespace f4m_1401915b0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern __declspec(thread) unsigned DAT_146a8c9c0;

static inline void freeGrassMemory(void *object) {
    MemoryManager::Instance().Deallocate(object, false);
}

template <class T>
static __forceinline void eraseSwap(BSTArray<T, BSTArrayHeapAllocator> &array, unsigned j) {
    unsigned remaining = array.size - j - 1;
    unsigned count = 1;
    if (remaining < count)
        count = remaining;
    static_cast<T *>(array.data)[j].~T();
    array.MoveItems(array.data, j, array.size - count, count, sizeof(T));
    --array.size;
}

struct CellGrassData {
    unsigned __int64 key;
    char instanceData[16];
    BSTArray<unsigned, BSTArrayHeapAllocator> handles;
};

extern BSTArray<CellGrassData *, BSTArrayHeapAllocator> *FUN_140099210(ExtraDataList *, bool);
extern void FUN_1400992c0(ExtraDataList *);
// The per-cell record is destroyed before its storage is freed.
extern void FUN_1403c5c00(CellGrassData *);
extern void FUN_141cc4d30(BSTArray<unsigned, BSTArrayHeapAllocator> *apHandles);

class TESObjectCELL : public TESForm {
  public:
    char fullName[0x10];
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded, bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
};

class NiAVObject : public NiRefObject {};
class BSInstanceTriShape : public NiAVObject {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
  public:
    char geometry[0x198];
    unsigned instanceCount;
    void removeHandle(unsigned handle) {
        struct Methods {
            void *geometryMethods[71];
            void (*removeHandle)(BSMultiStreamInstanceTriShape *, unsigned);
        };
        (*reinterpret_cast<Methods **>(this))->removeHandle(this, handle);
    }
};
extern void FUN_141cc4bd0(BSMultiStreamInstanceTriShape *);
struct ModelEntry;
struct GrassType {
    BSMultiStreamInstanceTriShape *shape;
    ModelEntry *modelEntry;
    ~GrassType();
    static void operator delete(void *p) { freeGrassMemory(p); }
};
class NiNode : public NiAVObject {
  public:
    void DetachChild(NiAVObject *child) {
        struct Methods {
            void *nodeMethods[61];
            void (*detach)(NiNode *, NiAVObject *);
        };
        (*reinterpret_cast<Methods **>(this))->detach(this, child);
    }
};

struct ModelEntryQueue {
    BSNonReentrantSpinLock Lock;
    ModelEntry *pHead, **ppTail;
};
// The queue and release action share the same model entry pointer.
extern bool FUN_141b6e100(ModelEntry *apEntry);
extern void FUN_14000e6f0(ModelEntryQueue *self, ModelEntry *apEntry);
struct ReleaseQueue {
    ModelEntryQueue buckets[512];
    volatile unsigned step;
    void Push(ModelEntry *entry, unsigned delay) {
        delay += step;
        FUN_14000e6f0(&buckets[delay % 512], entry);
    }
};
struct ModelDatabase {
    char modelData[0x88700];
    ReleaseQueue queue;
};
extern ModelDatabase *DAT_1458cd0a0;
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);

inline GrassType::~GrassType() {
    ModelEntry *entry = modelEntry;
    if (entry) {
        ModelDatabase *db = DAT_1458cd0a0;
        if (FUN_141b6e100(entry))
            db->queue.Push(entry, 511);
    }
}

struct GrassMap {
    struct Entry {
        unsigned __int64 key;
        GrassType *value;
        Entry *next;
    };
    void *allocator;
    unsigned reserved, capacity, freeCount, freeIndex;
    Entry *sentinel;
    void *tableAllocator;
    Entry *entries;

    bool get(const unsigned __int64 &key, GrassType **out) const {
        unsigned hash;
        FUN_141b10830(hash, key, 0);
        Entry *found = 0;
        if (entries) {
            Entry *entry = entries + (static_cast<size_t>(hash) & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool present = found != 0;
        if (present && out)
            *out = found->value;
        return present;
    }
    __forceinline void remove(const unsigned __int64 &key, GrassType **out) {
        unsigned hash;
        FUN_141b10830(hash, key, 0);
        if (!entries)
            return;
        Entry *entry = entries + (static_cast<size_t>(hash) & (capacity - 1));
        if (!entry->next)
            return;
        Entry *previous = 0;
        do {
            if (entry->key != key) {
                previous = entry;
                entry = entry->next;
            } else {
                if (out)
                    *out = entry->value;
                Entry *following = entry->next;
                if (following == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(Entry), following, sizeof(Entry));
                    following->next = 0;
                }
                ++freeCount;
                return;
            }
        } while (entry != sentinel);
    }
};

template <class T> struct QueueLockPolicy {
    static void Lock(T &lock) {
        struct SpinWait {
            unsigned spins;
            SpinWait() : spins(0) {}
            void wait() {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else
                    Sleep(1);
            }
        } spin;
        while (_InterlockedCompareExchange(reinterpret_cast<long *>(&lock.uiLock), 1, 0)) {
            spin.wait();
        }
        _mm_mfence();
    }
    static void Unlock(T &lock) {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long *>(&lock.uiLock), 0);
    }
};

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

template <class T> class NiPointer {
  public:
    T *m_pObject;
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer> {
    bool bSavingData;
    GrassMap GrassTypeMap;
    BSNonReentrantSpinLock GrassTypeMapLock, AttachQueueLock;
    BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator> AttachQueue;
    float fGrassRadius;
    NiPointer<NiNode> spGrassNode;

  public:
    void RemoveCellGrass(TESObjectCELL &arCell);
};

// src: PC_PDB_2019 0x1401915b0
void BGSGrassManager::RemoveCellGrass(TESObjectCELL &arCell) {
    MemoryContext context(32);
    BSAutoLock<BSSpinLock> cellLock(arCell.GrassCreateLock);
    BSTArray<CellGrassData *, BSTArrayHeapAllocator> *records =
        FUN_140099210(arCell.spExtraList.pPtr, false);
    if (records) {
        for (unsigned i = 0; i < records->size; ++i) {
            CellGrassData *record = static_cast<CellGrassData **>(records->data)[i];
            GrassType *ptype = 0;
            if (GrassTypeMap.get(record->key, &ptype)) {
                BSMultiStreamInstanceTriShape *shape = ptype->shape;
                if (shape) {
                    for (unsigned j = 0; j < record->handles.size; ++j)
                        shape->removeHandle(static_cast<unsigned *>(record->handles.data)[j]);
                    if (!shape->instanceCount) {
                        {
                            BSAutoLock<BSNonReentrantSpinLock, QueueLockPolicy> guard(
                                AttachQueueLock);
                            spGrassNode->DetachChild(shape);
                            for (unsigned j = 0; j < AttachQueue.size; ++j) {
                                if (static_cast<NiPointer<BSInstanceTriShape> *>(
                                        AttachQueue.data)[j] == shape) {
                                    eraseSwap(AttachQueue, j);
                                    --j; // Recheck the element moved in from the end.
                                }
                            }
                        }
                        FUN_141cc4bd0(shape);
                        GrassTypeMap.remove(record->key, &ptype);
                        delete ptype;
                    }
                }
            }
            FUN_141cc4d30(&record->handles);
            FUN_1403c5c00(record);
            freeGrassMemory(record);
        }
        FUN_1400992c0(arCell.spExtraList.pPtr);
    }
}
}   // namespace f4m_1401915b0

// @f4 0x140191b20
namespace f4m_140191b20 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class NiNode
{
public:
    void DetachAllChildren();
};

class GrassType;
void FUN_140195e20(GrassType* apGrassType, unsigned int auiFlags);

class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitState);

public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    static void Free(void* apMemory)
    {
        GetSingleton()->Deallocate(apMemory, false);
    }
};

struct AllocationContextScope
{
    int32_t iOldContext;

    explicit AllocationContextScope(int32_t aiNewContext)
        : iOldContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aiNewContext;
    }

    ~AllocationContextScope()
    {
        DAT_146a8c9c0 = iOldContext;
    }
};

struct GrassTypeMapEntry
{
    uint64_t key;
    GrassType* value;
    GrassTypeMapEntry* pNext;
};

struct GrassTypeMapTable
{
    uint8_t pad00[0x0c];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    const GrassTypeMapEntry* pSentinel;
    uint64_t uiAllocatorPad;
    GrassTypeMapEntry* pEntries;
};

struct AttachQueueArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class BGSGrassManager
{
public:
    void Clear();

    uint8_t bSingletonPad;
    bool bSavingData;
    GrassTypeMapTable GrassTypeMap;
    uint32_t GrassTypeMapLock;
    uint32_t AttachQueueLock;
    AttachQueueArray AttachQueue;
    float fGrassRadius;
    NiNode* spGrassNode;
};

// src: PC_PDB_2019 0x140191b20
void BGSGrassManager::Clear()
{
    AllocationContextScope scope(0x20);

    spGrassNode->DetachAllChildren();

    GrassTypeMapEntry* pEntries = GrassTypeMap.pEntries;
    if (pEntries)
    {
        uint32_t uiRemaining = GrassTypeMap.uiSize;
        if (uiRemaining)
        {
            GrassTypeMapEntry* pEntry = pEntries;
            do
            {
                --uiRemaining;
                if (pEntry->pNext)
                {
                    GrassType* pGrass = pEntry->value;
                    if (pGrass)
                    {
                        FUN_140195e20(pGrass, 1);
                    }
                    pEntry->pNext = 0;
                }
                ++pEntry;
            } while (uiRemaining);
        }
        MemoryManager::Free(GrassTypeMap.pEntries);
        GrassTypeMap.pEntries = 0;
        GrassTypeMap.uiSize = 0;
    }
    else
    {
        GrassTypeMap.uiSize = 0;
    }

    GrassTypeMap.uiFreeCount = 0;
    GrassTypeMap.uiFreeOffset = 0;
}
}   // namespace f4m_140191b20

// @f4 0x140191c10
namespace f4m_140191c10 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // Windows API

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;   // 0x0
};

class NiAVObject : public NiRefObject {};
class BSInstanceTriShape : public NiAVObject {};

class NiNode : public NiAVObject {
public:
    virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05(); virtual void vf06();
    virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21();
    virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25(); virtual void vf26();
    virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36();
    virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40(); virtual void vf41();
    virtual void vf42(); virtual void vf43(); virtual void vf44(); virtual void vf45(); virtual void vf46();
    virtual void vf47(); virtual void vf48(); virtual void vf49(); virtual void vf50(); virtual void vf51();
    virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55(); virtual void vf56();
    virtual void vf57();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58 (+0x1d0)
};

class BSMultiStreamInstanceTriShape {
public:
    static void ProcessGroupAttachQueue();
};

class GrassType;

// src: PC_PDB_2019 BSTSDMTraits / BSTSingletonSDMOpStaticBuffer / BSTSingletonSDMBase / BSTSingletonSDM (empty, size 1)
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Op> struct BSTSDMTraits {};
template <class Traits> struct BSTSingletonSDMBase;
template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : BSTSDMTraits<T, Op>, Op {};
template <class T, template <class> class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > > {};

// src: PC_PDB_2019 class layouts BSTHashMap / BSTHashMapBase / BSTScatterTable / BSTScatterTableBase / BSTScatterTableKernel
// (empty traits, hash policy and allocator bases; the kernel's counters and the table pointer)
template <class K, class V> struct BSTScatterTableEntry;
struct BSTScatterTableTraitsBase {};          // src: reasoned (empty traits base)
struct BSTScatterTableDefaultHashPolicyBase {};   // src: reasoned (empty hash policy base)
struct BSTScatterTableHeapAllocatorBase {};   // src: reasoned (empty allocator base)
template <class K, class V>
struct BSTScatterTableKernel : BSTScatterTableTraitsBase, BSTScatterTableDefaultHashPolicyBase {
    unsigned int uiSize;                        // 0x04
    unsigned int uiFree;                        // 0x08
    unsigned int uiLastFree;                    // 0x0c
    BSTScatterTableEntry<K, V>* pTerminator;    // 0x10
};
template <class K, class V>
struct BSTScatterTableBase : BSTScatterTableKernel<K, V>, BSTScatterTableHeapAllocatorBase {
    BSTScatterTableEntry<K, V>* pTable;         // 0x20
};
struct BSTHashMapTraitsBase {};               // src: reasoned (empty traits base)
template <class K, class V>
struct BSTHashMap : BSTHashMapTraitsBase, BSTScatterTableBase<K, V> {};

class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void ProcessAttachQueue();

    bool bSavingData;                                 // 0x01
    BSTHashMap<unsigned __int64, GrassType*> GrassTypeMap;   // 0x08
    BSNonReentrantSpinLock GrassTypeMapLock;          // 0x38
    BSNonReentrantSpinLock AttachQueueLock;           // 0x3c
    BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator> AttachQueue;   // 0x40
    float fGrassRadius;                               // 0x58
    NiPointer<NiNode> spGrassNode;                    // 0x60
    int iGrassEvalRadius;                             // 0x68
    int iGrassEvalSquared;                            // 0x6c
    unsigned int uiEvalChunkRadius;                   // 0x70
    unsigned short* pInstanceData;                    // 0x78
    bool bEnabled;                                    // 0x80
};


// BSNonReentrantSpinLock::Lock (0x140004c90): spin with a Sleep(0) back-off, then Sleep(1).
// src: reasoned (body from the disassembly of 0x140004c90)
inline void FUN_140004c90(BSNonReentrantSpinLock* apLock)
{
    unsigned int uiSpin = 0;   // src: reasoned
    while (_InterlockedCompareExchange(reinterpret_cast<long*>(&apLock->uiLock), 1, 0) != 0) {
        if (uiSpin < 10000) {
            ++uiSpin;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
}

// src: reasoned (the default policy calls the lock's own Lock and Unlock)
template <>
struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock> {
    static void Lock(BSNonReentrantSpinLock& arLock) { FUN_140004c90(&arLock); }
    static void Unlock(BSNonReentrantSpinLock& arLock)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&arLock.uiLock), 0);
    }
};

// src: exe symbols (??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z)
enum MEM_CONTEXT {
    MC_GRASS = 0x20   // src: reasoned (the grass manager's context)
};

// Files the allocations of its scope under a memory context; restores the previous one at scope exit.
// src: exe symbols (AutoMemContext, constructor 0x1400078e0; body from its disassembly)
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abPush, const char* apFile, int aiLine)
    {
        eOldContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }
    MEM_CONTEXT eOldContext;   // src: reasoned
};

// A cursor over the queue's items, held in a one-member struct.  src: reasoned
// Q14: the cursor lives in a struct so its register is picked before the lock's, as in the game's code
struct QueueCursor {
    NiPointer<BSInstanceTriShape>* pItem;   // src: reasoned
};

// src: PC_PDB_2019 0x140191c10
void BGSGrassManager::ProcessAttachQueue()
{
    AutoMemContext kMemContext(MC_GRASS, true, __FILE__, __LINE__);
    BSAutoLock<BSNonReentrantSpinLock> kLock(AttachQueueLock);
    for (unsigned int i = 0; i < AttachQueue.size; ++i)
        spGrassNode->AttachChild(static_cast<NiPointer<BSInstanceTriShape>*>(AttachQueue.data)[i], true);
    QueueCursor kItems = { static_cast<NiPointer<BSInstanceTriShape>*>(AttachQueue.data) };   // Q14: struct cursor (register order)
    if (kItems.pItem) {
        if (AttachQueue.size) {
            unsigned __int64 uiCount = AttachQueue.size;   // src: reasoned
            do {
                kItems.pItem->~NiPointer<BSInstanceTriShape>();
                ++kItems.pItem;
            } while (--uiCount);
        }
        AttachQueue.size = 0;
    }
    BSMultiStreamInstanceTriShape::ProcessGroupAttachQueue();
}
}   // namespace f4m_140191c10
