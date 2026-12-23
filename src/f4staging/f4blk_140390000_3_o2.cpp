// src/f4staging/f4blk_140390000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>

// @f4 0x140393110
namespace f4m_140393110 {
class NiNode;
class ExteriorCellLoader;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t unk00;
    uint32_t unk04;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class TESObjectCELL {
public:
    NiNode* Get3D() const;

    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
};

struct GridCell {
    TESObjectCELL* pCell;
};

class TES {
protected:
    friend class ExteriorCellLoader;

    void AddToPreloadedExtCellBuffer(TESObjectCELL& cell);
    void AddToBuffer(TESObjectCELL* cell);

public:
    GridCell* GetGridCellForCell(TESObjectCELL* cell);
};

struct CellAttachMap {
    uint64_t unk00;
    uint64_t kernel;
};

struct CellAttachLoader {
    BSReadWriteLock MapLock;
    CellAttachMap QueuedCells;
};

struct CellAttachState {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;

    CellAttachLoader Loader;
};

struct CellAttachFunctor {
    TESObjectCELL*& pCell;
};

class ExteriorCellLoader {
public:
    void AttachLoadedCell(TESObjectCELL* apCell, bool abPreload);
};

extern TES* DAT_145aa4288;
extern CellAttachState* DAT_1459d64c8;
extern "C" void FUN_140393e90(void* pTable, CellAttachFunctor** ppFunctor);

// src: PC_PDB_2019 0x140393110
void ExteriorCellLoader::AttachLoadedCell(TESObjectCELL* apCell, bool abPreload)
{
    if (!apCell)
        return;

    if (!apCell->Get3D())
        return;

    if (abPreload)
        DAT_145aa4288->AddToPreloadedExtCellBuffer(*apCell);
    else
        DAT_145aa4288->AddToBuffer(apCell);

    GridCell* pGridCell = DAT_145aa4288->GetGridCellForCell(apCell);
    if (pGridCell && !pGridCell->pCell)
        pGridCell->pCell = apCell;

    const bool bAttach = ((apCell->flags >> 4) & 1) != 0;
    if (bAttach) {
        CellAttachState* pState = DAT_1459d64c8;
        CellAttachLoader* pLoader = &pState->Loader;
        CellAttachFunctor functor = { apCell };
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(pLoader->MapLock);
        CellAttachFunctor* pFunctor = &functor;
        FUN_140393e90(&pLoader->QueuedCells.kernel, &pFunctor);
    }
}
}   // namespace f4m_140393110

// @f4 0x1403931e0
namespace f4m_1403931e0 {
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lock;
};

extern "C" void FUN_141b10930(BSReadWriteLock* lock);
extern "C" void FUN_141b10bf0(BSReadWriteLock* lock);

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoReadLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
    BSAutoReadLock& operator=(const BSAutoReadLock& rhs) {
        if (lock != rhs.lock) {
            BSReadWriteLock* old = lock;
            lock = rhs.lock;
            if (old) {
                FUN_141b10bf0(old);
            }
        }
        return *this;
    }
};

struct ExteriorCellLoader {
    BSReadWriteLock MapLock;
    uint8_t QueuedCellMap[0x30];
};

// src: PC_PDB_2019 0x1403931e0
const void* fn_1403931e0(ExteriorCellLoader* self, BSAutoReadLock& arLockAcqire) {
    BSAutoReadLock tmp(&self->MapLock);
    BSReadWriteLock* old = arLockAcqire.lock;
    if (tmp.lock != old) {
        tmp.lock = old;
        arLockAcqire.lock = &self->MapLock;
    }
    return &self->QueuedCellMap;
}
}   // namespace f4m_1403931e0

// @f4 0x140393240
namespace f4m_140393240 {
struct CellLoaderTask
{
    virtual void Destroy(uint32_t deallocate);

    uint64_t requestState[5];
    long references;

