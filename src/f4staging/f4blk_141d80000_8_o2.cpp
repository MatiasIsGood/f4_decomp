// src/f4staging/f4blk_141d80000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>

// @f4 0x141d88000
namespace f4m_141d88000 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141d88000(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d88000

// @f4 0x141d88030
namespace f4m_141d88030 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141d88030(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_141d88030

// @f4 0x141d88070
namespace f4m_141d88070 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void FUN_141d88070(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_141d88070

// @f4 0x141d88100
namespace f4m_141d88100 {
class AtomicPair {
public:
    virtual ~AtomicPair();
    virtual void reserveSlot();
    virtual void growSlot();
    virtual void release();

    union {
        struct {
            unsigned short references;   // 0x08
            unsigned short capacity;     // 0x0A
        };
        volatile long counter;           // 0x08
    };
};

// CandV: mask step forces the 32-bit flip materialization before narrowing.
void FUN_141d88100(AtomicPair** slot, AtomicPair* next)
{
    if (next != NULL && next->capacity != 0) {
        auto counter = &next->counter;
        for (;;) {
            long current = *counter;
            long flipped = (current + 1) ^ current;
            if (_InterlockedCompareExchange(counter, (unsigned short)flipped ^ current, current) == current) {
                break;
            }
        }
    }

    AtomicPair* previous = *slot;
    if (previous != NULL && previous->capacity != 0) {
        auto counter = &previous->counter;
        long updated = 0;
        for (;;) {
            long current = *counter;
            long flipped = (current - 1) ^ current;
            updated = flipped & 0xFFFF;
            updated ^= current;
            if (_InterlockedCompareExchange(counter, updated, current) == current) {
                break;
            }
        }
        if ((unsigned short)updated == 0) {
            previous->release();
        }
    }

    *slot = next;
}
}   // namespace f4m_141d88100

// @f4 0x141d88190
namespace f4m_141d88190 {
struct RefCountedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr_141d88190 {
    RefCountedObject* object;
};

void FUN_141d88190(RefPtr_141d88190* self, RefPtr_141d88190* other)
{
    RefCountedObject* incoming = other->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    RefCountedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = other->object;
}
}   // namespace f4m_141d88190

// @f4 0x141d882e0
namespace f4m_141d882e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_141d87e90(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* FUN_141d882e0(void* p, uint32_t flags) {
    FUN_141d87e90(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        r->m_heap->blockFree(p, 0x10);
    }
    return p;
}
}   // namespace f4m_141d882e0

// @f4 0x141d88330
namespace f4m_141d88330 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d87f30(void*, int);

void* FUN_141d88330(void* apArg1, int apArg2)
{
    FUN_141d87f30(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d88330

// @f4 0x141d88390
namespace f4m_141d88390 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d87f30(void*, int);

void* FUN_141d88390(void* apArg1, int apArg2)
{
    FUN_141d87f30(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d88390

// @f4 0x141d883f0
namespace f4m_141d883f0 {
class BSScrapArrayAllocator {
public:
    void* reserved;
    uint16_t* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;

    uint32_t FUN_141d883f0(const uint16_t& value);
};

uint32_t BSScrapArrayAllocator::FUN_141d883f0(const uint16_t& value) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(uint16_t));
    if (idx != static_cast<uint32_t>(-1)) {
        uint16_t* p = data + idx;
        if (p) *p = value;
    }
    return idx;
}
}   // namespace f4m_141d883f0

// @f4 0x141d88450
namespace f4m_141d88450 {
// The same machine code as BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,BSScrapArrayAllocator>::Add(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>&) (0x14023eec0); the declarations below are named after that copy's types.

// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215 {
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t FUN_141d88450(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::FUN_141d88450(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPointerHandleTESObjectREFRBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(item);
    }
    return index;
}
}   // namespace f4m_141d88450

// @f4 0x141d884b0
namespace f4m_141d884b0 {
// hknpMotionPropertiesId
struct HknpMotionPropertiesId {
    HknpMotionPropertiesId(const HknpMotionPropertiesId& other)
    {
        value0 = other.value0;
    }

    uint16_t value0;
};
class ScrapHeap;

// BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>
struct HknpMotionPropertiesIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const HknpMotionPropertiesId& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t HknpMotionPropertiesIdArrayScrap::Add(const HknpMotionPropertiesId& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HknpMotionPropertiesId));
    if (index != (uint32_t)-1) {
        new (&static_cast<HknpMotionPropertiesId*>(data)[index]) HknpMotionPropertiesId(item);
    }
    return index;
}
}   // namespace f4m_141d884b0

// @f4 0x141d88510
namespace f4m_141d88510 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_141d88510();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141d88510()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 2);
}
}   // namespace f4m_141d88510

