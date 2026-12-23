// src/f4staging/f4blk_142710000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x142715020
namespace f4m_142715020 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	char pad24[0x4];
	Member28_Object k28;
};

void FUN_141b41ca0(void*);
void FUN_141b10d00(void*);

Object* FUN_142715020(Object* apThis)
{
	apThis->u0 = 0;
	FUN_141b41ca0(&apThis->k8);
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	FUN_141b10d00(&apThis->k28);
	return apThis;
}
}   // namespace f4m_142715020

// @f4 0x1427150d0
namespace f4m_1427150d0 {
// A shared object released by reference count.  src: reasoned name
struct SharedObject_1427150d0
{
    virtual ~SharedObject_1427150d0();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry_1427150d0
{
    uint64_t unk00;                  // 0x00
    SharedObject_1427150d0* value;   // 0x08
    MapEntry_1427150d0* next;        // 0x10
};

// src: reasoned name
struct HashMap_1427150d0
{
    uint32_t unk00;                  // 0x00
    uint32_t count;                  // 0x04
    uint32_t unk08;                  // 0x08
    uint32_t unk0c;                  // 0x0c
    uint32_t unk10;                  // 0x10
    uint32_t unk14;                  // 0x14
    void* allocator;                 // 0x18
    MapEntry_1427150d0* buckets;     // 0x20
};

void FUN_141b14580(void* allocator, void* memory);
void FUN_141b41e60(MapEntry_1427150d0* entry);
void FUN_1427170a0(MapEntry_1427150d0* entry, SharedObject_1427150d0** value);

void FUN_1427150d0(HashMap_1427150d0* map)
{
    MapEntry_1427150d0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1427170a0(entry, &entry->value);
                    SharedObject_1427150d0* object = entry->value;
                    entry->next = 0;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_1427150d0

// @f4 0x1427151a0
namespace f4m_1427151a0 {
// A shared object released by reference count.  src: reasoned name
struct SharedObject_1427151a0
{
    virtual ~SharedObject_1427151a0();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry_1427151a0
{
    uint64_t unk00;                  // 0x00
    SharedObject_1427151a0* value;   // 0x08
    MapEntry_1427151a0* next;        // 0x10
};

// src: reasoned name
struct HashMap_1427151a0
{
    uint32_t unk00;                  // 0x00
    uint32_t count;                  // 0x04
    uint32_t unk08;                  // 0x08
    uint32_t unk0c;                  // 0x0c
    uint32_t unk10;                  // 0x10
    uint32_t unk14;                  // 0x14
    void* allocator;                 // 0x18
    MapEntry_1427151a0* buckets;     // 0x20
};

void FUN_141b14580(void* allocator, void* memory);
struct MapEntry_1427150d0;
void FUN_141b41e60(MapEntry_1427150d0* entry);
void FUN_1427170c0(MapEntry_1427151a0* entry, SharedObject_1427151a0** value);

void FUN_1427151a0(HashMap_1427151a0* map)
{
    MapEntry_1427151a0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1427170c0(entry, &entry->value);
                    SharedObject_1427151a0* object = entry->value;
                    entry->next = 0;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                    FUN_141b41e60((MapEntry_1427150d0*)entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_1427151a0

// @f4 0x142715260
namespace f4m_142715260 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void FUN_142715260();
};

void FUN_141b41e60(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_142715260()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_141b41e60(this);
}
}   // namespace f4m_142715260

// @f4 0x142715300
namespace f4m_142715300 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void FUN_142715300();
};

void FUN_141b41e60(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_142715300()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_141b41e60(this);
}
}   // namespace f4m_142715300

// @f4 0x142715330
namespace f4m_142715330 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

// NiRefObject-style: virtual destructor first, count at +8.
class RefCounted_142715330
{
public:
    virtual ~RefCounted_142715330();

    uint32_t refCount;          // 0x08
};

template <class T>
class NiPointer_142715330
{
public:
    ~NiPointer_142715330() throw()
    {
        T* pointer = object;
        if (pointer && _InterlockedDecrement((long*)&pointer->refCount) == 0)
            delete pointer;
    }

    T* object;
};

class Entry_FUN_142715330
{
public:
    ~Entry_FUN_142715330() throw();

    BSFixedString_FUN_141b41e60 name;               // 0x00
    NiPointer_142715330<RefCounted_142715330> object;   // 0x08
    void* owner;                                    // 0x10
};

Entry_FUN_142715330::~Entry_FUN_142715330() throw()
{
    owner = 0;
}
}   // namespace f4m_142715330

// @f4 0x142715380
namespace f4m_142715380 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void FUN_142715380(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace f4m_142715380

// @f4 0x1427154c0
namespace f4m_1427154c0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427154c0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427154c0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427154c0

// @f4 0x1427154e0
namespace f4m_1427154e0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427154e0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427154e0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427154e0

// @f4 0x142715500
namespace f4m_142715500 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142715500();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142715500()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142715500

// @f4 0x142715520
namespace f4m_142715520 {
// The object begins with the BSScript::ICachedErrorMessage vtable. The
// subobject at +0x10 holds a reference that is released before the vtable
// pointer is (re)installed by the base constructor.
struct CachedMessage {
    void* vtable;     // 0x00
    uint64_t unk08;   // 0x08
    BSSpinLock refs;  // 0x10
};

void FUN_141b41e60(void* p);
void FUN_14270a140(CachedMessage* p);

void FUN_142715520(CachedMessage* p) {
    FUN_141b41e60(&p->refs);
    FUN_14270a140(p);
}
}   // namespace f4m_142715520

// @f4 0x142715540
namespace f4m_142715540 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142715540();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142715540()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142715540

// @f4 0x142715560
namespace f4m_142715560 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142715560();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142715560()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142715560

// @f4 0x142715580
namespace f4m_142715580 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142715580();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142715580()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142715580

// @f4 0x1427155a0
namespace f4m_1427155a0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427155a0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427155a0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427155a0

// @f4 0x1427155c0
namespace f4m_1427155c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_1400390c0(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1427155c0(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        FUN_1400390c0(arg1);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_1427155c0

// @f4 0x142715610
namespace f4m_142715610 {
extern "C" {
    void FUN_141b14580(void* param1, void* param2);
    void FUN_142708740(void* param);
}

void FUN_142715610(void* param) {
    void* rbx = *reinterpret_cast<void**>(param);

    if (rbx != nullptr) {
        void* sub_ptr = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rbx) + 8);
        FUN_142708740(sub_ptr);

        void* param1 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) - 8);
        void* param2 = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rbx) - 8);
        FUN_141b14580(param1, param2);
    }
}
}   // namespace f4m_142715610

