// src/f4staging/f4blk_140b70000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140b7e050
namespace f4m_140b7e050 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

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

// src: reasoned name. An object keeping an optional 32-bit value at +8 (flag at +0xc) under its spin lock at
// +0x10.
struct LockedWordSource_10_c {
    char unk000[0x8];
    uint32_t value;  // 8
    bool present;  // C
    char unk00D[0x3];
    BSSpinLock lock;  // 10
};

void FUN_140b7d3e0(LockedWordSource_10_c* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, stores the value (constructing the optional when it
// was empty) and tells the sinks.
void FUN_140b7e050(LockedWordSource_10_c* source, const uint32_t* value)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *value;
    } else {
        source->value = *value;
        source->present = true;
    }
    FUN_140b7d3e0(source);
}
}   // namespace f4m_140b7e050

// @f4 0x140b7e0d0
namespace f4m_140b7e0d0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140ad2c10(void* array, uint32_t index, uint32_t count);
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

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140b7e0d0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140b7e0d0(BSTEventSink* sink) {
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
            FUN_140ad2c10(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b7e0d0

// @f4 0x140b7e270
namespace f4m_140b7e270 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140ab5ab0(void* array, uint32_t index, uint32_t count);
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

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140b7e270(BSTEventSink* sink);
};

void BSTEventSource::FUN_140b7e270(BSTEventSink* sink) {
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
            FUN_140ab5ab0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b7e270

// @f4 0x140b7e410
namespace f4m_140b7e410 {
class IMultiActivateUser;

// src: RTTI (slot 1 of IMultiActivateUser's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140b7e410(IMultiActivateUser* object)
{
}
}   // namespace f4m_140b7e410

// @f4 0x140b7e420
namespace f4m_140b7e420 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7e420 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b7e420(Owner_140b7e420* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7e420

// @f4 0x140b7e440
namespace f4m_140b7e440 {
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x78];
    uint32_t unknown088;
};

uint64_t* FUN_140b7e440(TaggedPointer* object, uint64_t* result)
{
    if (object->unknown088 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace f4m_140b7e440

// @f4 0x140b7e470
namespace f4m_140b7e470 {
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x78];
    uint32_t unknown088;
};

uint64_t* FUN_140b7e470(TaggedPointer* object, uint64_t* result)
{
    if (object->unknown088 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace f4m_140b7e470

// @f4 0x140b7e4a0
namespace f4m_140b7e4a0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7e4a0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b7e4a0(Owner_140b7e4a0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7e4a0

// @f4 0x140b7e4c0
namespace f4m_140b7e4c0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140b7e4c0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140b7e4c0

// @f4 0x140b7e4f0
namespace f4m_140b7e4f0 {
// Resolves an element pointer from a small-array handle: writes the address
// of the indexed 32-byte element to the output slot and returns that slot.
// src: reasoned name from the small-array layout and stride

struct Element
{
    unsigned long long field00;
    unsigned long long field08;
    unsigned long long field10;
    unsigned long long field18;
};

struct ElementArray
{
    BSTArrayBase base; // +0x00
    union
    {
        void* data;                // +0x08, external storage
        Element inlineData[4];     // +0x08, four inline elements
    };
    unsigned int index; // +0x88
};

Element** FUN_140b7e4f0(ElementArray* array, Element** out)
{
    if (array->index == 0)
    {
        *out = 0;
        return out;
    }

    Element* base;
    if (array->base.size & 0x80000000u)
        base = array->inlineData;
    else
        base = (Element*)array->data;

    *out = base + array->index;
    return out;
}
}   // namespace f4m_140b7e4f0

// @f4 0x140b7e540
namespace f4m_140b7e540 {
struct Cls_140b7e540 {
    uint32_t flags;
    uint8_t unk04[4];
    void* data;
    uint8_t unk10[0x78];
    uint32_t size;
};

extern "C" void** FUN_140b7e540(Cls_140b7e540* self, void** result)
{
    uint32_t count = self->size;
    if (count == 0) {
        *result = nullptr;
        return result;
    }
    void* base;
    if (self->flags & 0x80000000U) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = self->data;
    }
    *result = static_cast<uint8_t*>(base) + (static_cast<uint64_t>(count) << 5);
    return result;
}
}   // namespace f4m_140b7e540

// @f4 0x140b7e590
namespace f4m_140b7e590 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140b7e590(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140b7e590

// @f4 0x140b7e5c0
namespace f4m_140b7e5c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140b7e5c0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140b7e5c0

// @f4 0x140b7e5e0
namespace f4m_140b7e5e0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140b7e5e0(void **item);
};

bool HolderStub::FUN_140b7e5e0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140b7e5e0

// @f4 0x140b7e620
namespace f4m_140b7e620 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140b7e620(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140b7e620

// @f4 0x140b7e630
namespace f4m_140b7e630 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b7e630(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b7e630

// @f4 0x140b7e680
namespace f4m_140b7e680 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b7e680(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b7e680

// @f4 0x140b7ec60
namespace f4m_140b7ec60 {
struct PauseMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;

struct PauseMenu
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x1e8];
    unsigned char m200;
    uint8_t pad201[0x27];
    Object12* m228;
    Object11* m230;
    Object10* m238;
    Object9* m240;
    Object8* m248;
    Object7* m250;
    Object6* m258;
    unsigned char m260;
    unsigned char m261;
    unsigned char m262;
    unsigned char m263;
    unsigned char m264;
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18;
    uint8_t pad20[0x190];
    int m1b0;
};

struct Object3
{
    uint8_t pad0[0x220];
    Object4* m220;
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object5
{
    void* m0;
    volatile unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
};

struct Object6
{
    virtual void* vf0(int);
};

struct Object7
{
    virtual void* vf0(int);
};

struct Object8
{
    virtual void* vf0(int);
};

struct Object9
{
    virtual void* vf0(int);
};

struct Object10
{
    virtual void* vf0(int);
};

struct Object11
{
    virtual void* vf0(int);
};

struct Object12
{
    virtual void* vf0(int);
};

extern Object2* DAT_1467220e8;
extern int DAT_146541f9c;
extern unsigned char DAT_142d21298[];
extern unsigned char DAT_142d21368[];
extern void* DAT_1458ceb28;
extern void* DAT_1459da208;
extern void* DAT_1459da210;
extern void* DAT_145a5f890;

void* FUN_1401e8220(int, int);
void* FUN_1409e5ba0(void*);
void* FUN_140a50440();
void* FUN_140ae2030(void*);
void FUN_140bbbbe0(void*);
void* FUN_14124a850(void*, unsigned char);
void* FUN_14128b7e0(int);
void* FUN_1412bc0e0(void*);
void* FUN_141b25e20(void*);
void* FUN_141b28690(void*, int);
void* FUN_1420b9c80(void*, Object5*, void*);

void FUN_140b7ec60(PauseMenu* apThis)
{
    apThis->m0 = (void*)DAT_142d21298;
    apThis->m10 = (void*)DAT_142d21368;
    FUN_14128b7e0(0);
    FUN_1409e5ba0(DAT_145a5f890);
    if (apThis->m263 != 0)
    {
        FUN_1401e8220(0, apThis->m264);
    }
    if (apThis->m262 != 0)
    {
        DAT_1467220e8->m18->m220->m8 = 1;
    }
    --DAT_1467220e8->m1b0;
    --DAT_146541f9c;
    FUN_14124a850(DAT_1458ceb28, 1);
    if (DAT_1459da208 != 0)
    {
        FUN_1412bc0e0(DAT_1459da208);
    }
    void* result6 = FUN_140a50440();
    FUN_140ae2030(result6);
    Object5* sub = (Object5*)&apThis->m200;
    uint8_t flags = (uint8_t)(sub->m8 >> 6);
    if ((flags & 1) != 0)
    {
        FUN_1420b9c80(sub->m0, sub, sub->m10);
        sub->m0 = 0;
    }
    sub->m8 = 0;
    FUN_141b28690(DAT_1459da210, 0x15);
    FUN_141b25e20(&apThis->m260);
    if (apThis->m258 != 0)
    {
        apThis->m258->vf0(1);
    }
    if (apThis->m250 != 0)
    {
        apThis->m250->vf0(1);
    }
    if (apThis->m248 != 0)
    {
        apThis->m248->vf0(1);
    }
    if (apThis->m240 != 0)
    {
        apThis->m240->vf0(1);
    }
    if (apThis->m238 != 0)
    {
        apThis->m238->vf0(1);
    }
    if (apThis->m230 != 0)
    {
        apThis->m230->vf0(1);
    }
    if (apThis->m228 != 0)
    {
        apThis->m228->vf0(1);
    }
    FUN_140bbbbe0(apThis);
}
}   // namespace f4m_140b7ec60