// @f4 0x141d88550
namespace f4m_141d88550 {
struct HknpMotionId;  // hknpMotionId
class ScrapHeap;

// BSTArray<hknpMotionId, BSScrapArrayAllocator>
struct HknpMotionIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HknpMotionIdArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(hknpMotionId) */);
}
}   // namespace f4m_141d88550

// @f4 0x141d88590
namespace f4m_141d88590 {
struct HknpMotionPropertiesId;  // hknpMotionPropertiesId
class ScrapHeap;

// BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>
struct HknpMotionPropertiesIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HknpMotionPropertiesIdArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 2  /* sizeof(hknpMotionPropertiesId) */);
}
}   // namespace f4m_141d88590

// @f4 0x141d885d0
namespace f4m_141d885d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_141d885d0(bool enable);
};

void NiCamera::FUN_141d885d0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141d885d0

// @f4 0x141d88600
namespace f4m_141d88600 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_141d88600(bool enable);
};

void NiCamera::FUN_141d88600(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141d88600

// @f4 0x141d88630
namespace f4m_141d88630 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_141d88630(bool enable);
};

void NiCamera::FUN_141d88630(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141d88630

// @f4 0x141d88690
namespace f4m_141d88690 {
class NiRTTI;
class bhkPhysicsSystem;
extern const NiRTTI DAT_146543d78;

// src: RTTI identifies the receiver of FUN_141d88690. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkPhysicsSystem_GetRTTI(const bhkPhysicsSystem*)
{
    return &DAT_146543d78;
}
}   // namespace f4m_141d88690

// @f4 0x141d886a0
namespace f4m_141d886a0 {
struct NiRTTI;
extern const NiRTTI DAT_146543d88;

class bhkRagdollSystem {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* bhkRagdollSystem::GetRTTI() const
{
    return &DAT_146543d88;
}
}   // namespace f4m_141d886a0

// @f4 0x141d886b0
namespace f4m_141d886b0 {
// Returns the pointer at offset 0x6D0 of the object, or null without an object.
void* FUN_141d886b0(const char* object)
{
    if (object) {
        return *reinterpret_cast<void* const*>(object + 0x6D0);
    }
    return 0;
}
}   // namespace f4m_141d886b0

// @f4 0x141d886c0
namespace f4m_141d886c0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_141d886c0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141d886c0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 2);
}
}   // namespace f4m_141d886c0

// @f4 0x141d88700
namespace f4m_141d88700 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_141d88700(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141d88700(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 4);
}
}   // namespace f4m_141d88700

// @f4 0x141d88740
namespace f4m_141d88740 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_141d88740(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141d88740(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 2);
}
}   // namespace f4m_141d88740

// @f4 0x141d88780
namespace f4m_141d88780 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hknpShapeScalingUtil
{
public:
    struct ShapePair
    {
    public:
        ~ShapePair();

        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x141d88780
template <>
void hkArrayBase<hknpShapeScalingUtil::ShapePair>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hknpShapeScalingUtil::ShapePair>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141d88780

// @f4 0x141d88810
namespace f4m_141d88810 {
class hkMemoryAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void virtualSlot1();
    virtual void virtualSlot2();

    void addReference() const
    {
        if (m_flags == 0)
        {
            return;
        }
        for (;;)
        {
            unsigned int oldWord = m_word;
            unsigned int newWord = (oldWord & 0xffff0000u) | ((oldWord + 1u) & 0xffffu);
            if (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<unsigned int*>(&m_word)), newWord, oldWord) == oldWord)
            {
                break;
            }
        }
    }

private:
    union
    {
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_flags;
        };
        unsigned int m_word;
    };
};

class hknpShape : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    T* m_object;

    hkRefPtr() {}

    __forceinline hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_object != 0)
        {
            other.m_object->addReference();
        }
        m_object = other.m_object;
    }
};

