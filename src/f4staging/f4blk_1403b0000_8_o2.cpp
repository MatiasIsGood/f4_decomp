// src/f4staging/f4blk_1403b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x1403b81d0
namespace f4m_1403b81d0 {
struct Part;
void FUN_1407d7a70(Part* part);

// An object with an optional part at +0x88.  src: reasoned name
struct Owner {
    char unknown000[0x88];
    Part* part;

    void FUN_1403b81d0();
};

// Hands the part on when there is one.
void Owner::FUN_1403b81d0()
{
    if (part)
        FUN_1407d7a70(part);
}
}   // namespace f4m_1403b81d0

// @f4 0x1403b81f0
namespace f4m_1403b81f0 {
// The part's byte setting at +0x214.  src: reasoned name
struct Part {
    char unknown000[0x214];
    bool setting;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct Owner {
    char unknown000[0xd0];
    Part* part;

    void FUN_1403b81f0(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_1403b81f0(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_1403b81f0

// @f4 0x1403b8210
namespace f4m_1403b8210 {
// src: PC_PDB_2019 0x1403b8210
// TESObjectCELL::AddObstaclesAndDoors

struct NavMeshObstacleManager {};

extern "C" void FUN_1407571c0(NavMeshObstacleManager* manager, void* reference);
extern "C" void FUN_1407575b0(NavMeshObstacleManager* manager, void* reference);

extern NavMeshObstacleManager* DAT_1458d0af8;

struct ExtraList {
    void** vtable;
    volatile long refCount;  // +8
};

class Ref_1403b8210 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual bool IsObstacleCandidate();  // slot 34 at vtable+0x110

    unsigned char reserved[0x20];        // up to +0x28
    volatile long refCount;              // +0x28
    unsigned char reserved2[0xb0];       // up to +0xe0
    unsigned char* linkedRef;            // +0xe0
    ExtraList* extras;                   // +0xe4? -> use +0x20 separately
};

struct RefArray {
    Ref_1403b8210** data;   // +0x70 from this
    unsigned char reserved[8];
    unsigned int count;     // +0x80 from this
};

struct CellStub {
    unsigned char reserved[0x70];
    RefArray refs;                 // +0x70
    unsigned char reserved2[0x38]; // up to +0xc0
    volatile long owner;           // +0xc0
    volatile long lockCount;       // +0xc4
};

extern "C" void FUN_1403c4720(void* self);
extern "C" int FUN_1401439b0(const void* reference);

void FUN_1403b8210(void* selfRaw)
{
    CellStub* self = reinterpret_cast<CellStub*>(selfRaw);
    FUN_1403c4720(selfRaw);

    int count = static_cast<int>(self->refs.count);
    for (int i = count - 1; i >= 0; --i) {
        Ref_1403b8210* ref = self->refs.data[i];
        if (!ref)
            continue;
        _InterlockedIncrement(&ref->refCount);
        if (ref->IsObstacleCandidate())
            FUN_1407571c0(DAT_1458d0af8, ref);

        if (ref->linkedRef[0x1a] == 0x20) {
            int state = FUN_1401439b0(ref);
            if (state == 1) {
                if (!(ref->linkedRef[0x130] & 0x10))
                    FUN_1407571c0(DAT_1458d0af8, ref);
            } else {
                FUN_1407575b0(DAT_1458d0af8, ref);
            }
        }

        ExtraList* extras = reinterpret_cast<ExtraList*>(reinterpret_cast<unsigned char*>(ref) + 0x20);
        if ((_InterlockedDecrement(&extras->refCount) & 0x3ff) == 0) {
            void (**vtable)(ExtraList*) = reinterpret_cast<void (**)(ExtraList*)>(extras->vtable);
            vtable[1](extras);
        }
    }

    long lockValue = self->lockCount;
    if (lockValue - 1 == 0) {
        self->owner = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&self->lockCount, 0, lockValue);
    } else {
        _InterlockedDecrement(&self->lockCount);
    }
}
}   // namespace f4m_1403b8210

// @f4 0x1403b85e0
namespace f4m_1403b85e0 {
uint64_t FUN_140f03a20(uint64_t, uint64_t, uint32_t, uint32_t);

extern uint64_t DAT_1458cf080;
extern uint64_t DAT_1458cee98;

uint64_t FUN_1403b85e0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = DAT_1458cf080;
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x100d);
        if (!(value2 != 0)) {
            const uint64_t value3 = DAT_1458cee98;
            return FUN_140f03a20(value3, arg1, static_cast<uint32_t>(static_cast<uint8_t>(arg2)), static_cast<uint32_t>(static_cast<uint8_t>(arg3)));
        }
        return value1;
    }
    return value1;
}
}   // namespace f4m_1403b85e0

