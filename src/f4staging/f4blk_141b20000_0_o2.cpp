// src/f4staging/f4blk_141b20000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <cstdint>

// @f4 0x141b20130
namespace f4m_141b20130 {
struct TaggedRBNode_141b20130 {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    uintptr_t parentAndColor;
    TaggedRBNode_141b20130* left;
    TaggedRBNode_141b20130* right;

    TaggedRBNode_141b20130* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b20130*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b20130* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

static inline void RotateInner(TaggedRBNode_141b20130*& root, TaggedRBNode_141b20130* node) {
    TaggedRBNode_141b20130* y = node->left;
    TaggedRBNode_141b20130* p = node->GetParent();
    TaggedRBNode_141b20130* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(TaggedRBNode_141b20130*& root, TaggedRBNode_141b20130* node) {
    TaggedRBNode_141b20130* y = node->right;
    TaggedRBNode_141b20130* p = node->GetParent();
    TaggedRBNode_141b20130* yr = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, right case)
bool FixupTaggedRBInsertRight_141b20130(TaggedRBNode_141b20130*& root, TaggedRBNode_141b20130*& x, TaggedRBNode_141b20130*& xParent, TaggedRBNode_141b20130* grandParent) {
    TaggedRBNode_141b20130* uncle = grandParent->left;
    if (uncle != 0 && uncle->IsRed()) {
        xParent->parentAndColor |= 1;
        uncle->parentAndColor |= 1;
        xParent = grandParent->GetParent();
        if (xParent == 0) {
            return true;
        }
        x = grandParent;
        grandParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        return (xParent->parentAndColor & 1) ? true : false;
    } else {
        if (x == xParent->left) {
            RotateInner(root, xParent);
            TaggedRBNode_141b20130* tmp = xParent;
            xParent = x;
            x = tmp;
        }
        xParent->parentAndColor |= 1;
        grandParent->SetBlackMasked(false);
        RotateOuter(root, grandParent);
        return true;
    }
}
}   // namespace f4m_141b20130

// @f4 0x141b20510
namespace f4m_141b20510 {
struct BSInputEnableManager;
extern BSInputEnableManager *DAT_1458d0780;
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
extern bool FUN_141b10d50(BSTArrayBase *,
                          BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> &,
                          unsigned, unsigned);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct Heap;
extern Heap DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(Heap *, unsigned *);
extern void *FUN_141b0efd0(Heap *, size_t, unsigned, bool);
extern void FUN_141b0f2e0(Heap *, void *, bool);
extern void FUN_141b21d70(BSInputEnableManager *, unsigned);
struct BSInputEnableLayer {
  unsigned id;
  long references;
  explicit BSInputEnableLayer(unsigned n) : id(n), references(0) {}
  void release() {
    long remaining = _InterlockedDecrement(&references);
    if (remaining == 1)
      FUN_141b21d70(DAT_1458d0780, id);
    else if (!remaining) {
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
      FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
  }
};
struct LayerHandle {
  BSInputEnableLayer *layer;
  LayerHandle() : layer(0) {}
  void set(BSInputEnableLayer *p) {
    BSInputEnableLayer *old = layer;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->references);
      layer = p;
      if (old)
        old->release();
    }
  }
};

struct InputLock {
  volatile BSSpinLock lock;
  InputLock() {
    lock.owningThread = 0;
    lock.lockCount = 0;
  }
};
template <class T> struct InputArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase elements;
  InputArray() {
    FUN_141b10fd0(&storage);
    FUN_141b10d00(&elements);
  }
  explicit InputArray(unsigned count) {
    FUN_141b10fd0(&storage);
    FUN_141b10d00(&elements);
    elements.size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
    if (FUN_141b10d50(&elements, allocator, count, sizeof(T))) {
      T *dst = static_cast<T *>(storage.data);
      for (unsigned i = 0; i < count; ++i)
        new (dst + i) T();
      elements.size = count;
    }
  }
};
template <class Event> struct InputEventSource {
  InputLock lock;
  InputArray<void *> sinks, pendingRegisters, pendingUnregisters;
  bool notifying;
  InputEventSource() : notifying(false) {}
};
struct LayerFlags {
  unsigned userEvents, otherEvents;
  LayerFlags() : userEvents(0), otherEvents(0) {}
  LayerFlags(unsigned u, unsigned o) : userEvents(u), otherEvents(o) {}
};
struct SingletonTraits {};
struct SingletonStorage {};
struct InputSingleton : SingletonTraits, SingletonStorage {
  InputSingleton();
};
struct InputNames;
extern void FUN_141b24310(InputNames *, unsigned, unsigned);
struct InputNames : InputArray<const char *> {
  explicit InputNames(bool debug) {
    unsigned n = debug ? 100 : 0;
    FUN_141b24310(this, n, n);
  }
};
struct BSInputEnableManager
    : InputSingleton,
      InputEventSource<struct UserEventEnabledEvent>,
      InputEventSource<struct OtherEventEnabledEvent>,
      InputEventSource<struct InputEnableLayerDestroyedEvent> {
  InputLock cacheLock;
  LayerFlags cached, forced;
  InputLock layerLock;
  InputArray<LayerFlags> layers;
  InputArray<LayerHandle> wrappers;
  InputNames names;
  bool saving;
  BSInputEnableManager(bool debugNames);
};
inline InputSingleton::InputSingleton() {
  DAT_1458d0780 = static_cast<BSInputEnableManager *>(this);
}
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = value;
  }
  void restore() { DAT_146a8c9c0 = previous; }
};
// src: modding community, input enable manager layout
BSInputEnableManager::BSInputEnableManager(bool debugNames)
    : cached(~0u, ~0u), forced(0, 0), layers(100), wrappers(100),
      names(debugNames), saving(false) {
  MemoryContext context(86);
  for (unsigned i = 0; i < 100; ++i) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void *memory =
        FUN_141b0efd0(&DAT_1438cc980, sizeof(BSInputEnableLayer), 0, false);
    BSInputEnableLayer *layer = new (memory) BSInputEnableLayer(i);
    static_cast<LayerHandle *>(wrappers.storage.data)[i].set(layer);
  }
  context.restore();
}
}   // namespace f4m_141b20510