    void Release()
    {
        long count0 = _InterlockedDecrement(&references);
        if (count0 == 0)
        {
            Destroy(1);
        }
    }
};

extern void FUN_141ca3420(void* manager, CellLoaderTask* task, void* callback);

extern void* DAT_145fff088;

struct CellLoaderEntry;

struct CellLoaderValue
{
    CellLoaderTask* task;
    CellLoaderEntry* next;
};

struct CellLoaderEntry
{
    uint64_t key;
    CellLoaderValue value;
};

extern CellLoaderEntry DAT_1436e92f4;

template<class T>
T Replace(T& field, T replacement)
{
    T old = field;
    field = replacement;
    return old;
}

struct CellLoaderTable
{
    uint32_t count;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchStart;
    CellLoaderEntry* sentinel;
    void* allocator;
    CellLoaderEntry* entries;

    void TakeFrom(CellLoaderTable* source, CellLoaderEntry* emptySentinel)
    {
        capacity = Replace(source->capacity, uint32_t(0));
        freeCount = Replace(source->freeCount, uint32_t(0));
        freeSearchStart = Replace(source->freeSearchStart, uint32_t(0));
        sentinel = Replace(source->sentinel, emptySentinel);
        entries = Replace(source->entries, static_cast<CellLoaderEntry*>(0));
    }
};

struct CellLoaderHash
{
    uint64_t hashPolicy;
};

struct CellLoaderMap : CellLoaderHash, CellLoaderTable
{
};

struct CellLoaderLock
{
    uint32_t owner;
    uint32_t depth;
};

extern "C" void FUN_141b109b0(CellLoaderLock* lock);
extern "C" void FUN_141b10c00(CellLoaderLock* lock);
struct CellLoaderVisitor {};
extern "C" void FUN_140393c70(CellLoaderTable* table, CellLoaderVisitor* visitor);
extern "C" void FUN_140394a80(CellLoaderTable* table);

struct ExteriorCellLoader
{
    CellLoaderLock MapLock;
    CellLoaderMap QueuedCellMap;

    void ClearData();
};

inline CellLoaderTable* GetTable(CellLoaderMap* map)
{
    if (map)
    {
        return static_cast<CellLoaderTable*>(map);
    }
    return 0;
}

// src: PC_PDB_2019 0x140393240
void ExteriorCellLoader::ClearData()
{
    CellLoaderMap localmap;
    CellLoaderLock* lock = &this->MapLock;
    FUN_141b109b0(lock);
    CellLoaderTable* table = GetTable(&this->QueuedCellMap);
    localmap.TakeFrom(table, &DAT_1436e92f4);
    if (lock)
    {
        FUN_141b10c00(lock);
    }

    CellLoaderVisitor visitor;
    FUN_140393c70(&localmap, &visitor);
    CellLoaderEntry* entry = localmap.entries;
    if (entry)
    {
        uint32_t remaining = localmap.capacity;
        while (remaining)
        {
            --remaining;
            CellLoaderValue& value = entry->value;
            if (value.next)
            {
                FUN_141ca3420(DAT_145fff088, value.task, 0);
                CellLoaderTask* task = value.task;
                value.next = 0;
                if (task)
                {
                    task->Release();
                }
            }
            ++entry;
        }
    }
    else
    {
        localmap.capacity = 0;
    }
    localmap.freeCount = localmap.capacity;
    localmap.freeSearchStart = localmap.capacity;

    FUN_140394a80(&localmap);
}
}   // namespace f4m_140393240

// @f4 0x140393360
namespace f4m_140393360 {
extern "C" void* DAT_145fff088;
extern "C" bool FUN_141ca35a0(void* self, void* ptr, int flag);

extern "C" int FUN_140393360(void* a1, void* a2, void** a3, bool* a4)
{
    void* v = *a3;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v) + 0x68);
    if (p != nullptr) {
        FUN_141ca35a0(DAT_145fff088, p, 0);
    }
    bool r = FUN_141ca35a0(DAT_145fff088, *a3, 0);
    *a4 = r;
    return 1;
}
}   // namespace f4m_140393360

