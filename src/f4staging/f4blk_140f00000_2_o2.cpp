// src/f4staging/f4blk_140f00000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x140f023a0
namespace f4m_140f023a0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f023a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f023a0

// @f4 0x140f02420
namespace f4m_140f02420 {
extern "C" {
    extern void* DAT_1438ccfd0;
    void FUN_140006a20(void* queue, void* item, uint32_t id);
}

struct PendingItem {
    void* item;
};

struct Source {
    uint32_t id;
};

bool FUN_140f02420(Source* self, PendingItem* pending)
{
    void* item = pending->item;
    uint32_t id = self->id;
    if (!item) return false;
    FUN_140006a20(&((char*)DAT_1438ccfd0)[0x200], item, id);
    return false;
}
}   // namespace f4m_140f02420

// @f4 0x140f024b0
namespace f4m_140f024b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f024b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f024b0

// @f4 0x140f024d0
namespace f4m_140f024d0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140f024d0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140f024d0

// @f4 0x140f02520
namespace f4m_140f02520 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f02520(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f02520

// @f4 0x140f02570
namespace f4m_140f02570 {
struct Asset
{
    void* vtable;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct AssetRegistry;
struct AssetManager
{
    unsigned char managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* DAT_1438ccfd0;
void FUN_1400041b0(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->flags & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        FUN_1400041b0(&manager->registry, asset);
        (void)asset->flags;
    }
}

bool FUN_140f02570(Asset* const& entry)
{
    NotifyChangedAsset(entry, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_140f02570

// @f4 0x140f02640
namespace f4m_140f02640 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f02640Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown140f02640Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140f02640Iterator {
public:
    explicit Unknown140f02640Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140f02640Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140f02640Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown140f02640Item;

// A BSTArray of pointers on the heap allocator.
class Unknown140f02640Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140f02640Item* T;

    Unknown140f02640Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown140f02640Iterator<const T>(first);
    }
    Unknown140f02640Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown140f02640Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown140f02640Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown140f02640Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return FUN_141b10f40(this, functor, capacity, count, sizeof(T));
    }

    void FUN_140f02ba0(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool FUN_140f02640(const Unknown140f02640Array* source, Unknown140f02640Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->FUN_140f02ba0(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_140f02640

// @f4 0x140f027d0
namespace f4m_140f027d0 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

struct TESRegionPointList;  // src: PDB 1.10.155

// One entry in the region's point-list chain. src: PDB 1.10.155
struct RegionPointEntry {
    TESRegionPointList* pointList;  // +0x00
    RegionPointEntry* next;         // +0x08
};

// TESRegion  src: PDB 1.10.155
struct TESRegion {
    bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }

    char pad0[0x10];
    uint32_t flags;  // +0x10
    char pad14[0x14];
    RegionPointEntry* pointLists;  // +0x28
};

// TESRegionPointList::IsInsideRegion  src: PDB 1.10.155
extern "C" bool FUN_1402982e0(TESRegionPointList* pointList, const void* testPoint);

// The array of regions to test. src: PDB 1.10.155
struct RegionArray {
    TESRegion** data;  // +0x00
    char pad08[8];     // +0x08
    uint32_t size;     // +0x10
};

// BSTArrayConstIterator<TESRegion*>  src: PDB 1.10.155
struct RegionIterator {
    TESRegion* operator*() const { return *p; }
    void operator++() { ++p; }
    bool operator!=(const RegionIterator& other) const { return p != other.p; }

    TESRegion** p;
};

// `anonymous namespace'::RegionSetIntersectTester  src: PDB 1.10.155
struct RegionSetIntersectTester {
    const void* testPoint;  // +0x00
    bool bInsideARegion;    // +0x08
};

// BSTArray<TESRegion*,BSTArrayHeapAllocator>::ForEach<RegionSetIntersectTester>  // src: PC_PDB_2019 0x140f027d0
BSContainer::ForEachResult FUN_140f027d0(RegionArray* array, RegionSetIntersectTester* functor)
{
    RegionIterator it;
    TESRegion** end;
    if (array->size == 0)
        it.p = nullptr;
    else
        it.p = array->data;
    if (array->size == 0)
        end = nullptr;
    else
        end = array->data + array->size;
    if (it.p != end)
    {
        BSContainer::ForEachResult result;
        do
        {
            if (!(*it)->IsDeleted())
            {
                RegionPointEntry* entry = (*it)->pointLists;
                if (!functor->bInsideARegion)
                {
                    do
                    {
                        if (entry == nullptr)
                            break;
                        if (entry->next == nullptr && entry->pointList == nullptr)
                            break;
                        functor->bInsideARegion = FUN_1402982e0(entry->pointList, functor->testPoint);
                        entry = entry->next;
                    } while (!functor->bInsideARegion);
                }
            }
            result = (functor->bInsideARegion == false) ? BSContainer::kContinue : BSContainer::kStop;
            if (result != BSContainer::kContinue)
                break;
            ++it;
        } while (it.p != end);
        return result;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140f027d0

// @f4 0x140f02a40
namespace f4m_140f02a40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PlayerRegionState;

void FUN_140f01a00(PlayerRegionState* object);  // PlayerRegionState's destructor

// src: RTTI (slot 0 of PlayerRegionState's vtable, .?AVPlayerRegionState@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerRegionState* object, unsigned int flags)
{
    FUN_140f01a00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f02a40

// @f4 0x140f02aa0
namespace f4m_140f02aa0 {
// vftable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

struct TESRegion;  // src: PDB 1.10.155

// BSTArray<TESRegion*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct RegionArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A manually built allocator functor: vftable pointer followed by the owning array.  // src: PDB 1.10.155
struct AllocatorFunctorStorage {
    const unsigned char* vftable;
    RegionArray* allocator;
};

// BSTArray<TESRegion*, BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t FUN_140f02aa0(RegionArray* pArray, TESRegion* const* pValue)
{
    AllocatorFunctorStorage functor;
    functor.vftable = DAT_142c4a948;
    functor.allocator = pArray;

    uint32_t index = pArray->base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
        pArray->allocator.capacity, sizeof(TESRegion*));

    if (index != 0xFFFFFFFFu) {
        TESRegion** dest = reinterpret_cast<TESRegion**>(
            reinterpret_cast<char*>(pArray->allocator.data) + index * sizeof(TESRegion*));
        if (dest != nullptr) {
            *dest = *pValue;
        }
    }
    return index;
}
}   // namespace f4m_140f02aa0

// @f4 0x140f02b00
namespace f4m_140f02b00 {
struct TESRegion;  // TESRegion

// BSTArray<TESRegion*, BSTArrayHeapAllocator>
struct TESRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESRegionPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESRegion*));
}
}   // namespace f4m_140f02b00

// @f4 0x140f02ba0
namespace f4m_140f02ba0 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140f02ba0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_140f02ba0(PointerArray_140f02ba0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140f02ba0

// @f4 0x140f02c80
namespace f4m_140f02c80 {
extern const int8_t DAT_143797758[]; // a per-kind table (52 entries)

// Reasoned: the table entry for a kind, or -1 out of range.
int32_t FUN_140f02c80(int32_t kind)
{
    if ((uint32_t)kind <= 0x33)
        return DAT_143797758[kind];
    return -1;
}
}   // namespace f4m_140f02c80

// @f4 0x140f02ca0
namespace f4m_140f02ca0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140f02ca0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140f02ca0

// @f4 0x140f02cc0
namespace f4m_140f02cc0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140f02cc0(void **item);
};

bool HolderStub::FUN_140f02cc0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f02cc0

// @f4 0x140f02d00
namespace f4m_140f02d00 {
struct Pair140f02d00 { int value; };

Pair140f02d00* FUN_140f02d00(Pair140f02d00* self, Pair140f02d00* other)
{
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f02d00

// @f4 0x140f02d10
namespace f4m_140f02d10 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f02d10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f02d10

// @f4 0x140f02d60
namespace f4m_140f02d60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f02d60(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f02d60

// @f4 0x140f02db0
namespace f4m_140f02db0 {
// src: RTTI
class IMovementControllerNPCFunctor
{
public:
    IMovementControllerNPCFunctor() {}
    virtual ~IMovementControllerNPCFunctor();

    void FUN_140f02db0();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IMovementControllerNPCFunctor::FUN_140f02db0()
{
    this->IMovementControllerNPCFunctor::IMovementControllerNPCFunctor();
}
}   // namespace f4m_140f02db0

// @f4 0x140f02dd0
namespace f4m_140f02dd0 {
struct Entry_140f02dd0
{
    uint32_t id;
    float value;
};

struct Buffer_140f02dd0
{
    Entry_140f02dd0 entries[64];
};

struct ID_140f02dd0
{
    uint32_t value;
    ID_140f02dd0(uint32_t v) : value(v) {}
    ID_140f02dd0(const ID_140f02dd0& o) : value(o.value) {}
};

extern uint32_t DAT_145ac8e80;      // active buffer
extern uint32_t DAT_145ac8e88[];    // entry count per buffer
extern Buffer_140f02dd0 DAT_145ac8ef0[];

uint32_t FUN_140f02dd0(uint32_t* out, uint32_t maxCount, float threshold, bool (*filter)(const ID_140f02dd0&))
{
    uint32_t buffer = DAT_145ac8e80;
    Entry_140f02dd0* entry = DAT_145ac8ef0[buffer].entries;
    uint32_t n = maxCount;
    uint32_t count = DAT_145ac8e88[buffer];
    if (count < n)
        n = count;
    uint32_t found = 0;
    while (n != 0)
    {
        --n;
        if (!(entry->value < threshold)) break;
        if (!filter || filter(ID_140f02dd0(entry->id)))
        {
            uint32_t i = found++;
            out[i] = entry->id;
        }
        ++entry;
    }
    return found;
}
}   // namespace f4m_140f02dd0

// @f4 0x140f02e70
namespace f4m_140f02e70 {
extern "C" __declspec(dllimport) void *__stdcall
CreateSemaphoreA(void *, long, long, const char *);
extern "C" __declspec(dllimport) int __stdcall
QueryPerformanceFrequency(__int64 *);
extern __int64 DAT_145ad27c8;
extern float DAT_14372bc40;
struct ProcessLists;
extern ProcessLists *DAT_1458cee98;
struct MemoryContext {
  volatile unsigned category;
};
extern __declspec(thread) MemoryContext DAT_146a8c9c0;
struct PositionPlayerEvent;
template <class T> struct BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual unsigned ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits {
  typedef T Value;
};
template <class Traits>
struct BSTSingletonSDMBase
    : Traits,
      BSTSingletonSDMOpStaticBuffer<typename Traits::Value> {};
template <class T>
struct BSTSingletonSDM
    : BSTSingletonSDMBase<BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T>>> {
  BSTSingletonSDM() { DAT_1458cee98 = static_cast<T *>(this); }
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();
template <class T> struct ProcessArray {
  BSTArrayHeapAllocator block;
  BSTArrayBase count;
  ProcessArray() {
    FUN_141b10fd0(&block);
    FUN_141b10d00(&count);
  }
};
struct ActorHandle {
  unsigned value;
  ActorHandle() : value(0) {}
};
struct TempEffect;
struct SyncQueueObj;
template <class T> struct ProcessList {
  T value;
  void *next;
  ProcessList() : value(), next(0) {}
};
struct ProcessLock {
  volatile BSSpinLock state;
  ProcessLock() {
    state.owningThread = 0;
    state.lockCount = 0;
  }
};
struct BSSemaphore {
  void *handle;
  BSSemaphore(long start, long max) {
    handle = CreateSemaphoreA(0, start, max, 0);
  }
};
struct ProcessLists : BSTEventSink<PositionPlayerEvent>,
                      BSTSingletonSDM<ProcessLists> {
  virtual ~ProcessLists();
  virtual unsigned ProcessEvent(const PositionPlayerEvent &,
                                BSTEventSource<PositionPlayerEvent> *);
  ProcessLists();
  BSSemaphore movementSemaphore;
  float crimeUpdateTimer, removeExcessDeadTimer;
  int numberHighActors, numberFullyEnabledHighActors, crimeNumber;
  ActorHandle statDetect;
  bool runDetection, showDetectionStats, processHigh, processLow;
  bool processMHigh, processMLow, processSchedules, showSubtitle,
      updatingLowList;
  float secondsPassedNoProcess;
  ProcessArray<ActorHandle> high, low, middleHigh, middleLow;
  ProcessArray<ActorHandle> *allProcess[4];
  void *globalCrimes[7];
  ProcessArray<TempEffect *> globalEffects;
  ProcessLock globalLock;
  ProcessArray<TempEffect *> magicEffects;
  ProcessLock magicLock;
  ProcessArray<TempEffect *> interfaceEffects;
  ProcessLock interfaceLock;
  ProcessList<void *> muzzleFlashes;
  ProcessArray<ActorHandle> tempShouldMoves;
  ProcessList<ActorHandle> aliveActors, idleChatterActors, randomDialogueActors;
  ProcessArray<ActorHandle> initPackageLocations;
  ProcessLock packageLock;
  ProcessArray<ActorHandle> initAnimPositions;
  ProcessArray<SyncQueueObj *> syncPositions;
  float playerActionCommentTimer, playerKnockObjectCommentTimer;
  unsigned currentLowActor, currentMiddleHighActor, currentMiddleLowActor;
  bool runSchedules, runMovement, runAnimations, updateActorsInPlayerCell;
};
ProcessLists::ProcessLists()
    : movementSemaphore(0, 40), crimeUpdateTimer(0), numberHighActors(0),
      numberFullyEnabledHighActors(0), crimeNumber(0), runDetection(true),
      showDetectionStats(false), processHigh(true), processLow(true),
      processMHigh(true), processMLow(true), processSchedules(true),
      showSubtitle(false), updatingLowList(false), secondsPassedNoProcess(0),
      globalLock(), magicLock(), interfaceLock(), packageLock(),
      playerActionCommentTimer(0), playerKnockObjectCommentTimer(0),
      currentLowActor(0), currentMiddleHighActor(0), currentMiddleLowActor(0),
      runSchedules(true), runMovement(true), runAnimations(true),
      updateActorsInPlayerCell(false) {
  memset(globalCrimes, 0, sizeof(globalCrimes));
  removeExcessDeadTimer = DAT_14372bc40;
  allProcess[0] = &high;
  allProcess[1] = &middleHigh;
  allProcess[2] = &middleLow;
  allProcess[3] = &low;
  QueryPerformanceFrequency(&DAT_145ad27c8);
  unsigned previous = DAT_146a8c9c0.category;
  DAT_146a8c9c0.category = previous;
}
}   // namespace f4m_140f02e70
