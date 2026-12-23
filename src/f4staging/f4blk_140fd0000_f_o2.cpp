// src/f4staging/f4blk_140fd0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "Setting.h"

// @f4 0x140fdf040
namespace f4m_140fdf040 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140fdf040(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140fdf040(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140fdf040

// @f4 0x140fdf0f0
namespace f4m_140fdf0f0 {
// A collision query result handle; -1 means "no query".  // src: CommonLibF4
struct bhkCollisionQueryResultHandle
{
    unsigned __int64 data;  // 0x00
};

// An object held by a refcounted pointer: vtable, refcount at 0x08.  // src: CommonLibF4
class NiRefCounted
{
public:
    virtual void Unk00();       // 0x00
    virtual void DeleteThis();  // 0x08, frees the object once the last reference is gone

    long refCount;              // 0x08
};

// BSTArray<T, Allocator>: the allocator's block, then the element count.  // src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);
};

namespace Projectile
{
    // One impact recorded by a projectile.  // src: CommonLibF4
    struct ImpactData
    {
        float location[3];                               // 0x00
        float normal[3];                                 // 0x0C
        bhkCollisionQueryResultHandle impactDecalQuery;  // 0x18
        unsigned int collidee;                           // 0x20
        NiRefCounted* collisionObject;                   // 0x28
        void* materialType;                              // 0x30
        int damageLimb;                                  // 0x38
        int collisionLayer;                              // 0x3C
        NiRefCounted* closestBone;                       // 0x40
        int resultOverride;                              // 0x48
        float decalSize;                                 // 0x4C
        unsigned int collisionShapeKey;                  // 0x50
        short targetWorldObjectCount;                    // 0x54
        short targetWorldObjectIndex;                    // 0x56
        bool processed;                                  // 0x58
        bool spellCast;                                  // 0x59
        bool effectSpawned;                              // 0x5A
        bool backface;                                   // 0x5B
    };
}

// What Projectile::ImpactData releases when it is destroyed, seen from its collision query handle:
// the handle itself, then the two refcounted pointers. One element is 0x60 bytes.
// src: CommonLibF4
struct ImpactDataRelease
{
    bhkCollisionQueryResultHandle impactDecalQuery;  // ImpactData + 0x18
    unsigned int collidee;                           // ImpactData + 0x20
    unsigned int pad0C;                              // ImpactData + 0x24
    NiRefCounted* collisionObject;                   // ImpactData + 0x28
    unsigned __int64 pad18[2];                        // ImpactData + 0x30
    NiRefCounted* closestBone;                       // ImpactData + 0x40
    unsigned __int64 pad30[6];                        // ImpactData + 0x48
};

// BSTArrayHeapAllocator::Allocate  // src: PC_PDB_2019
extern "C" bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, unsigned int count, unsigned int itemSize);

// BSTArrayHeapAllocator::Reallocate  // src: PC_PDB_2019
extern "C" bool FUN_141b11070(BSTArrayHeapAllocator* allocator, unsigned int minCount, unsigned int frontCount,
                              unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);

// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::ConstructDefaultItems  // src: PC_PDB_2019
extern "C" void FUN_140fddc50(BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>* array,
                              unsigned int startIndex, unsigned int count);

// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::DestructItems  // src: PC_PDB_2019
extern "C" void FUN_140fa3f60(BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>* array,
                              unsigned int startIndex, unsigned int count);

// bhkCollisionQuery::CancelQuery  // src: PC_PDB_2019
extern "C" void FUN_141dbcde0(bhkCollisionQueryResultHandle* handle);

// src: PC_PDB_2019 0x140fdf0f0
template <>
bool BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    BSTArray* array = this;
    bool result = true;

    if (aiNewSize == 0)
    {
        if (array->data != nullptr)
        {
            unsigned int existingSize = array->size;
            if (existingSize != 0)
            {
                ImpactDataRelease* release = reinterpret_cast<ImpactDataRelease*>(
                    &static_cast<Projectile::ImpactData*>(array->data)->impactDecalQuery);
                __int64 remaining = existingSize;
                do
                {
                    if (release->impactDecalQuery.data != 0xFFFFFFFFFFFFFFFFui64)
                        FUN_141dbcde0(&release->impactDecalQuery);

                    NiRefCounted* closestBone = release->closestBone;
                    if (closestBone != nullptr)
                    {
                        long newRefCount = _InterlockedDecrement(&closestBone->refCount);
                        if (newRefCount == 0)
                            closestBone->DeleteThis();
                    }

                    NiRefCounted* collisionObject = release->collisionObject;
                    if (collisionObject != nullptr)
                    {
                        long newRefCount = _InterlockedDecrement(&collisionObject->refCount);
                        if (newRefCount == 0)
                            collisionObject->DeleteThis();
                    }

                    ++release;
                    --remaining;
                } while (remaining != 0);
            }
            array->size = 0;
        }
    }
    else
    {
        unsigned int current = array->size;
        if (aiNewSize == current)
        {
            result = true;
        }
        else
        {
            unsigned int capacity = array->capacity;
            if (aiNewSize > capacity)
            {
                bool allocated;
                if (capacity == 0)
                    allocated = FUN_141b10ff0(array, aiNewSize, capacity + 0x60);
                else
                    allocated = FUN_141b11070(array, aiNewSize, current, 0, 0, 0x60);
                result = allocated;
                if (!allocated)
                    goto done;

                current = array->size;
                FUN_140fddc50(array, current, aiNewSize - current);
            }
            else if (aiNewSize < current)
            {
                FUN_140fa3f60(array, aiNewSize, current - aiNewSize);
            }
            else
            {
                FUN_140fddc50(array, current, aiNewSize - current);
            }
        }
    }

    array->size = aiNewSize;
done:
    return result;
}
}   // namespace f4m_140fdf0f0