// @f4 0x1403b8620
namespace f4m_1403b8620 {
struct UpdateManager;
struct UpdateQueue;
struct QueueLock
{
    volatile uint32_t owner;
    volatile long depth;
};

extern UpdateManager* DAT_1458cee98;

void FUN_1403c4720(UpdateQueue* queue);
void FUN_140f03ba0(UpdateManager* manager, UpdateQueue* queue);

inline void ReleaseQueueLock(QueueLock* lock)
{
    const long depth = lock->depth;
    if (depth - 1 == 0)
    {
        lock->owner = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&lock->depth, 0, depth);
    }
    else
    {
        _InterlockedDecrement(&lock->depth);
    }
}

void FUN_1403b8620(UpdateQueue* queue)
{
    FUN_1403c4720(queue);
    FUN_140f03ba0(DAT_1458cee98, queue);
    ReleaseQueueLock(reinterpret_cast<QueueLock*>(
        reinterpret_cast<unsigned char*>(queue) + 0xc0));
}
}   // namespace f4m_1403b8620

// @f4 0x1403b8800
namespace f4m_1403b8800 {
struct Actor;
struct ReferenceCount;

typedef void (*ActorMethod)(Actor* actor);
typedef void (*HandleMethod)(ReferenceCount* handle);

struct ReferenceCount
{
    const HandleMethod* methods;
    volatile long count;
};

struct Position
{
    float x;
    float y;
    float z;
};

struct Actor
{
    const ActorMethod* methods;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formState;
    ReferenceCount handle;
    uint8_t referenceComponents[0xa0];
    Position position;

    void Refresh()
    {
        methods[189](this);
    }
};

struct ActorPtr
{
    Actor* object;

    Actor* Get() const
    {
        return object;
    }
};

struct ActorArray
{
    ActorPtr* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    const ActorPtr& At(size_t index) const
    {
        return entries[index];
    }
};

struct ReentrantLock
{
    volatile long owner;
    volatile long depth;

