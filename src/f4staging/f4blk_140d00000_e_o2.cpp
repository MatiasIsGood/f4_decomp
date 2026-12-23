// src/f4staging/f4blk_140d00000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTEventSink.h"
#include "MemoryManager.h"

// @f4 0x140d0e0b0
namespace f4m_140d0e0b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_140d0fa70(void* key, void* val);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140d0e0b0(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                FUN_140d0fa70(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_140d0e0b0

// @f4 0x140d0e170
namespace f4m_140d0e170 {
extern "C" {
void FUN_140d0fa80(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_140d0e170(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 16)) {
                FUN_140d0fa80(entries, entries + 12);
                *reinterpret_cast<void**>(entries + 16) = nullptr;
            }
            entries += 24;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_140d0e170

// @f4 0x140d0e230
namespace f4m_140d0e230 {
// One chained hash-table slot.
struct HashEntry_140d0e230
{
    void* key;        // 00
    uint64_t unk08;   // 08
    HashEntry_140d0e230* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable_140d0e230
{
    int unk00;
    uint32_t count;    // 04
    uint32_t limit;    // 08
    uint32_t unk0C;    // 0C
    void* end;         // 10
    int unk18;
    int unk1C;
    HashEntry_140d0e230* buckets;  // 20
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_140d0fa90(HashEntry_140d0e230* entry, HashEntry_140d0e230* value);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Releases every node of the table and frees its bucket array.
void FUN_140d0e230(HashTable_140d0e230* table)
{
    HashEntry_140d0e230* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                FUN_140d0fa90(entry, entry);
                entry->next = 0;
            }
            ++entry;
        }
        void* block = table->buckets;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace f4m_140d0e230

// @f4 0x140d0e4e0
namespace f4m_140d0e4e0 {
extern "C" void FUN_141b7da50(void* self);
extern "C" void FUN_141b6f3f0(void* self);
extern "C" void FUN_140d10fc0(void* a, void* b);
extern "C" void FUN_140d0dfa0(void* self);
extern "C" void FUN_140d0e230(void* self);
extern "C" void FUN_140d0e170(void* self);
extern "C" void FUN_140d0e0b0(void* self);
extern "C" void* DAT_1458d32e8;
extern "C" void* DAT_145a738d0;
extern "C" uint8_t DAT_142d3a040[];
extern "C" uint8_t DAT_142d3a058[];
extern "C" uint8_t DAT_142d3a070[];
extern "C" uint8_t DAT_142d3a028[];
extern "C" uint8_t DAT_142d3a010[];
extern "C" uint8_t DAT_142d064b0[];

struct Cls_140d0e4e0 {
    void* vtbl00;
    void* vtbl08;
    void* vtbl10;
    uint8_t unk18[0x10];
    uint8_t unk28[0x30];
    uint8_t unk58[0x30];
    uint8_t unk88[0x28];
    uint8_t unk_b0[0x60];
    void* unk_110;
    uint8_t unk_118[0x15];
    uint8_t unk_12d;
};

struct RefCounted_140d0e4e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140d0e4e0(Cls_140d0e4e0* self)
{
    self->vtbl00 = DAT_142d3a040;
    self->vtbl08 = DAT_142d3a058;
    self->vtbl10 = DAT_142d3a070;
    if (self->unk_12d != 0) {
        FUN_141b7da50(self);
        FUN_141b6f3f0(&self->vtbl08);
        FUN_140d10fc0(DAT_1458d32e8, &self->vtbl10);
    }
    void* rc = self->unk_110;
    if (rc != nullptr) {
        RefCounted_140d0e4e0* r = reinterpret_cast<RefCounted_140d0e4e0*>(rc);
        if (_InterlockedDecrement(&r->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    FUN_140d0dfa0(&self->unk_b0);
    FUN_140d0e230(&self->unk88);
    FUN_140d0e170(&self->unk58);
    FUN_140d0e0b0(&self->unk28);
    DAT_145a738d0 = nullptr;
    self->vtbl10 = DAT_142d3a028;
    self->vtbl08 = DAT_142d3a010;
    self->vtbl00 = DAT_142d064b0;
}
}   // namespace f4m_140d0e4e0

// @f4 0x140d0e5c0
namespace f4m_140d0e5c0 {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

struct RefObject_140d0e5c0
{
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};

struct SmartPtr_140d0e5c0
{
    ~SmartPtr_140d0e5c0() throw()
    {
        RefObject_140d0e5c0* s = ptr;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    RefObject_140d0e5c0* ptr;
};

namespace BSResource
{

class ICacheDriveOp
{
public:
    virtual ~ICacheDriveOp() throw();
    uint64_t pad08;
};

namespace CacheDrive
{

class Op : public ICacheDriveOp
{
public:
    virtual ~Op() throw();

    uint64_t uiFileSize;                // 0x10
    BSFixedString Path;                 // 0x18
    SmartPtr_140d0e5c0 spAsyncSource;   // 0x20
    SmartPtr_140d0e5c0 spSource;        // 0x28
    void* pSourceLocation;              // 0x30
    void* pDestLocation;                // 0x38
    uint32_t uiPriority;                // 0x40
};

// src: PC_PDB_2019 0x140d0e5c0
Op::~Op() throw()
{
}

}
}
}   // namespace f4m_140d0e5c0

// @f4 0x140d0e660
namespace f4m_140d0e660 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140d0e660(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140d0e660(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140d0e660

// @f4 0x140d0e704
namespace f4m_140d0e704 {
namespace BSResource {
    struct NameFoundEvent;
    struct ArchiveRegisteredEvent;
}

namespace AppResourceCaching {
namespace {
    // src: PC_PDB_2019 0x140d0e704
    // src: RTTI, Manager's first two event sinks
    class Manager : public BSTEventSink<BSResource::NameFoundEvent>,
                    public BSTEventSink<BSResource::ArchiveRegisteredEvent>
    {
    public:
        virtual ~Manager();
    };

    // src: reasoned name for the resource caching singleton
    Manager manager;
}
}
}   // namespace f4m_140d0e704

// @f4 0x140d0e710
namespace f4m_140d0e710 {
struct PrimaryBase_140d0e710 {
    virtual ~PrimaryBase_140d0e710();
    char pad[0x8];
};

struct SecondaryBase_140d0e710 {
    virtual ~SecondaryBase_140d0e710();
};

namespace AppResourceCaching {
namespace {
class Manager : public PrimaryBase_140d0e710, public SecondaryBase_140d0e710 {
public:
    // src: RTTI 0x140d0e710
    virtual ~Manager();
};
}
}

template <int>
void InstantiateVtable_140d0e710() {
    AppResourceCaching::Manager obj;
    (void)&obj;
}

template void InstantiateVtable_140d0e710<0>();
}   // namespace f4m_140d0e710

// @f4 0x140d0e720
namespace f4m_140d0e720 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSResource {
    struct ArchiveRegisteredEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UArchiveRegisteredEvent@BSResource@@@@)
template <>
class BSTEventSink<BSResource::ArchiveRegisteredEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSResource::ArchiveRegisteredEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSResource::ArchiveRegisteredEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSResource::ArchiveRegisteredEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d0e720

// @f4 0x140d0e770
namespace f4m_140d0e770 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESDataHandlerPostBuildFileListEvent;

// src: RTTI (BSTEventSink<TESDataHandlerPostBuildFileListEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140d0e770(unsigned int flags);
};

template <>
void* BSTEventSink<TESDataHandlerPostBuildFileListEvent>::FUN_140d0e770(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d0e770

// @f4 0x140d0e7c0
namespace f4m_140d0e7c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140d0e7c0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d0e7c0

// @f4 0x140d0e810
namespace f4m_140d0e810 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140d0e810(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d0e810

// @f4 0x140d0e860
namespace f4m_140d0e860 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140d0e860(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_140d0e860

// @f4 0x140d0e8c0
namespace f4m_140d0e8c0 {
extern const void* const DAT_142d39fd8[];
void FUN_140d0e5c0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI AppResourceCachingCacheESMOp; REASONED destroys the object and conditionally releases its storage.
void* DeleteAppResourceCachingCacheESMOp(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d39fd8;
    FUN_140d0e5c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140d0e8c0

// @f4 0x140d0e920
namespace f4m_140d0e920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d0e4e0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d0e920(void* apArg1, int apArg2)
{
    FUN_140d0e4e0(apArg1, apArg2);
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
}   // namespace f4m_140d0e920

// @f4 0x140d0e980
namespace f4m_140d0e980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d0e5c0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d0e980(void* apArg1, int apArg2)
{
    FUN_140d0e5c0(apArg1, apArg2);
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
}   // namespace f4m_140d0e980

// @f4 0x140d0ee80
namespace f4m_140d0ee80 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140d0ee80(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140d0ee80

// @f4 0x140d0eed0
namespace f4m_140d0eed0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140d0eed0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140d0eed0

// @f4 0x140d0ef20
namespace f4m_140d0ef20 {
extern "C" {
void FUN_141b41e60(void* elem);
void FUN_141b11be0(void* arr);
}

struct _Elem_140d0ef20 {
    uint8_t raw[0x10];
    ~_Elem_140d0ef20() { FUN_141b41e60(this); }
};

struct _SmallArr_140d0ef20 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x40];
    };
    uint32_t size;

    _Elem_140d0ef20* Data() {
        return local ? (_Elem_140d0ef20*)inlineBuf : (_Elem_140d0ef20*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140d0ef20* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140d0ef20();
            ++p;
        }
    }

    void ClearElements_140d0ef20(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140d0ef20::ClearElements_140d0ef20(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140d0ef20* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            FUN_141b11be0(this);
        }
        size = 0;
    }
}
}   // namespace f4m_140d0ef20