// @f4 0x1403933c0
namespace f4m_1403933c0 {
extern void *DAT_145fff088;
extern bool FUN_141ca35a0(void *manager, void *task, bool wait);
// src: reasoned — processes a task dependency and records the task's completion
// result.
uint32_t RecordTaskCompletion(void *context, void **task, bool *result) {
  (void)context;
  void *dependency =
      *reinterpret_cast<void **>(static_cast<uint8_t *>(*task) + 0x68);
  if (dependency)
    FUN_141ca35a0(DAT_145fff088, dependency, false);
  *result = FUN_141ca35a0(DAT_145fff088, *task, false);
  return 1;
}
}   // namespace f4m_1403933c0

// @f4 0x140393430
namespace f4m_140393430 {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_145fff088;
void FUN_141ca3420(unsigned __int64, unsigned __int64, unsigned int);

unsigned int FUN_140393430(void*, void*, Arg2* apArg2)
{
	FUN_141ca3420(DAT_145fff088, apArg2->u0, 0);
	return 1;
}
}   // namespace f4m_140393430

// @f4 0x140393460
namespace f4m_140393460 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_145fff088;
void FUN_141ca3420(unsigned __int64, unsigned __int64, unsigned int);

unsigned int FUN_140393460(void*, Arg1* apArg1)
{
	FUN_141ca3420(DAT_145fff088, apArg1->u0, 0);
	return 1;
}
}   // namespace f4m_140393460

