// src/f4staging/f4blk_140a00000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>

// @f4 0x140a0d040
namespace f4m_140a0d040 {
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
};

template<unsigned N> class BSTSmallArrayHeapAllocator {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heap;
        unsigned char buffer[N];
    };
public:
    void* GetBuffer() { return local ? buffer : heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    T* data() { return static_cast<T*>(this->GetBuffer()); }
    void DestructItems(unsigned start, unsigned count) {
        T* item = data() + start;
        for (unsigned i = 0; i < count; ++i, ++item)
            item->~T();
    }
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

template<>
// src: PC_PDB_2019 0x140a0d040
void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        if (data()) {
            DestructItems(0, size);
            size = 0;
        }
    } else {
        DestructItems(aiIndex, aiHowMany);
        unsigned moveCount = size - aiIndex - aiHowMany;
        MoveItems(data(), aiIndex, aiIndex + aiHowMany, moveCount, sizeof(PlayerActiveEffectData));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140a0d040

// @f4 0x140a0d170
namespace f4m_140a0d170 {
class ActiveEffect;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer { T* ptr; };
class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    void FUN_140a0d040(unsigned, unsigned);
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> > EffectArray;
typedef BSTArrayIterator<PlayerActiveEffectData> EffectIterator;

template<>
// src: PC_PDB_2019 0x140a0d170
EffectIterator EffectArray::RemoveAt(EffectIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    FUN_140a0d040(index, 1);
    return EffectIterator(*this, index);
}
}   // namespace f4m_140a0d170

// @f4 0x140a0d200
namespace f4m_140a0d200 {
void FUN_140a0d200(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a0d200

// @f4 0x140a0d260
namespace f4m_140a0d260 {
class ActiveEffect;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer { T* ptr; };
class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    void FUN_140a0d2f0(unsigned, unsigned);
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> > EffectArray;
typedef BSTArrayIterator<PlayerActiveEffectData> EffectIterator;

template<>
// src: PC_PDB_2019 0x140a0d260
EffectIterator EffectArray::RemoveFast(EffectIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    FUN_140a0d2f0(index, 1);
    return EffectIterator(*this, index);
}
}   // namespace f4m_140a0d260

// @f4 0x140a0d2f0
namespace f4m_140a0d2f0 {
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    long refCount;
    unsigned DecRefCount() {
        return _InterlockedDecrement(&refCount);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && object->DecRefCount() == 0)
            delete object;
    }
};
class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};

typedef BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> > EffectArray;
template<>
// src: PC_PDB_2019 0x140a0d2f0
void EffectArray::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    unsigned remaining = size - aiIndex - aiHowMany;
    unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    PlayerActiveEffectData* item = static_cast<PlayerActiveEffectData*>(GetData()) + aiIndex;
    if (aiHowMany) {
        size_t count = aiHowMany;
        do {
            item->~PlayerActiveEffectData();
            ++item;
        } while (--count);
    }
    const unsigned source = size - moved;
    MoveItems(GetData(), aiIndex, source, moved, sizeof(PlayerActiveEffectData));
    size -= aiHowMany;
}
}   // namespace f4m_140a0d2f0

// @f4 0x140a0d3e0
namespace f4m_140a0d3e0 {
struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons& operator=(const PlayerActiveEffectIcons& rhs) {
        if (this != &rhs)
            memcpy_s(this, sizeof(*this), &rhs, sizeof(*this));
        return *this;
    }
    bool operator==(const PlayerActiveEffectIcons& rhs) const { return memcmp(this, &rhs, sizeof(*this)) == 0; }
    uint64_t uiIcons0, uiIcons1, uiIcons2, uiIcons3;
};
template <class T>
class BSTOptional {
public:
    bool operator==(const T& arValue) const { return bHasValue && value == arValue; }
    void SetValue(const T& arValue) {
        if (bHasValue)
            value = arValue;
        else {
            memcpy_s(&value, sizeof(T), &arValue, sizeof(T));
            bHasValue = true;
        }
    }
    bool SetValueIfDifferent(const T& arValue);
    T value;          // 00
    bool bHasValue;   // 20
};