// @f4 0x141b20980
namespace f4m_141b20980 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b25910(void* member, void* arg);

struct Target_141b20980 {
	char pad[0x60];
	char member[1];

	void FUN_141b20980(void* arg);
};

void Target_141b20980::FUN_141b20980(void* arg)
{
	uint32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x56;
	FUN_141b25910(member, arg);
	DAT_146a8c9c0 = saved;
}
}   // namespace f4m_141b20980

// @f4 0x141b209d0
namespace f4m_141b209d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141b209d0
{
    explicit ScopedMemoryContext_141b209d0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141b209d0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Part_141b209d0
{
    void FUN_141b24e10(void* a) throw();
};

struct Owner_141b209d0
{
    char pad00[0xb8];
    Part_141b209d0 part;            // 0xb8

    void FUN_141b209d0(void* a);
};

void Owner_141b209d0::FUN_141b209d0(void* a)
{
    ScopedMemoryContext_141b209d0 scope(0x56);
    part.FUN_141b24e10(a);
}
}   // namespace f4m_141b209d0

// @f4 0x141b20a20
namespace f4m_141b20a20 {
// Thread-local dword at slot 0x9c0; the container updated below hangs off this + 0xb8.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b25770(void* array, void* item);

// Updates the container while the thread-local slot holds a fixed marker value.
void FUN_141b20a20(char* self, void* item)
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x56;
    FUN_141b25770(self + 0xb8, item);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_141b20a20

// @f4 0x141b20a70
namespace f4m_141b20a70 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern __declspec(thread) int DAT_146a8c9c0;
extern unsigned char DAT_142e0b660[];
void FUN_141b22180(void*, void*, void*);

void FUN_141b20a70(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    void* tmp2;
    int value = DAT_146a8c9c0;
    tmp2 = &apArg3;
    (&tmp.m0)[0] = DAT_142e0b660;
    (&tmp.m8)[0] = &tmp2;
    DAT_146a8c9c0 = 0x56;
    FUN_141b22180(apArg1, apArg2, &tmp);
    DAT_146a8c9c0 = value;
}
}   // namespace f4m_141b20a70