// @f4 0x1403934b0
namespace f4m_1403934b0 {
extern "C" int FUN_1401439b0(void* self);
extern "C" void* FUN_14047fc20(void* self);
extern "C" void FUN_14033e510(void* self);

extern "C" int FUN_1403934b0(void** self, void* arg)
{
    if (FUN_1401439b0(arg) == 1) {
        void* p = FUN_14047fc20(arg);
        if (p != nullptr) {
            void* v = *static_cast<void**>(*self);
            if (*static_cast<void**>(p) == v) {
                FUN_14033e510(arg);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1403934b0

// @f4 0x140393520
namespace f4m_140393520 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140393520(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140393520

// @f4 0x1403935a0
namespace f4m_1403935a0 {
extern void* DAT_1458d08a8;

void FUN_1400f2bb0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403935a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_1400f2bb0(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403935a0

// @f4 0x140393620
namespace f4m_140393620 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140393620(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140393620

// @f4 0x1403936d0
namespace f4m_1403936d0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1403936d0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403936d0

// @f4 0x1403936f0
namespace f4m_1403936f0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1403936f0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1403936f0

// @f4 0x140393740
namespace f4m_140393740 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a8;

void FUN_1400ee8d0(DispatchSink* sink, Record* record);

bool FUN_140393740(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a8;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee8d0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140393740

// @f4 0x140393790
namespace f4m_140393790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140393790(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140393790

// @f4 0x140393850
namespace f4m_140393850 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140393850(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140393850

// @f4 0x1403938a0
namespace f4m_1403938a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403938a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403938a0

// @f4 0x140393910
namespace f4m_140393910 {
// src: reasoned name unknown; kept as the placeholder.

class TESForm {
public:
    virtual ~TESForm();
    uint8_t unk08[0x20 - 0x08];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class DoorTeleportData {
public:
    TESForm* pLinkedDoor;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    DoorTeleportData* GetTeleport() const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class BGSOpenCloseForm {
public:
    enum OPEN_STATE { };
    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

class TESObjectDOOR {
public:
    static void AttachTransitionCell(TESObjectREFR& arRef);
};

struct Context140393910 {
    TESForm** ppDoor;
};

// Attaches the transition cell to each open door that links to the given door. Always continues.
struct LinkedDoors140393910 {
    Context140393910* pContext;

    uint32_t FUN_140393910(void* apUnused, BSPointerHandle<TESObjectREFR>& arHandle);
};

uint32_t LinkedDoors140393910::FUN_140393910(void*, BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
    TESObjectREFR* pRef = spRef;
    if (pRef) {
        Context140393910* pCtx = pContext;
        if (BGSOpenCloseForm::GetOpenState(pRef) == 1) {
            DoorTeleportData* pTeleport = pRef->GetTeleport();
            if (pTeleport && pTeleport->pLinkedDoor == *pCtx->ppDoor)
                TESObjectDOOR::AttachTransitionCell(*pRef);
        }
        pRef->DecRefCount();
    }
    return 1;
}
}   // namespace f4m_140393910

// @f4 0x1403939f0
namespace f4m_1403939f0 {
struct RefObj_1403939f0 {
    virtual ~RefObj_1403939f0();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr_1403939f0 {
    RefObj_1403939f0* ptr;

    __forceinline ~NiPtr_1403939f0() {
        RefObj_1403939f0* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                delete p;
            }
        }
    }

    __forceinline NiPtr_1403939f0& operator=(const NiPtr_1403939f0& o) {
        RefObj_1403939f0* old = ptr;
        RefObj_1403939f0* np = o.ptr;
        if (old != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old) {
                long c = _InterlockedDecrement(&old->refCount);
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};

struct ScatterEntry_1403939f0 {
    uint32_t key;
    NiPtr_1403939f0 value;
    ScatterEntry_1403939f0* next;

    __forceinline ~ScatterEntry_1403939f0() {
        next = 0;
    }
};

struct ExtractFunctor_1403939f0 {
    NiPtr_1403939f0* outValue;
};

struct ScatterTable_1403939f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403939f0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1403939f0* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_1403939f0* pred);
};

// src: PC_PDB_2019 0x1403939f0
bool ScatterTable_1403939f0::ConditionalRemoveAt(ScatterEntry_1403939f0* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_1403939f0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1403939f0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1403939f0* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_1403939f0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1403939f0();
                    } else {
                        cur->~ScatterEntry_1403939f0();
                        memcpy_s(cur, sizeof(ScatterEntry_1403939f0), next, sizeof(ScatterEntry_1403939f0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1403939f0

// @f4 0x140393b50
namespace f4m_140393b50 {
struct RefObj_140393b50 {
    virtual ~RefObj_140393b50();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr_140393b50 {
    RefObj_140393b50* ptr;

    __forceinline ~NiPtr_140393b50() {
        RefObj_140393b50* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }

};

struct ScatterEntry_140393b50 {
    uint32_t key;
    NiPtr_140393b50 value;
    ScatterEntry_140393b50* next;

    __forceinline ~ScatterEntry_140393b50() {
        next = 0;
    }
};

struct AlwaysMatch_140393b50 {};

struct ScatterTable_140393b50 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140393b50* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140393b50* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_140393b50* pred);
};

// src: PC_PDB_2019 0x140393b50
bool ScatterTable_140393b50::ConditionalRemoveAt(ScatterEntry_140393b50* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_140393b50* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140393b50* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_140393b50* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_140393b50* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_140393b50();
                    } else {
                        cur->~ScatterEntry_140393b50();
                        memcpy_s(cur, sizeof(ScatterEntry_140393b50), next, sizeof(ScatterEntry_140393b50));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140393b50

// @f4 0x140393c70
namespace f4m_140393c70 {
struct LoadTask {
  virtual ~LoadTask();
  char state[0x28];
  long references;
  unsigned status;
  char taskData[0x30];
  LoadTask *related;
  void retain() { _InterlockedIncrement(&references); }
  void release() {
    unsigned int uRefs = _InterlockedDecrement(&references);
    if (!uRefs)
      delete this;
  }
};
struct StoredObject {
  LoadTask *ptr;
  void assign(const StoredObject &other) {
    LoadTask *old = ptr;
    LoadTask *value = other.ptr;
    if (old != value) {
      if (value)
        value->retain();
      ptr = value;
      if (old)
        old->release();
    }
  }
};
struct ObjectEntry {
  unsigned key;
  StoredObject object;
  ObjectEntry *next;
};
struct ObjectIterator {
  ObjectEntry *current, *end;
  ObjectIterator(ObjectEntry *p = 0, ObjectEntry *e = 0) : current(p), end(e) {}
  ObjectIterator(const ObjectIterator &o) : current(o.current), end(o.end) {}
  static bool occupiedOrEnd(ObjectEntry *entry, ObjectEntry *limit) {
    return entry >= limit || entry->next != 0;
  }
  void skipEmpty() {
    while (!occupiedOrEnd(current, end))
      ++current;
  }
  void advance() {
    do {
      ++current;
    } while (current < end && !current->next);
  }
};
extern void FUN_141b107a0(unsigned *, unsigned, unsigned);
struct ObjectTable {
  unsigned flags, capacity, freeCount, lastFree;
  ObjectEntry *sentinel;
  void *allocator;
  ObjectEntry *entries;
  ObjectEntry *end() const { return entries ? entries + capacity : 0; }
  ObjectIterator begin() const {
    ObjectIterator it;
    if (entries) {
      it.current = entries;
      it.end = entries + capacity;
      it.skipEmpty();
    }
    return ObjectIterator(it);
  }
};
struct ResourceManager;
struct TaskContext;
extern ResourceManager *DAT_145fff088;
extern bool FUN_141ca35a0(ResourceManager *, LoadTask *, TaskContext *);
struct LoadTaskVisitor {
  bool operator()(ObjectEntry &entry) const {
    StoredObject &object = entry.object;
    if (object.ptr->related)
      FUN_141ca35a0(DAT_145fff088, object.ptr->related, 0);
    return FUN_141ca35a0(DAT_145fff088, object.ptr, 0);
  }
};
void FUN_140393c70(ObjectTable *table, const LoadTaskVisitor &visit) {
  ObjectIterator it = table->begin();
  ObjectEntry *end = table->end();
  while (it.current != end) {
    if (visit(*it.current)) {
      ObjectEntry *cursor = it.current;
      ObjectEntry *const &entry = it.current;
      if (entry) {
        ObjectEntry *removed = entry->next;
        if (removed) {
          if (removed == table->sentinel) {
            unsigned hash;
            FUN_141b107a0(&hash, entry->key, 0);
            ObjectEntry *prev =
                table->entries + (size_t(table->capacity - 1) & hash);
            if (prev != entry) {
              while (prev->next != entry)
                prev = prev->next;
              prev->next = table->sentinel;
            }
            removed = entry;
            ++cursor;
          } else {
            entry->key = removed->key;
            entry->object.assign(removed->object);
            entry->next = removed->next;
            if (removed < entry)
              ++cursor;
          }
          removed->next = 0;
          LoadTask *value = removed->object.ptr;
          if (value)
            value->release();
          ++table->freeCount;
        }
        while (!ObjectIterator::occupiedOrEnd(cursor, it.end))
          ++cursor;
      }
      it.current = cursor;
    } else
      it.advance();
  }
}
}   // namespace f4m_140393c70

// @f4 0x140393fa0
namespace f4m_140393fa0 {
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_140393e90(void* entry, void** value);

struct LockRef {
    void* owner;
};

struct EntrySlot {
    char unk00[0x08];
};

struct Registration {
    LockRef lock;              // 0x00
    char unk08[0x08];
    EntrySlot entry;           // 0x10

    void FUN_140393fa0(void* value);
};

void Registration::FUN_140393fa0(void* value)
{
    FUN_141b10930(this);
    void* copy = value;
    FUN_140393e90(&this->entry, &copy);
    if (this != 0) {
        FUN_141b10bf0(this);
    }
}
}   // namespace f4m_140393fa0

// @f4 0x140393fe0
namespace f4m_140393fe0 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_140393fe0(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140393fe0