// src: PC_PDB_2019 0x140a0d3e0
template <>
bool BSTOptional<PlayerActiveEffectIcons>::SetValueIfDifferent(const PlayerActiveEffectIcons& arValue) {
    bool bDifferent = !(*this == arValue);
    if (bDifferent)
        SetValue(arValue);
    return bDifferent;
}
}   // namespace f4m_140a0d3e0

// @f4 0x140a0d480
namespace f4m_140a0d480 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0x30.
struct LockedValueOwner30 {
    void* vtable;          // 00
    char value[0x28];      // 08
    BSSpinLock lock;       // 30
};

bool FUN_140a0d3e0(void* value, const void* newValue) throw();  // stores the value; whether it changed
void FUN_140a0c450(LockedValueOwner30* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool FUN_140a0d480(LockedValueOwner30* owner, const void* newValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = FUN_140a0d3e0(owner->value, newValue);
    if (changed) {
        FUN_140a0c450(owner);
    }
    return changed;
}
}   // namespace f4m_140a0d480

// @f4 0x140a0d510
namespace f4m_140a0d510 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a0d200(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a0d510(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a0d510(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a0d200(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a0d510

// @f4 0x140a0d6b0
namespace f4m_140a0d6b0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a09930(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a0d6b0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a0d6b0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a09930(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a0d6b0

// @f4 0x140a0d990
namespace f4m_140a0d990 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a0d990(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0d990

// @f4 0x140a0d9e0
namespace f4m_140a0d9e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a0d9e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a0d9e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a0d9e0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140a0d9e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a0d9e0(void* context, Entry140a0d9e0** item)
{
    EntryManager140a0d9e0* manager = DAT_1458cd0a0;
    Entry140a0d9e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a0d9e0

// @f4 0x140a0dcf0
namespace f4m_140a0dcf0 {
class ProvidedObject;

void* FUN_140a0da30(ProvidedObject* object);  // works on the provided object

// src: reasoned name. An object whose virtual at slot 0xe (+0x70) provides another object.
class ProviderObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual ProvidedObject* Provide();  // slot 0xe

    void* FUN_140a0dcf0();
};

// Forwards the provided object.
void* ProviderObject::FUN_140a0dcf0()
{
    return FUN_140a0da30(Provide());
}
}   // namespace f4m_140a0dcf0

// @f4 0x140a0dd10
namespace f4m_140a0dd10 {
typedef uint64_t (*Callback0R)(void);
typedef void (*Callback1V)(uint64_t);
extern void FUN_1412be320(uint64_t);
extern uint64_t FUN_141b41fe0(uint64_t);
extern uint64_t FUN_141b42170(uint64_t);
extern void FUN_14210d600(uint64_t, uint64_t);

void FUN_140a0dd10(int64_t *argument1)
{
  char value1;
  int value2;
  uint64_t value3;

  value1 = (char)(((Callback0R)(*(uint64_t *)(*argument1 + 0x78)))());
  if ((value1 != '\0') && (value2 = (int)FUN_141b42170((uint64_t)(argument1 + 0x7c)), value2 != 0)) {
    value3 = FUN_141b41fe0((uint64_t)(argument1 + 0x7c));
    FUN_1412be320((uint64_t)(value3));
  }
  if ((char)argument1[0x80] == '\0') {
    FUN_14210d600((uint64_t)(argument1 + 0x66), (uint64_t)("Start"));
  }
                     ((Callback1V)(*(uint64_t *)(*argument1 + 0x60)))((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140a0dd10

// @f4 0x140a0dd90
namespace f4m_140a0dd90 {
struct Object_140a0dd90
{
    void FUN_140a0dd90();

    uint8_t unk00[0x400];
    uint8_t value; // 0x400
};

// Sets the field at 0x400 to 1.
void Object_140a0dd90::FUN_140a0dd90()
{
    value = 1;
}
}   // namespace f4m_140a0dd90

// @f4 0x140a0dda0
namespace f4m_140a0dda0 {
// src: REASONED sets the field to the observed constant.
void SetByteAt400To0(uint8_t* fields) {
    fields[1024] = 0x0;
}
}   // namespace f4m_140a0dda0

// @f4 0x140a0ddb0
namespace f4m_140a0ddb0 {
class DispatchInterface140a0ddb0_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_141b42170(uint64_t);
uint64_t FUN_141b41fe0(uint64_t);
uint64_t FUN_1412be320(uint64_t);

uint64_t FUN_140a0ddb0(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140a0ddb0_c*>(arg1)->Invoke();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = FUN_141b42170(arg1 + 0x3f0);
    if (static_cast<uint32_t>(callResult2) == 0) {
        return callResult2;
    }
    const uint64_t callResult3 = FUN_141b41fe0(arg1 + 0x3f0);
    return FUN_1412be320(callResult3);
}
}   // namespace f4m_140a0ddb0

// @f4 0x140a0de00
namespace f4m_140a0de00 {
int FUN_141b42170(void* name);
const char* FUN_141b41fe0(void* name);
void FUN_1412be320(const char* name);

class Object_140a0de00
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual bool IsEnabled();

    void FUN_140a0de00();

    char pad08[0x3E8 - 0x8];
    char name[8];               // 0x3E8
};

void Object_140a0de00::FUN_140a0de00()
{
    if (IsEnabled() && FUN_141b42170(name))
        FUN_1412be320(FUN_141b41fe0(name));
}
}   // namespace f4m_140a0de00

// @f4 0x140a0de50
namespace f4m_140a0de50 {
// Same code as 0x140024db0 (matched). Original name unknown.
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};

void FUN_140a0de50(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s13();
    return;
}
}   // namespace f4m_140a0de50

// @f4 0x140a0de60
namespace f4m_140a0de60 {
extern const void* DAT_145a60c28;
extern const void* DAT_145a60c30;
extern const void* DAT_145a60c38;
struct FormLike { char unk00[0x14]; unsigned int m_id; };
class HUDDataBase { public: void* vtbl; char unk08[0x10]; const void* MessageType; int eClassType; char unk24[0x1c]; unsigned int m_value; };
class HUDMeter
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void SetFlag(bool b);
    virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d();
    virtual FormLike* GetForm();
protected:
    virtual bool ProcessHUDMessage(const HUDDataBase& d);
public:
    char unk08[0x318];
    float m_pct;
};
class HUDActorValueMeterBase : public HUDMeter
{
protected:
    void BeginFlashingMeterBar();
    virtual bool ProcessHUDMessage(const HUDDataBase& d);
};
// src: PC_PDB_2019 0x140a0de60
bool HUDActorValueMeterBase::ProcessHUDMessage(const HUDDataBase& d)
{
    bool r = HUDMeter::ProcessHUDMessage(d);
    if (!r && d.eClassType == 1)
    {
        FormLike* f = GetForm();
        unsigned int val = d.m_value;
        if (val == f->m_id || d.MessageType == DAT_145a60c28 || d.MessageType == DAT_145a60c30)
        {
            if (d.MessageType == DAT_145a60c28)
            {
                m_pct = (float)(unsigned long long)val;
            }
            else if (d.MessageType == DAT_145a60c38)
            {
                BeginFlashingMeterBar();
                r = true;
            }
            else if (d.MessageType == DAT_145a60c30)
            {
                SetFlag(true);
                r = false;
            }
        }
    }
    return r;
}
}   // namespace f4m_140a0de60

// @f4 0x140a0df40
namespace f4m_140a0df40 {
// src: reasoned name. An object with a void* field at +0x3f8.
struct FieldHolder_ptr_3f8 {
    char unk00[0x3f8];
    void* field;  // 3f8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140a0df40(const FieldHolder_ptr_3f8* holder)
{
    return holder->field;
}
}   // namespace f4m_140a0df40

// @f4 0x140a0df50
namespace f4m_140a0df50 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void FUN_140a0df50(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s7();
    return;
}
}   // namespace f4m_140a0df50

// @f4 0x140a0df60
namespace f4m_140a0df60 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_140a0df60(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_140a0df60(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140a0df60

// @f4 0x140a0df70
namespace f4m_140a0df70 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a0df70(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0df70

// @f4 0x140a0dff0
namespace f4m_140a0dff0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a0dff0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0dff0