namespace hknpShapeScalingUtil
{
struct ShapePair
{
    hkRefPtr<const hknpShape> m_originalShape;
    hkRefPtr<hknpShape> m_newShape;

    __forceinline ShapePair(const ShapePair& other)
        : m_originalShape(other.m_originalShape), m_newShape(other.m_newShape)
    {
    }
};
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& alloc, const Element& t);
};

// src: PC_PDB_2019 0x141d88810
template <>
void hkArrayBase<hknpShapeScalingUtil::ShapePair>::_pushBack(hkMemoryAllocator& alloc, const hknpShapeScalingUtil::ShapePair& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpShapeScalingUtil::ShapePair));
    }
    new (m_data + m_size) hknpShapeScalingUtil::ShapePair(t);
    ++m_size;
}
}   // namespace f4m_141d88810

// @f4 0x141d889e0
namespace f4m_141d889e0 {
namespace FUN_141d87e90
{
// Element destroyed by hkArrayBase::clear(); the namespace fixes the destructor's
// symbol to the address of hknpShapeScalingUtil::ShapePair::~ShapePair.
struct ShapePair
{
    char m_storage[16];
    ~ShapePair();
};
}

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141d889e0
template <>
void hkArrayBase<FUN_141d87e90::ShapePair>::clear()
{
    FUN_141d87e90::ShapePair* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~ShapePair();
    m_size = 0;
}
}   // namespace f4m_141d889e0

// @f4 0x141d88a30
namespace f4m_141d88a30 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hknpShapeScalingUtil
{
public:
    struct ShapePair
    {
    public:
        ~ShapePair();

        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x141d88a30
template <>
void hkArray<hknpShapeScalingUtil::ShapePair, hkContainerHeapAllocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(hkContainerHeapAllocator::get());
}
}   // namespace f4m_141d88a30

// @f4 0x141d88ac0
namespace f4m_141d88ac0 {
extern char DAT_14382a4d0[];

extern "C" void FUN_1414d7200(void* allocator, void* array, int elemSize);

class hkReferencedObject_d88ac0
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();