    void Release()
    {
        const long previous = depth;
        const long remaining = previous - 1;
        if (remaining == 0)
        {
            owner = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

struct ReferenceTracker
{
    uint8_t eventSource[0x70];
    ActorArray actors;
    uint8_t trackingState[0x38];
    ReentrantLock lock;
};

extern Actor* DAT_1459d6fd0;

void FUN_1403c4720(ReferenceTracker* tracker);
void FUN_1403c10f0(const Position* position, ReferenceTracker* tracker);

void FUN_1403b8800(ReferenceTracker* tracker)
{
    FUN_1403c4720(tracker);
    for (int64_t index = static_cast<int32_t>(tracker->actors.count - 1); index >= 0; --index)
    {
        const ActorPtr& pointer = tracker->actors.At(static_cast<size_t>(index));
        Actor* actor = pointer.Get();
        if (actor)
        {
            _InterlockedIncrement(&actor->handle.count);
            if (actor != DAT_1459d6fd0)
            {
                actor->Refresh();
                FUN_1403c10f0(&actor->position, tracker);
            }
            ReferenceCount& handle = actor->handle;
            const long count = _InterlockedExchangeAdd(&handle.count, -1) - 1;
            if ((count & 0x3ff) == 0)
                handle.methods[1](&handle);
        }
    }
    tracker->lock.Release();
}
}   // namespace f4m_1403b8800

// @f4 0x1403b8b50
namespace f4m_1403b8b50 {
extern __declspec(thread) volatile int DAT_146a8c9c0;

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiAVObject;

class TESObjectCELL
{
public:
    NiAVObject* AddLocationMarker(NiPoint3 const& arLocation, char const* apName, NiColorA const* apColor);
};

// src: PC_PDB_2019 0x1403b8b50
NiAVObject* TESObjectCELL::AddLocationMarker(NiPoint3 const& arLocation, char const* apName, NiColorA const* apColor)
{
    DAT_146a8c9c0 = DAT_146a8c9c0;
    return nullptr;
}
}   // namespace f4m_1403b8b50

// @f4 0x1403b8b80
namespace f4m_1403b8b80 {
extern __declspec(thread) volatile int DAT_146a8c9c0;
void TouchThreadMemoryContext_1403b8b80() { DAT_146a8c9c0 = DAT_146a8c9c0; }
}   // namespace f4m_1403b8b80

// @f4 0x1403b8d40
namespace f4m_1403b8d40 {
struct Water_1403b8d40 {
    virtual void unk00(uint32_t flags);
    long iRefCount;
};

struct WaterPtr_1403b8d40 {
    Water_1403b8d40* pPtr;
};

struct AlwaysMatch_1403b8d40 {
};

struct WaterSet_1403b8d40 {
    char pad[0x20];
    void* pEntries;
};

struct Cell_1403b8d40 {
    char pad[0x98];
    WaterSet_1403b8d40 WaterSet;
};

void FUN_141b10830(uint32_t*,uint64_t,uint32_t);
bool FUN_1403cdf00(WaterSet_1403b8d40*, void*, uint32_t, const WaterPtr_1403b8d40*, AlwaysMatch_1403b8d40*);

void FUN_1403b8d40(Cell_1403b8d40* cell, Water_1403b8d40& arWater)
{
    Water_1403b8d40* water = &arWater;
    WaterPtr_1403b8d40 spwater = { water };
    if (water) {
        _InterlockedIncrement(&water->iRefCount);
    }
    WaterSet_1403b8d40* set = &cell->WaterSet;
    uint32_t crc;
    FUN_141b10830(&crc, reinterpret_cast<uint64_t>(water), 0);
    AlwaysMatch_1403b8d40 functor;
    FUN_1403cdf00(set, set->pEntries, crc, &spwater, &functor);
    if (water && _InterlockedDecrement(&water->iRefCount) == 0) {
        water->unk00(1);
    }
}
}   // namespace f4m_1403b8d40

// @f4 0x1403b8dc0
namespace f4m_1403b8dc0 {
struct RefCounted_1403b8dc0
{
    virtual void Release(int flags) = 0;

    long refCount;              
};

struct Holder_1403b8dc0
{
    uint8_t unk00[0x88];
    RefCounted_1403b8dc0* object; 
};

void FUN_1403b8dc0(Holder_1403b8dc0* holder, RefCounted_1403b8dc0* object)
{
    RefCounted_1403b8dc0* previous = holder->object;
    if (object != previous)
    {
        if (object != 0)
            _InterlockedIncrement(&object->refCount);

        holder->object = object;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}
}   // namespace f4m_1403b8dc0

// @f4 0x1403b8e00
namespace f4m_1403b8e00 {
void *FUN_1403b8e00(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x88);
}
}   // namespace f4m_1403b8e00

// @f4 0x1403b8e10
namespace f4m_1403b8e10 {
struct ToggleableEntry;
void FUN_1407d7a00(ToggleableEntry* entry, bool enabled);

struct TableSlot
{
    ToggleableEntry* entry;
    TableSlot* next;
};

struct TableIterator
{
    TableSlot* current;
    TableSlot* end;

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < end)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < end && !current->next);
    }
};

struct EntryTable
{
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    TableSlot* chainEnd;
    void* allocator;
    TableSlot* slots;