// @f4 0x140fdf230
namespace f4m_140fdf230 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140fded50(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140fdf230(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_140fded50(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140fdf230

// @f4 0x140fdf3d0
namespace f4m_140fdf3d0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140fdedb0(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140fdf3d0(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_140fdedb0(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140fdf3d0

// @f4 0x140fdf760
namespace f4m_140fdf760 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fdf760(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fdf760

// @f4 0x140fdf7b0
namespace f4m_140fdf7b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fdf7b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fdf7b0

// @f4 0x140fdf8a0
namespace f4m_140fdf8a0 {
struct RefObj_fdf8a0 {
    void* vtbl;
    long refCount;
};

template <class T>
struct NiPointer {
    T* m_pObject;

    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        T* p = rhs.m_pObject;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        m_pObject = p;
    }
};

extern "C" void FUN_140fbde80(void* dst, const void* src);

struct SubObj20 {
    uint8_t unk00[0xE0];
    SubObj20(const SubObj20& rhs) {
        FUN_140fbde80(this, &rhs);
    }
};

class VATSCommand {
public:
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    NiPointer<RefObj_fdf8a0> unk10;
    uint64_t unk18;
    SubObj20 unk20;
    uint64_t unk100;
    uint32_t unk108;
    uint32_t unk10C;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11C;
    uint8_t unk120;
    uint8_t b0 : 1;
    uint8_t b1 : 1;
    uint8_t b2 : 1;
    uint8_t b3 : 1;
    uint8_t b4 : 1;
    uint8_t b5 : 1;
    uint8_t b6 : 1;
    uint8_t b7 : 1;
    uint8_t c0 : 1;
    uint8_t c1 : 1;
    uint8_t c2 : 1;
    uint8_t c3 : 1;
    uint8_t c4 : 1;
    uint8_t c5 : 1;

    VATSCommand(const VATSCommand& rhs);
};

VATSCommand::VATSCommand(const VATSCommand& rhs)
    : unk00(0)
    , unk04(rhs.unk04)
    , unk08(rhs.unk08)
    , unk0C(rhs.unk0C)
    , unk10(rhs.unk10)
    , unk20(rhs.unk20)
    , unk100(rhs.unk100)
    , unk108(rhs.unk108)
    , unk10C(rhs.unk10C)
    , unk110(rhs.unk110)
    , unk114(rhs.unk114)
    , unk118(rhs.unk118)
    , unk11C(rhs.unk11C)
    , unk120(rhs.unk120)
    , b0(rhs.b0)
    , b1(rhs.b1)
    , b2(rhs.b2)
    , b3(rhs.b3)
    , b4(rhs.b4)
    , b5(rhs.b5)
    , b6(rhs.b6)
    , b7(rhs.b7)
    , c0(rhs.c0)
    , c1(rhs.c1)
    , c2(rhs.c2)
    , c3(rhs.c3)
    , c4(rhs.c4)
    , c5(rhs.c5) {
}
}   // namespace f4m_140fdf8a0

// @f4 0x140fdfa90
namespace f4m_140fdfa90 {
extern "C" void FUN_140fbdef0(void* self);

struct RefCounted_140fdfa90 {
    void* vtable;
    long refCount;
};

struct Object_140fdfa90 {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_140fdfa90* unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" void FUN_140fdfa90(Object_140fdfa90* self)
{
    FUN_140fbdef0(reinterpret_cast<uint8_t*>(self) + 0x20);
    RefCounted_140fdfa90* ref = self->unk10;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vtable = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(RefCounted_140fdfa90*)>(vtable[1])(ref);
        }
    }
}
}   // namespace f4m_140fdfa90

// @f4 0x140fdfb40
namespace f4m_140fdfb40 {
class VATS;
extern VATS *DAT_1458e2a30;
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits {
  typedef T Value;
};
template <class Traits>
struct BSTSingletonSDMBase : Traits, BSTSingletonSDMOpStaticBuffer<typename Traits::Value> {};
template <class T, class Buffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Buffer> > {
  BSTSingletonSDM() { DAT_1458e2a30 = static_cast<T *>(this); }
};
template <class T> struct BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual unsigned ProcessEvent(const T &aEvent, BSTEventSource<T> *apSource) = 0;
};
class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESHitEvent;
struct TESDeathEvent;
class Projectile;
class TESIdleForm;
class BSLight;
class TESObjectREFR;
class Actor;
class VATSCameraContext;
extern VATSCameraContext DAT_145ad7050;

class MemoryManager {
public:
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
};
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class VATSCommand {
public:
  VATSCommand() throw();
  static void *operator new(unsigned __int64 aSize) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Allocate(aSize, 0, false);
  }
  long uiRefCount;
  char commandData[0x130 - 4];
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer(T *apPointer) throw() : pPointer(apPointer) {
    if (pPointer)
      _InterlockedIncrement(&pPointer->uiRefCount);
  }
  T *pPointer;
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : pObject(0) {}
  T *pObject;
};

extern void FUN_141b10fd0(BSTArrayHeapAllocator *self) throw();
extern void FUN_141b10d00(BSTArrayBase *self) throw();
template <class T> class BSTArray {
public:
  BSTArray() throw() {
    FUN_141b10fd0(&block);
    FUN_141b10d00(&count);
  }
  BSTArrayHeapAllocator block;
  BSTArrayBase count;
};

struct SpinLockMember {
  volatile BSSpinLock lock;
  SpinLockMember() {
    lock.owningThread = 0;
    lock.lockCount = 0;
  }
};

namespace SettingHandlerMap {
void InstallSettingHandler(Setting *pSetting, void (*apFn)(const Setting &)) throw();
}
extern SettingT<INISettingCollection> bVATSCriticalDeathPlayback;
extern void FUN_140fe8680(const Setting &arSetting);

class VATS : public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer<VATS> >,
             public BSTEventSink<WeaponFiredEvent>,
             public BSTEventSink<ProjectileBeginUpdateEvent>,
             public BSTEventSink<TESHitEvent>,
             public BSTEventSink<TESDeathEvent> {
public:
  enum VATS_MODE_ENUM { VATS_MODE_NONE = 0 };
  VATS();
  virtual ~VATS();
  virtual unsigned ProcessEvent(const WeaponFiredEvent &aEvent, BSTEventSource<WeaponFiredEvent> *apSource);
  virtual unsigned ProcessEvent(const ProjectileBeginUpdateEvent &aEvent,
                                BSTEventSource<ProjectileBeginUpdateEvent> *apSource);
  virtual unsigned ProcessEvent(const TESHitEvent &aEvent, BSTEventSource<TESHitEvent> *apSource);
  virtual unsigned ProcessEvent(const TESDeathEvent &aEvent, BSTEventSource<TESDeathEvent> *apSource);

  BSTArray<BSTSmartPointer<VATSCommand> > CommandsA;
  VATS_MODE_ENUM eMode;
  VATSCameraContext &rCameraContext;
  float fCastingAfterKillDelay;
  NiPointer<Projectile> spFirstProjectile;
  NiPointer<Projectile> spLastProjectile;
  float fFakeShotCounter;
  TESIdleForm *pMeleeAttack;
  NiPointer<BSLight> spVATSLight;
  int iKillCount;
  float fMagicTimeSlowdown;
  float fPlayerMagicTimeSlowdown;
  NiPointer<TESObjectREFR> spVATSTarget;
  NiPointer<Actor> spVATSAttacker;
  NiPointer<Actor> spStranger;
  NiPointer<Projectile> spPredictionProjectile;
  BSTSmartPointer<VATSCommand> spReloadCommand;
  BSTSmartPointer<VATSCommand> spSightedCommand;
  float fVATSPlaybackTimer;
  float fVATSCommandTimer;
  bool bProjectileNearTarget;
  bool bApplyCritical;
  bool bFirstAttackExecuted;
  bool bFirstAttackFired;
  bool bReadyForShutdown;
  bool bWantsStranger;
  SpinLockMember kSpinLock;
};

// src: PC_PDB_2019 0x140fdfb40
VATS::VATS()
    : eMode(VATS_MODE_NONE), rCameraContext(DAT_145ad7050), fCastingAfterKillDelay(0), fFakeShotCounter(0),
      pMeleeAttack(0), iKillCount(0), fMagicTimeSlowdown(0), fPlayerMagicTimeSlowdown(0),
      spReloadCommand(new VATSCommand), spSightedCommand(new VATSCommand), fVATSPlaybackTimer(0),
      fVATSCommandTimer(0), bProjectileNearTarget(false), bApplyCritical(false), bFirstAttackExecuted(false),
      bFirstAttackFired(false), bReadyForShutdown(false), bWantsStranger(false) {
  SettingHandlerMap::InstallSettingHandler(&bVATSCriticalDeathPlayback, FUN_140fe8680);
}
}   // namespace f4m_140fdfb40

// @f4 0x140fdfd00
namespace f4m_140fdfd00 {
extern "C" {
extern const unsigned char DAT_142cfa948[];
extern const unsigned char DAT_142d11070[];
extern const unsigned char DAT_142d58b28[];
extern const unsigned char DAT_142d58b40[];
extern const unsigned char DAT_142d58b58[];
extern const unsigned char DAT_142d58b70[];
extern const unsigned char DAT_142d58b88[];
extern const unsigned char DAT_142d58ba0[];
extern unsigned char DAT_1437b3160[];
extern unsigned __int64 DAT_1458e2a30;

void FUN_1402bfcd0(void* p);
void FUN_140fe3de0(void* self);
void FUN_140febbd0(void* ctx);
void FUN_140febcb0(void* array, unsigned int start, unsigned int count);
void FUN_141b10fc0(void* p);
void FUN_141b111f0(void* p);
void FUN_141b11250(void* p);
void FUN_141c91d60(void* setting, void* callback);
void FUN_140fe8680();
}

struct HandleSubObject {
    void* vtable;            // +0
    volatile long refCount;  // +8
};

struct RefCountedObject {
    void* vtable;            // +0
    volatile long refCount;  // +8
};

struct VATSObject {
    void* weaponFiredVtable;          // 0x00
    void* projectileBeginVtable;      // 0x08
    void* hitVtable;                  // 0x10
    void* deathVtable;                // 0x18
    char pad20[8];                    // 0x20
    void* commandsData;               // 0x28
    unsigned int commandsCapacity;    // 0x30
    char pad34[4];                    // 0x34
    unsigned int commandsSize;        // 0x38
    char pad3c[0x0c];                 // 0x3c
    void* cameraContext;              // 0x48
    char pad50[8];                    // 0x50
    void* firstProjectile;            // 0x58
    void* lastProjectile;             // 0x60
    char pad68[0x10];                 // 0x68
    void* vatsLight;                  // 0x78
    char pad80[0x10];                 // 0x80
    void* vatsTarget;                 // 0x90
    void* vatsAttacker;               // 0x98
    void* stranger;                   // 0xa0
    void* predictionProjectile;       // 0xa8
    void* reloadCommand;              // 0xb0
    void* sightedCommand;             // 0xb8
};

// src: PC_PDB_2019 0x140fdfd00 - real name VATS::~VATS
void FUN_140fdfd00(VATSObject* self)
{
    // Install this class's event-sink vtables.
    self->weaponFiredVtable = (void*)&DAT_142d58b58;
    self->projectileBeginVtable = (void*)&DAT_142d58b70;
    self->hitVtable = (void*)&DAT_142d58b88;
    self->deathVtable = (void*)&DAT_142d58ba0;

    FUN_141c91d60((void*)&DAT_1437b3160, (void*)&FUN_140fe8680);
    FUN_140fe3de0(self);
    FUN_140febbd0(self->cameraContext);

    FUN_1402bfcd0(self->sightedCommand);
    FUN_1402bfcd0(self->reloadCommand);

    // Release the prediction projectile.
    if (self->predictionProjectile != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->predictionProjectile + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the stranger.
    if (self->stranger != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->stranger + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the attacker.
    if (self->vatsAttacker != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->vatsAttacker + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the target.
    if (self->vatsTarget != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->vatsTarget + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the VATS light.
    if (self->vatsLight != nullptr)
    {
        RefCountedObject* light = (RefCountedObject*)self->vatsLight;
        uint32_t newRefCount = _InterlockedDecrement(&light->refCount);
        if (newRefCount == 0)
            ((void (**)(RefCountedObject*))light->vtable)[1](light);
    }

    // Release the last projectile.
    if (self->lastProjectile != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->lastProjectile + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the first projectile.
    if (self->firstProjectile != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->firstProjectile + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Destroy the command array.
    if (self->commandsData != nullptr)
    {
        FUN_140febcb0(&self->commandsData, 0, self->commandsSize);
        FUN_141b111f0(&self->commandsData);
        self->commandsSize = 0;
    }
    FUN_141b10fc0(&self->commandsSize);
    FUN_141b11250(&self->commandsData);

    // Restore the base event-sink vtables.
    self->deathVtable = (void*)&DAT_142d58b40;
    self->hitVtable = (void*)&DAT_142d11070;
    self->projectileBeginVtable = (void*)&DAT_142d58b28;
    self->weaponFiredVtable = (void*)&DAT_142cfa948;

    DAT_1458e2a30 = 0;
}
}   // namespace f4m_140fdfd00

// @f4 0x140fdfef0
namespace f4m_140fdfef0 {
extern void* DAT_145aa4388;
extern uint32_t DAT_1458e2998;

class Shared_140fdfef0
{
public:
    virtual void* Delete(uint32_t flags);
    long refCount;      // 0x08
};

struct Form_140fdfef0
{
    char pad00[0x2cf];
    char category;      // 0x2cf
};

struct Lookup_140fdfef0
{
    Form_140fdfef0* form;
    Shared_140fdfef0* ref;

    ~Lookup_140fdfef0() throw()
    {
        Shared_140fdfef0* r = ref;
        if (r && _InterlockedDecrement(&r->refCount) == 0)
            r->Delete(1);
    }
};

void FUN_140dffd00(void* table, Lookup_140fdfef0* out, uint32_t key) throw();
int MapCategoryToGroup(int category) throw();

struct Entry_140fdfef0
{
    char pad00[4];
    int group;              // 0x04
    uint32_t id;            // 0x08
    char pad0c[0x114];
    uint8_t flags120;       // 0x120
    uint8_t flags121;       // 0x121

    void FUN_140fdfef0(const uint32_t* id, int category);
};

void Entry_140fdfef0::FUN_140fdfef0(const uint32_t* idPtr, int category)
{
    Form_140fdfef0* form;
    {
        Lookup_140fdfef0 lookup;
        FUN_140dffd00(DAT_145aa4388, &lookup, DAT_1458e2998);
        form = lookup.form;
    }
    if (category == 12)
        category = MapCategoryToGroup(form ? form->category : 12);
    group = category;
    id = *idPtr;
    uint8_t* f = &flags121;
    *f &= 0xef;
    flags120 = 1;
}
}   // namespace f4m_140fdfef0