    void addReference()
    {
        if (((m_memSizeAndRefCount >> 16) & 0xffff) != 0)
        {
            long* word = (long*)&m_memSizeAndRefCount;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    unsigned int m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr& operator=(T* value)
    {
        if (value != 0)
        {
            value->addReference();
        }
        m_pntr = value;
        return *this;
    }

    T* m_pntr;
};

namespace hknpShapeScalingUtil
{
    struct ShapePair
    {
        hkRefPtr<const hkReferencedObject_d88ac0> m_originalShape;
        hkRefPtr<hkReferencedObject_d88ac0> m_newShape;
    };
}

class hkArrayBase_hknpShapeScalingUtil_ShapePair
{
public:
    hknpShapeScalingUtil::ShapePair* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkArray_hknpShapeScalingUtil_ShapePair_hkContainerHeapAllocator : public hkArrayBase_hknpShapeScalingUtil_ShapePair
{
public:
    void pushBack(const hknpShapeScalingUtil::ShapePair& e);
};

// src: PC_PDB_2019 0x141d88ac0
void hkArray_hknpShapeScalingUtil_ShapePair_hkContainerHeapAllocator::pushBack(const hknpShapeScalingUtil::ShapePair& e)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (m_size == capacity)
    {
        FUN_1414d7200(&DAT_14382a4d0, this, 16);
    }

    hknpShapeScalingUtil::ShapePair* dest = m_data + (int64_t)m_size;
    if (dest != 0)
    {
        const hkReferencedObject_d88ac0* original = e.m_originalShape.m_pntr;
        if (original != 0)
        {
            if (((original->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
            {
                long* word = (long*)&original->m_memSizeAndRefCount;
                long oldVal, newVal;
                do
                {
                    oldVal = *word;
                    newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
                } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            }
        }
        const hkReferencedObject_d88ac0* storedOriginal = e.m_originalShape.m_pntr;
        dest->m_originalShape.m_pntr = storedOriginal;

        hkReferencedObject_d88ac0* newShape = e.m_newShape.m_pntr;
        if (newShape != 0)
        {
            if (((newShape->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
            {
                long* word = (long*)&newShape->m_memSizeAndRefCount;
                long oldVal, newVal;
                do
                {
                    oldVal = *word;
                    newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
                } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            }
        }
        hkReferencedObject_d88ac0* storedNewShape = e.m_newShape.m_pntr;
        dest->m_newShape.m_pntr = storedNewShape;
    }
    ++m_size;
}
}   // namespace f4m_141d88ac0

// @f4 0x141d88b80
namespace f4m_141d88b80 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_141d88b80(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141d88b80

// @f4 0x141d88e60
namespace f4m_141d88e60 {
class CFilter
{
public:
    __forceinline bool GetNoCollision() const { return ((uiFilter >> 14) & 1) != 0; }
    __forceinline bool GetLinked() const { return (uiFilter >> 15) & 1; }
    __forceinline unsigned int GetGroup() const { return uiFilter & 0xffff0000; }
    __forceinline unsigned int GetLayer() const { return uiFilter & 0x7f; }
    __forceinline unsigned int GetSystemPart() const { return (uiFilter >> 8) & 0x1f; }

    unsigned int uiFilter;
};

class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();

    char m_pad8[0x18 - 0x8];
};

class bhkCollisionFilter : public hknpCollisionFilter
{
public:
    bool IsCollisionEnabled(CFilter aInfoA, CFilter aInfoB) const;

    char m_pad18[0x1c - 0x18];
    unsigned int uiNextGroup;
    unsigned int uiPartFlagA[32];
    unsigned int uiLayerGroupA[64];
    unsigned __int64 iLayerFlagA[64];
    unsigned __int64 ulTriggerVolume;
    unsigned __int64 ulSensor;
};

// src: PC_PDB_2019 0x141d88e60
bool bhkCollisionFilter::IsCollisionEnabled(CFilter aInfoA, CFilter aInfoB) const
{
    unsigned int uiLayerA = aInfoA.GetLayer();
    if (aInfoA.GetNoCollision() || aInfoB.GetNoCollision())
        return false;
    if (!aInfoA.GetGroup() || !aInfoB.GetGroup())
        return true;
    unsigned int uiLayerB = aInfoB.GetLayer();
    if ((aInfoA.uiFilter ^ aInfoB.uiFilter) & 0xffff0000)
    {
        if ((uiLayerA == 30 ? aInfoA.GetLinked() : false) || (uiLayerB == 30 ? aInfoB.GetLinked() : false))
        {
            if (!(ulTriggerVolume & (1ui64 << uiLayerA)) && !(ulTriggerVolume & (1ui64 << uiLayerB)))
                return false;
            return (iLayerFlagA[uiLayerA] & (1ui64 << uiLayerB)) != 0;
        }
        return (iLayerFlagA[uiLayerA] & (1ui64 << uiLayerB)) != 0;
    }
    if (!(iLayerFlagA[uiLayerA] & (1ui64 << uiLayerB)))
        return false;
    if (uiLayerA == 30 ? aInfoA.GetLinked() : false)
        return false;
    if (uiLayerB == 30 ? aInfoB.GetLinked() : false)
        return false;
    if ((aInfoA.uiFilter & aInfoB.uiFilter) & 0x8000)
        return abs(int(aInfoA.GetSystemPart() - aInfoB.GetSystemPart())) != 1;
    if (uiLayerA != 8 && (uiLayerA - 32) > 1)
        return false;
    if (uiLayerB != 8 && (uiLayerB - 32) > 1)
        return false;
    uiLayerA = aInfoA.GetSystemPart();
    uiLayerB = aInfoB.GetSystemPart();
    return (uiPartFlagA[uiLayerA] & (1 << uiLayerB)) != 0;
}
}   // namespace f4m_141d88e60

// @f4 0x141d88fd0
namespace f4m_141d88fd0 {
extern const float DAT_142c5b73c;

struct Palette_141d88fd0
{
    char pad[0x5b0];
    uint32_t colors[128];   // 0x5b0

    void FUN_141d88fd0(uint32_t index, float* out);
};

void Palette_141d88fd0::FUN_141d88fd0(uint32_t index, float* out)
{
    uint32_t c = colors[index & 0x7f];
    float scale = DAT_142c5b73c;
    out[0] = (float)(c & 0xff) * scale;
    out[1] = (float)((c >> 8) & 0xff) * scale;
    out[2] = (float)((c >> 16) & 0xff) * scale;
}
}   // namespace f4m_141d88fd0