    TableIterator Begin() const
    {
        TableIterator iterator = { 0, 0 };
        if (slots)
        {
            iterator.current = slots;
            iterator.end = slots + capacity;
            iterator.SkipEmpty();
        }
        return iterator;
    }

    TableSlot* End() const
    {
        return slots ? slots + capacity : 0;
    }
};

struct EntryGroup
{
    uint8_t baseState[0x88];
    ToggleableEntry* primary;
    void* owner;
    EntryTable entries;

    void FUN_1403b8e10(bool enabled);
};

void EntryGroup::FUN_1403b8e10(bool enabled)
{
    if (primary)
        FUN_1407d7a00(primary, enabled);

    TableIterator iterator = entries.Begin();
    TableSlot* end = entries.End();
    for (; iterator.current != end; iterator.Advance())
        FUN_1407d7a00(iterator.current->entry, enabled);
}
}   // namespace f4m_1403b8e10

// @f4 0x1403b8ee0
namespace f4m_1403b8ee0 {
extern "C" void FUN_1407d7a70(void* self);
extern "C" void FUN_1403db9b0(void* self, void* other);

struct Cls_1403b8ee0 {
    uint8_t unk00[0x88];
    void* unk88;
    uint8_t unk90[0xc];
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint8_t unka8[0x10];
    void* unkb8;
};

struct RefCounted_1403b8ee0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_1403b8ee0(Cls_1403b8ee0* self)
{
    void* p = self->unk88;
    if (p != nullptr) {
        FUN_1407d7a70(p);
        void* q = self->unk88;
        if (q != nullptr) {
            self->unk88 = nullptr;
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1403b8ee0*>(q)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(q);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(q, 1);
            }
        }
    }

    void* rbx = self->unkb8;
    if (rbx != nullptr) {
        uint32_t edi = self->unk9c;
        if (edi != 0) {
            do {
                --edi;
                if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) != nullptr) {
                    FUN_1403db9b0(rbx, rbx);
                    void* rcx = *reinterpret_cast<void**>(rbx);
                    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
                    if (rcx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1403b8ee0*>(rcx)->refCount) == 0) {
                            void** vtbl = *reinterpret_cast<void***>(rcx);
                            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
                        }
                    }
                }
                rbx = reinterpret_cast<uint8_t*>(rbx) + 0x10;
            } while (edi != 0);
        }
    } else {
        self->unk9c = 0;
    }

    uint32_t eax = self->unk9c;
    self->unka0 = eax;
    self->unka4 = eax;
}
}   // namespace f4m_1403b8ee0