// @f4 0x1427156b0
namespace f4m_1427156b0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* FUN_1427156b0(void* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void* result = FUN_141b13f70(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_1427156b0

// @f4 0x142715720
namespace f4m_142715720 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* FUN_142715720(void* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void* result = FUN_141b13f70(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_142715720

// @f4 0x142715790
namespace f4m_142715790 {
struct MemoryManager;
struct Heap;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager*, int32_t* state);
Heap* FUN_141b0e470(MemoryManager*);
void* FUN_141b13f70(Heap*, size_t bytes, uint32_t alignment);

struct AllocationHeader {
    Heap* heap;
};

void* FUN_142715790(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    Heap* heap = FUN_141b0e470(&DAT_1438cc980);
    AllocationHeader* allocation = static_cast<AllocationHeader*>(
        FUN_141b13f70(heap, bytes + sizeof(AllocationHeader), 8));
    if (allocation) {
        allocation->heap = heap;
        ++allocation;
    }
    return allocation;
}
}   // namespace f4m_142715790

// @f4 0x142715800
namespace f4m_142715800 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t alignment);

// Allocates size bytes from the thread's scrap heap behind an 8-byte header holding the heap.
void* FUN_142715800(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap* heap = DAT_1438cc980.GetThreadScrapHeap();
    ScrapHeap** block = (ScrapHeap**)FUN_141b13f70(heap, size + 8, 8);
    if (block)
    {
        *block = heap;
        ++block;
    }
    return block;
}
}   // namespace f4m_142715800

// @f4 0x142715870
namespace f4m_142715870 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* FUN_142715870(void* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void* result = FUN_141b13f70(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_142715870

// @f4 0x1427158e0
namespace f4m_1427158e0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* FUN_1427158e0(void* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void* result = FUN_141b13f70(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_1427158e0

// @f4 0x142715a80
namespace f4m_142715a80 {
uint64_t FUN_14137f470(uint64_t, uint64_t);

uint64_t FUN_142715a80(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value1 == 0) {
        return arg1;
    }
    FUN_14137f470(arg1, value1);
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_142715a80

// @f4 0x142715ab0
namespace f4m_142715ab0 {
extern "C" void FUN_1400390c0(void* ptr);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct FUN_1401253a0_Struct {
    void* ptr;
};

extern "C" FUN_1401253a0_Struct* FUN_142715ab0(FUN_1401253a0_Struct* self)
{
    void* ptr = self->ptr;
    if (ptr != nullptr) {
        FUN_1400390c0(ptr);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
        self->ptr = nullptr;
    }
    return self;
}
}   // namespace f4m_142715ab0

// @f4 0x142715b10
namespace f4m_142715b10 {
extern "C" void FUN_14137e5a0(void* ptr);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct FUN_1401253a0_Struct {
    void* ptr;
};

extern "C" FUN_1401253a0_Struct* FUN_142715b10(FUN_1401253a0_Struct* self)
{
    void* ptr = self->ptr;
    if (ptr != nullptr) {
        FUN_14137e5a0(ptr);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
        self->ptr = nullptr;
    }
    return self;
}
}   // namespace f4m_142715b10

// @f4 0x142715b70
namespace f4m_142715b70 {
struct Heap;
struct TableStorage;

struct OwnedTable
{
    uint64_t tableMetadata;

    TableStorage* Storage()
    {
        return reinterpret_cast<TableStorage*>(this + 1);
    }

    Heap*& AllocationHeap()
    {
        return *(reinterpret_cast<Heap**>(this) - 1);
    }
};

void FUN_142708740(TableStorage* storage);
void FUN_141b14580(Heap* heap, void* allocation);

struct TableOwner
{
    OwnedTable* table;

    TableOwner* FUN_142715b70();
};

TableOwner* TableOwner::FUN_142715b70()
{
    OwnedTable* owned = table;
    if (owned)
    {
        FUN_142708740(owned->Storage());
        Heap*& heap = owned->AllocationHeap();
        FUN_141b14580(heap, &heap);
        table = 0;
    }
    return this;
}
}   // namespace f4m_142715b70

// @f4 0x142715dc0
namespace f4m_142715dc0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1400390c0(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void FUN_142715dc0(void* unused, void* object)
{
    if (object == nullptr)
        return;

    FUN_1400390c0(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_142715dc0

// @f4 0x142715e10
namespace f4m_142715e10 {
struct Block_142715e10 {
    void* owner;     // -8
};
void FUN_142708740(void* member);
void FUN_141b14580(void* heap, void* block);

// Destroys the object (its member at +8) and frees its block, which starts 8 bytes before it.
void FUN_142715e10(void* context, char* object)
{
    if (object) {
        FUN_142708740(object + 8);
        void** block = reinterpret_cast<void**>(object - 8);
        FUN_141b14580(*block, block);
    }
}
}   // namespace f4m_142715e10

// @f4 0x142715e40
namespace f4m_142715e40 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_142715e40_RefCounted {
    void** vtable;
    volatile long refCount;
};

struct FUN_142715e40_Struct {
    void* unk00;
    FUN_142715e40_RefCounted* refCounted;
    uint64_t unk10;
};

extern "C" FUN_142715e40_Struct* FUN_142715e40(FUN_142715e40_Struct* self, int flags)
{
    self->unk10 = 0;
    FUN_142715e40_RefCounted* ref = self->refCounted;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(__fastcall*)(void*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    FUN_141b41e60(self);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142715e40

// @f4 0x142715ec0
namespace f4m_142715ec0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142715290(void*, int);

void* FUN_142715ec0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_142715290(apArg1, apArg2);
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
}   // namespace f4m_142715ec0

// @f4 0x142715f20
namespace f4m_142715f20 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_142715e40_RefCounted {
    void** vtable;
    volatile long refCount;
};

struct FUN_142715e40_Struct {
    void* unk00;
    FUN_142715e40_RefCounted* refCounted;
    uint64_t unk10;
};

extern "C" FUN_142715e40_Struct* FUN_142715f20(FUN_142715e40_Struct* self, int flags)
{
    self->unk10 = 0;
    FUN_142715e40_RefCounted* ref = self->refCounted;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(__fastcall*)(void*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    FUN_141b41e60(self);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142715f20

// @f4 0x142715fa0
namespace f4m_142715fa0 {
void FUN_142708740(void* apArg1, int apArg2);
void FUN_141b14580(void*, void*);

void* FUN_142715fa0(void* apArg1, int apArg2)
{
    FUN_142708740((uint8_t*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        FUN_141b14580(*(void**)((uint8_t*)apArg1 - 8), (uint8_t*)apArg1 - 8);
    }
    return apArg1;
}
}   // namespace f4m_142715fa0

// @f4 0x142715fe0
namespace f4m_142715fe0 {
void FUN_1427150d0(void* apArg1, int apArg2);
void FUN_141b14580(void*, void*);

void* FUN_142715fe0(void* apArg1, int apArg2)
{
    FUN_1427150d0((uint8_t*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        FUN_141b14580(*(void**)((uint8_t*)apArg1 - 8), (uint8_t*)apArg1 - 8);
    }
    return apArg1;
}
}   // namespace f4m_142715fe0