// @f4 0x141b20ae0
namespace f4m_141b20ae0 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint8_t flag);

struct LockedEntry_141b20ae0
{
    uint32_t unk00;     
    uint32_t lockCount; 
};

struct ContainerWithLock_141b20ae0
{
    uint8_t unk000[0x128];       
    BSSpinLock lock;             
    uint8_t unk130[0x18];        
    LockedEntry_141b20ae0** entries; 
    uint8_t unk150[0x08];        
    uint32_t entryCount;         
};

bool FUN_141b20ae0(ContainerWithLock_141b20ae0* container, uint32_t index)
{
    BSSpinLock* lock = &container->lock;
    bool result = false;

    FUN_1400244d0(lock, 0);

    if (index < container->entryCount)
    {
        LockedEntry_141b20ae0* entry = container->entries[index];
        result = entry->lockCount > 1;
    }

    if (lock != 0)
    {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return result;
}
}   // namespace f4m_141b20ae0

// @f4 0x141b20b70
namespace f4m_141b20b70 {
// src: PC_PDB_2019 0x141b20b70

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct BSInputEnableLayer {
    uint32_t unk00;
    uint32_t refCount;
};

extern "C" void FUN_1400b3fa0(BSInputEnableLayer* a_layer);

struct LayerPtr {
    BSInputEnableLayer* ptr;
    void Reset() {
        if (ptr) {
            BSInputEnableLayer* old = ptr;
            ptr = nullptr;
            FUN_1400b3fa0(old);
        }
    }
    LayerPtr& operator=(const LayerPtr& a_rhs) {
        if (a_rhs.ptr != ptr) {
            BSInputEnableLayer* old = ptr;
            BSInputEnableLayer* rhs = a_rhs.ptr;
            if (rhs) {
                _InterlockedIncrement(reinterpret_cast<long*>(&rhs->refCount));
            }
            ptr = rhs;
            FUN_1400b3fa0(old);
        }
        return *this;
    }
};

struct LayerArray {
    LayerPtr* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

struct BSInputEnableManager {
    uint64_t unk00[0x128 / 8];
    BSSpinLock m_lock;
    uint64_t unk130[(0x148 - 0x130) / 8];
    LayerArray layers;