// @f4 0x1403b8fb0
namespace f4m_1403b8fb0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class NiNode;
class NiAVObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode() const;
  virtual NiNode *IsNode();
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  char objectNet[0x18];
  NiNode *m_pkParent;
  char transforms[0xd8];
  struct Flags {
    uint64_t flags;
    void Clear(uint64_t bits) { flags &= ~bits; }
  } m_uFlags;
  bool TestFlag(unsigned index) const { return (m_uFlags.flags >> index) & 1; }
};
class NiNode : public NiAVObject {
public:
  struct Methods {
    void *beforeDetach[61];
    void (*DetachChild)(NiNode *, NiAVObject *);
  };
  void DetachChild(NiAVObject *child) {
    (*reinterpret_cast<const Methods *const *>(this))->DetachChild(this, child);
  }
};
class BSFadeNode : public NiNode {
public:
  char fadeProperties[0x90];
  float fCurrentFade, fCurrentDecalFade, fBoundRadius, fTimeSinceUpdate;
  int iFrameCounter;
  float fPreviousMaxA;
};
class BSReadWriteLock {
public:
  void LockForWrite();
  void UnlockWrite();
};
class BSAutoWriteLock {
public:
  BSReadWriteLock *pLock;
  BSAutoWriteLock(BSReadWriteLock &lock) : pLock(&lock) { lock.LockForWrite(); }
  ~BSAutoWriteLock() {
    if (pLock)
      pLock->UnlockWrite();
  }
};
class BaseExtraList {
public:
  bool RemoveExtra(unsigned char);
  char list[0x18];
};
struct ExtraDataList {
  unsigned long long refs;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  bool RemoveExtra(unsigned char type) {
    BSAutoWriteLock guard(ExtraRWLock);
    return ExtraData.RemoveExtra(type);
  }
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  struct Methods {
    void *beforeSet3D[136];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
  };
  void Set3D(NiAVObject *node, bool queue) {
    (*reinterpret_cast<const Methods *const *>(this))->Set3D(this, node, queue);
  }
  char referenceState[0xc0];
  void *pLoadedData;
  void *pInventoryList;
  ExtraDataList *spExtraList;
};
extern TESObjectREFR *DAT_1459d6fd0;
extern NiAVObject *FUN_140405e50(const TESObjectREFR *);
class IOManager;
extern IOManager *DAT_145fff088;
class QueuedFile {
public:
  virtual ~QueuedFile();
  char taskState[0x28];
  long refs;
};
extern void FUN_141ca3420(IOManager *, QueuedFile *, void *);
extern void *FUN_140365c10(void *, void *);
struct LOADED_CELL_DATA {
  char geometryData[0x188];
  void *hCombinedGeometry;
  QueuedFile *spCombinedGeometryTask;
  char activatingAndWaterRefs[0x28];
  NiNode *spCell3D;
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
class TESObjectCELL : public TESForm {
public:
  void ClearPortalGraph();
  void ClearReference3D() throw();
  char cellData[0x50];
  BSTArray<TESObjectREFR *> ReferencesA;
  char waterState[0x38];
  BSSpinLock kSpinLock;
  class TESWorldSpace *pWorldSpace;
  LOADED_CELL_DATA *pLoadedData;
};

extern void FUN_1403c4720(TESObjectCELL *);

// src: PC_PDB_2019 0x1403b8fb0
void TESObjectCELL::ClearReference3D() throw() {
  MemoryContext context(100);
  FUN_1403c4720(this);
  if (pLoadedData) {
    FUN_140365c10(&pLoadedData->hCombinedGeometry, 0);
    if (pLoadedData->spCombinedGeometryTask) {
      FUN_141ca3420(DAT_145fff088, pLoadedData->spCombinedGeometryTask, 0);
      QueuedFile *task = pLoadedData->spCombinedGeometryTask;
      if (task) {
        pLoadedData->spCombinedGeometryTask = 0;
        if (!_InterlockedDecrement(&task->refs))
          delete task;
      }
    }
  }
  ClearPortalGraph();
  if (pLoadedData && pLoadedData->spCell3D) {
    NiNode *root = pLoadedData->spCell3D;
    if (root->m_pkParent)
      root->m_pkParent->DetachChild(root);
    root = pLoadedData->spCell3D;
    if (root) {
      pLoadedData->spCell3D = 0;
      root->DecRefCount();
    }
  }
  for (int i = ReferencesA.size - 1; i >= 0; --i) {
    TESObjectREFR *ref = ReferencesA[i];
    if (ref) {
      ref->IncRefCount();
      if (ref->pLoadedData) {
        ref->spExtraList->RemoveExtra(0xba);
      }
      if (ref != DAT_1459d6fd0) {
        NiAVObject *node = FUN_140405e50(ref);
        if (node && node->TestFlag(14)) {
          BSFadeNode *fade = node->IsFadeNode();
          if (fade) {
            fade->fCurrentFade = 0;
            fade->fCurrentDecalFade = 0;
            fade->fPreviousMaxA = 1;
            fade->m_uFlags.Clear(uint64_t(1) << 37);
          }
        }
        ref->Set3D(0, true);
      }
      ref->DecRefCount();
    }
  }
  kSpinLock.Unlock();
}
}   // namespace f4m_1403b8fb0