    bool GetLayer(uint32_t a_idx, LayerPtr& a_out);
};

bool BSInputEnableManager::GetLayer(uint32_t a_idx, LayerPtr& a_out) {
    a_out.Reset();
    LockGuard guard(&m_lock);
    if (a_idx < layers.size && layers.data[a_idx].ptr->refCount > 1) {
        a_out = layers.data[a_idx];
    }
    return a_out.ptr != nullptr;
}
}   // namespace f4m_141b20b70

// @f4 0x141b20c40
namespace f4m_141b20c40 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141b20c40
{
    explicit ScopedMemoryContext_141b20c40(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141b20c40() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Object_141b20c40;
void FUN_1400b3fa0(Object_141b20c40* object) throw();      // release

struct Handle_141b20c40
{
    Object_141b20c40* object;
};

struct Manager_141b20c40;

// Search state handed to the lookup.
struct Request_141b20c40
{
    const uint32_t* key;
    Manager_141b20c40* manager;
    Handle_141b20c40* result;
};

void FUN_141b23440(Manager_141b20c40* manager, Request_141b20c40* request, void* arg) throw();

struct Manager_141b20c40
{
    bool FUN_141b20c40(uint32_t key, Handle_141b20c40* result);
};

bool Manager_141b20c40::FUN_141b20c40(uint32_t key, Handle_141b20c40* result)
{
    ScopedMemoryContext_141b20c40 scope(0x56);
    if (Object_141b20c40* old = result->object)
    {
        result->object = 0;
        FUN_1400b3fa0(old);
    }
    Request_141b20c40 request = { &key, this, result };
    FUN_141b23440(this, &request, 0);
    return result->object != 0;
}
}   // namespace f4m_141b20c40

// @f4 0x141b20ce0
namespace f4m_141b20ce0 {
void FUN_1400244d0(BSSpinLock* lock, int unk);

struct FlagOwner_141b20ce0
{
    uint8_t unk000[0x110];
    BSSpinLock lock;
    uint8_t unk118[0x120 - 0x118 - 0x8 + 0x8];
};

bool FUN_141b20ce0(FlagOwner_141b20ce0* owner, uint32_t flags)
{
    BSSpinLock* lock = &owner->lock;
    FUN_1400244d0(lock, 0);

    bool result = (*(uint32_t*)((uint8_t*)owner + 0x120) & flags) != 0;
    if (!result)
    {
        uint32_t mask = *(uint32_t*)((uint8_t*)owner + 0x118);
        result = (mask & flags) == flags;
    }

    if (lock != nullptr)
    {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return result;
}
}   // namespace f4m_141b20ce0

// @f4 0x141b20d70
namespace f4m_141b20d70 {
struct FUN_141b20d70_Object {
    char unknown0[0x110];
    BSSpinLock lock;
    uint32_t unknown118;
    uint32_t allMask;
    uint32_t unknown120;
    uint32_t anyMask;
};

void FUN_1400244d0(BSSpinLock* lock, int spins);

// Tests the flags against the object's masks while holding its lock: true when any is set in the any-mask or all are set in the all-mask.
bool FUN_141b20d70(FUN_141b20d70_Object* object, uint32_t flags)
{
    BSSpinLock* lock = &object->lock;
    FUN_1400244d0(lock, 0);
    bool result = (object->anyMask & flags) != 0;
    if (!result) {
        result = (object->allMask & flags) == flags;
    }
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_141b20d70

// @f4 0x141b20e00
namespace f4m_141b20e00 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_141b20e00
{
    explicit BSAutoLock_141b20e00(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141b20e00() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Object_141b20e00
{
    void FUN_141b20e00(uint32_t mask, bool set) throw();

    char pad00[0x110];
    BSSpinLock lock;            // 0x110
    char pad118[8];
    uint32_t flags;             // 0x120
};

void Object_141b20e00::FUN_141b20e00(uint32_t mask, bool set) throw()
{
    BSAutoLock_141b20e00 guard(&lock);
    if (set)
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_141b20e00

// @f4 0x141b20e80
namespace f4m_141b20e80 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_141b20e80 {
    uint8_t unk00[0x110];
    BSSpinLock lock;
    uint8_t unk118[0xc];
    uint32_t flags124;
};

void FUN_141b20e80(Obj_141b20e80* self, uint32_t mask, bool set) {
    LockGuard guard(&self->lock);
    if (set) {
        self->flags124 |= mask;
    } else {
        self->flags124 &= ~mask;
    }
}
}   // namespace f4m_141b20e80

// @f4 0x141b20f00
namespace f4m_141b20f00 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_141b20f00 {
    uint8_t unk00[0x110];
    BSSpinLock lock;
    uint8_t unk118[0x8];
    uint64_t val120;
};

void FUN_141b20f00(Obj_141b20f00* self) {
    LockGuard guard(&self->lock);
    self->val120 = 0;
}
}   // namespace f4m_141b20f00

// @f4 0x141b20f60
namespace f4m_141b20f60 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_141b20f60
{
    explicit BSAutoLock_141b20f60(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141b20f60() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class Object_141b20f60
{
public:
    void FUN_141b20f60() throw();

    char pad00[0x128];
    BSSpinLock lock;                // 0x128
    char pad130[0x178 - 0x130];
    bool flag;                      // 0x178
};

void Object_141b20f60::FUN_141b20f60() throw()
{
    BSAutoLock_141b20f60 guard(&lock);
    flag = true;
}
}   // namespace f4m_141b20f60

// @f4 0x141b20fc0
namespace f4m_141b20fc0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_141b20fc0 {
    uint8_t unk00[0x128];
    BSSpinLock lock;
    uint8_t unk130[0x48];
    uint8_t flag178;
};

void FUN_141b20fc0(Obj_141b20fc0* self) {
    LockGuard guard(&self->lock);
    self->flag178 = 0;
}
}   // namespace f4m_141b20fc0
