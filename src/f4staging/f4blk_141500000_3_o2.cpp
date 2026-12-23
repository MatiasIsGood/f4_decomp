// src/f4staging/f4blk_141500000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x141503040
namespace f4m_141503040 {
struct Member10
{
	char data[0x10];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned __int64 u20;
	unsigned int u28;
	unsigned int u2c;
};
void FUN_1414b0100(void* apThis);

Object* FUN_141503040(Object* apThis)
{
	FUN_1414b0100(&apThis->k10);
	apThis->u2c = 0x80000000;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_141503040

// @f4 0x141503070
namespace f4m_141503070 {
extern "C" {
    void FUN_1414b0100(void* param);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t field_0x18;
    uint32_t field_0x20;
    uint32_t field_0x24;
};

void* FUN_141503070(TargetObject* self) {
    FUN_1414b0100((uint8_t*)self + 8);
    self->field_0x18 = 0;
    self->field_0x20 = 0;
    self->field_0x24 = 0x80000000;
    return self;
}
}   // namespace f4m_141503070

// @f4 0x1415030a0
namespace f4m_1415030a0 {
// src: Havok copy-constructor shape (hkArray(const hkArray&) appends the source items through the container heap
// allocator). Copies a record's scalars and pointer, then its array. Record name unknown.

struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

struct Element;

// src: Havok (hkArray<T>: data, size, capacity | DONT_DEALLOCATE_FLAG)
struct ElementArray
{
    ElementArray(const ElementArray& a);

    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_141504050(ElementArray* array, hkContainerHeapAllocator* allocator, const Element* items, int count);   // _append

ElementArray::ElementArray(const ElementArray& a) : m_data(0), m_size(0), m_capacityAndFlags(0x80000000)
{
    FUN_141504050(this, &DAT_14382a4d0, a.m_data, a.m_size);
}

struct HavokRecord1415030a0
{
    HavokRecord1415030a0(const HavokRecord1415030a0& rhs);

    uint32_t first;        // 00
    uint32_t second;       // 04
    uint8_t flagA;         // 08
    uint8_t flagB;         // 09
    void* object;          // 10
    ElementArray items;    // 18
};

HavokRecord1415030a0::HavokRecord1415030a0(const HavokRecord1415030a0& rhs)
    : first(rhs.first), second(rhs.second), flagA(rhs.flagA), flagB(rhs.flagB), object(rhs.object), items(rhs.items)
{
}
}   // namespace f4m_1415030a0

// @f4 0x141503120
namespace f4m_141503120 {
extern void* DAT_142dbcdd8[]; // ??_7PeekStreamReader@?A0xf0ca5a43@@6B@

struct Reader_141503120;
void FUN_141504540(Reader_141503120* reader, uint32_t size); // allocate the peek buffer

// src: RTTI (PeekStreamReader, anonymous namespace; Havok stream reader base)
struct Reader_141503120
{
    Reader_141503120* FUN_141503120(void* stream); // constructor

    void**   vtable;   // 0x00
    uint32_t header;   // 0x08, Havok object header 0xffff0001
    uint8_t  unk0C[4];
    void*    stream;   // 0x10
    struct Buffer
    {
        void Init()
        {
            capacity = 0x80000000;
            data = NULL;
            size = 0;
        }
        void*    data;     // 0x18
        uint32_t size;     // 0x20
        uint32_t capacity; // 0x24
    } buffer;
    uint32_t position; // 0x28
};

Reader_141503120* Reader_141503120::FUN_141503120(void* s)
{
    stream = s;
    header = 0xffff0001;
    vtable = DAT_142dbcdd8;
    buffer.Init();
    position = 0;
    FUN_141504540(this, 0x200);
    return this;
}
}   // namespace f4m_141503120

// @f4 0x141503170
namespace f4m_141503170 {
extern void FUN_1414b0100(void* self) throw();

struct Obj_141503170 {
    void* pad0;
    char m1[8];
    char m2[0x10];
    void* ptr;
    int a;
    int b;
};

Obj_141503170* FUN_141503170(Obj_141503170* self)
{
    FUN_1414b0100(&self->m1);
    FUN_1414b0100(&self->m2);
    self->ptr = 0;
    self->a = 0;
    self->b = 0x80000000;
    return self;
}
}   // namespace f4m_141503170

// @f4 0x141503220
namespace f4m_141503220 {
struct Object;

struct Object
{
	unsigned int u0;
	unsigned int u4;
	char pad08[0x20];
	unsigned char u28;
	char pad29[0xf];
	unsigned int u38;
};

void FUN_1416550c0(Object*, unsigned int, unsigned int);

Object* FUN_141503220(Object* apThis, unsigned int auiArg1)
{
	FUN_1416550c0(apThis, (unsigned int)auiArg1 | 0xffffffff, 0x40);
	apThis->u0 = 0x57e0e057;
	apThis->u4 = 0x10c0c010;
	apThis->u28 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_141503220

// @f4 0x1415032a0
namespace f4m_1415032a0 {
// Vtable of the type-info registry.  src: RTTI (class key)
extern "C" char DAT_142dbca48[];

// Operations passed by value to the cached hash map constructor.  src: reasoned name
struct hkStringMapOperations {};

// Constructs the cached hash map at +0x10.  src: reasoned name
void FUN_1417c88c0(void* map, hkStringMapOperations ops);

// Type-info registry object constructed here.  src: PDB 1.10.155
struct hkTypeInfoRegistry {
    void** vtable;      // +0
    uint32_t memSizeAndRefCount; // +8
    char pad00c[4];
    char map10[0x18];   // +0x10
    uint32_t finishFlag;       // +0x28
    uint32_t informMemoryTracker; // +0x2c
};

// Constructs a type-info registry with the given finish and memory-tracker flags.  src: PDB 1.10.155
hkTypeInfoRegistry* hkTypeInfoRegistry_ctor(hkTypeInfoRegistry* self, int finishFlag, int informMemoryTracker)
{
    self->vtable = (void**)DAT_142dbca48;
    self->memSizeAndRefCount = 0xffff0001;
    FUN_1417c88c0(self->map10, hkStringMapOperations());
    self->finishFlag = finishFlag;
    self->informMemoryTracker = informMemoryTracker;
    return self;
}
}   // namespace f4m_1415032a0

// @f4 0x141503330
namespace f4m_141503330 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4c8;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_141503330();
};

void BufferStub::FUN_141503330()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4c8;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141503330

// @f4 0x1415033a0
namespace f4m_1415033a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<char>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace f4m_1415033a0

// @f4 0x141503410
namespace f4m_141503410 {
class hkClass;

class hkReferencedObject141503410 {
public:
    virtual ~hkReferencedObject141503410();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields141503410 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields141503410 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_141503410(hkReferencedObject141503410*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject141503410* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_141503410

// @f4 0x141503470
namespace f4m_141503470 {
class hkClass;

class hkReferencedObject141503470 {
public:
    virtual ~hkReferencedObject141503470();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields141503470 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields141503470 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_141503470(hkReferencedObject141503470*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject141503470* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_141503470

// @f4 0x141503500
namespace f4m_141503500 {
// Havok's memory allocator interface.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

// hkContainerHeapAllocator: the heap that Havok's containers allocate from.
struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clearAndDeallocate()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
			hkContainerHeapAllocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

struct ShortArrayOwner;
void FUN_1414b01c0(void* a_member);

struct ShortArrayOwner
{
	void FUN_141503500();

	uint64_t unk00;              // 00
	uint64_t m_member08;         // 08
	uint64_t unk10;              // 10
	hkArray<uint16_t> m_values;  // 18
};

void ShortArrayOwner::FUN_141503500()
{
	m_values.clearAndDeallocate();
	FUN_1414b01c0(&m_member08);
}
}   // namespace f4m_141503500

// @f4 0x141503570
namespace f4m_141503570 {
// The global allocator exposes a function table; its fifth slot frees a block.
struct AllocatorVtable {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void (*Release)(void* allocator, void* block, uint32_t byteCount);
};

struct GlobalAllocator {
    AllocatorVtable* vtable;
};

extern GlobalAllocator DAT_14382a4d0;

void FUN_1414b01c0(BSSpinLock* lock);

// A buffer record with an inline lock and a heap-allocated payload.
struct BufferRecord {
    void* unk00;
    void* unk08;
    BSSpinLock lock;
    void* unk18;
    void* block;
    uint32_t count;
    uint32_t capacity;
};

// FUN_141503570: releases the payload and resets the record before unlocking.
void FUN_141503570(BufferRecord* self)
{
    uint32_t storedCapacity = self->capacity;
    self->count = 0;

    if (static_cast<int32_t>(storedCapacity) >= 0) {
        DAT_14382a4d0.vtable->Release(&DAT_14382a4d0, self->block, (storedCapacity & 0x3fffffffu) * 2u);
    }

    self->block = nullptr;
    self->capacity = 0x80000000u;
    FUN_1414b01c0(&self->lock);
}
}   // namespace f4m_141503570

// @f4 0x1415035d0
namespace f4m_1415035d0 {
struct WideBufferOwnerStorage
{
    void* vtable;
    void* baseState;
    void* context;
    void* data;
    unsigned int size;
    int capacityAndFlags;
};

struct WideBufferAllocator
{
    void** vtable;
};

extern WideBufferAllocator DAT_14382a4d0;
extern void FUN_1414b01c0(void* base);

// src: reasoned name; frees owned wide-character storage before destroying the base state.
void DestroyWideBufferOwner(WideBufferOwnerStorage* owner)
{
    owner->size = 0;
    if (owner->capacityAndFlags >= 0) {
        unsigned int capacity = owner->capacityAndFlags & 0x3fffffff;
        typedef void (*FreeBlock)(WideBufferAllocator*, void*, unsigned int);
        ((FreeBlock)DAT_14382a4d0.vtable[4])(&DAT_14382a4d0, owner->data, capacity * 2);
    }
    owner->data = 0;
    owner->capacityAndFlags = static_cast<int>(0x80000000u);
    FUN_1414b01c0(&owner->baseState);
}
}   // namespace f4m_1415035d0

// @f4 0x141503630
namespace f4m_141503630 {
struct HavokAllocator;
typedef void (*ReleaseBlock)(HavokAllocator* allocator, void* block, int32_t bytes);

struct HavokAllocator
{
    const ReleaseBlock* vtable;
};

struct IndexArrayOwner
{
    void* vtable;
    uint32_t referenceState;
    void* indexSource;
    uint16_t* indices;
    int32_t count;
    int32_t capacityAndFlags;
};

extern HavokAllocator DAT_14382a4d0;

void FUN_141503630(IndexArrayOwner* owner)
{
    const int32_t capacityAndFlags = owner->capacityAndFlags;
    owner->count = 0;
    if (capacityAndFlags >= 0)
    {
        HavokAllocator* allocator = &DAT_14382a4d0;
        allocator->vtable[4](allocator, owner->indices, (capacityAndFlags & 0x3fffffff) * sizeof(uint16_t));
    }
    owner->indices = 0;
    owner->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141503630

// @f4 0x1415036a0
namespace f4m_1415036a0 {
class Allocator_1415036a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1415036a0 DAT_14382a4d0;

struct HalfBuffer_1415036a0 {
    uint32_t field00;
    uint32_t unk04;
    void* data;
    uint32_t field10;
    int32_t count;
};

void FUN_1415036a0(HalfBuffer_1415036a0* buffer)
{
    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator_1415036a0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415036a0

// @f4 0x141503710
namespace f4m_141503710 {
extern "C" void* DAT_142c4a7c0;
extern "C" char DAT_14382a4c8;

struct hkBaseObject_141503710 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void FUN_141503710(hkBaseObject_141503710* self)
{
    uint32_t flags = self->unk24;
    self->unk20 = 0;
    if (static_cast<int32_t>(flags) >= 0) {
        void* p = self->unk18;
        void** vt = *reinterpret_cast<void***>(&DAT_14382a4c8);
        typedef void (*Fn)(void*, void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[4]);
        fn(&DAT_14382a4c8, p, flags & 0x3FFFFFFF);
    }
    self->unk18 = nullptr;
    self->unk24 = 0x80000000;
    self->vtable = &DAT_142c4a7c0;
}
}   // namespace f4m_141503710

// @f4 0x141503770
namespace f4m_141503770 {
extern "C" void* DAT_14382a4d0;
extern "C" void FUN_1414b01c0(void* self);

struct Cls_141503770 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* ptr20;
    uint32_t unk28;
    uint32_t flags2c;
};

extern "C" void FUN_141503770(Cls_141503770* self)
{
    uint32_t flags = self->flags2c;
    self->unk28 = 0;
    if (static_cast<int32_t>(flags) >= 0) {
        void* p = self->ptr20;
        void** vt = *reinterpret_cast<void***>(&DAT_14382a4d0);
        typedef void (*Fn)(void*, void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[4]);
        fn(&DAT_14382a4d0, p, (flags & 0x3FFFFFFFU) * 2);
    }
    self->ptr20 = nullptr;
    self->flags2c = 0x80000000U;
    FUN_1414b01c0(&self->unk10);
    FUN_1414b01c0(&self->unk08);
}
}   // namespace f4m_141503770

// @f4 0x1415038b0
namespace f4m_1415038b0 {
extern void* DAT_142c4a7c0[];
void FUN_1417c8910(void* apThis);

void FUN_1415038b0(void** apThis)
{
	FUN_1417c8910(apThis + 2);
	*apThis = DAT_142c4a7c0;
}
}   // namespace f4m_1415038b0

// @f4 0x141503900
namespace f4m_141503900 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141503900(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141503900

// @f4 0x141503950
namespace f4m_141503950 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141503950(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141503950

// @f4 0x1415039a0
namespace f4m_1415039a0 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_1415039a0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1415039a0

// @f4 0x1415039f0
namespace f4m_1415039f0 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_1415039f0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1415039f0

// @f4 0x141503a40
namespace f4m_141503a40 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141503a40(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141503a40

// @f4 0x141503a90
namespace f4m_141503a90 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141503a90(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141503a90

// @f4 0x141503ae0
namespace f4m_141503ae0 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141503ae0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141503ae0

// @f4 0x141503b30
namespace f4m_141503b30 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141503b30(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141503b30

// @f4 0x141503c90
namespace f4m_141503c90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141503c90(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141503c90

// @f4 0x141503cf0
namespace f4m_141503cf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;   // memory router TLS slot

class hkMemoryAllocator_141503cf0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter_141503cf0
{
    char pad00[0x58];
    hkMemoryAllocator_141503cf0* heap;   // 0x58
};

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject_141503cf0 : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject_141503cf0* object = static_cast<hkReferencedObject_141503cf0*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter_141503cf0*>(TlsGetValue(DAT_145b02960))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

// src: RTTI (`anonymous namespace'::ForwardingPackfileListerer, virtual slot 0: deleting destructor)
class ForwardingPackfileListener_141503cf0 : public hkReferencedObject_141503cf0
{
public:
    void* FUN_141503cf0(uint32_t flags);

    char pad10[0x28 - 0x10];
};

// Destroys the listener and returns its memory to the Havok heap when bit 0 of the flags is set.
void* ForwardingPackfileListener_141503cf0::FUN_141503cf0(uint32_t flags)
{
    this->ForwardingPackfileListener_141503cf0::~ForwardingPackfileListener_141503cf0();
    if (flags & 1)
        operator delete(this, sizeof(ForwardingPackfileListener_141503cf0));
    return this;
}
}   // namespace f4m_141503cf0

// @f4 0x141503d50
namespace f4m_141503d50 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4c8;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4c8.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned DAT_145b02960;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};extern void* DAT_142c4a7c0[];struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;ArrayStorage array;void* field28;Owner* FUN_141503d50(unsigned);};Owner* Owner::FUN_141503d50(unsigned flags){array.release(1);vtable=DAT_142c4a7c0;if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(DAT_145b02960);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141503d50

// @f4 0x141503df0
namespace f4m_141503df0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141503df0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141503df0

// @f4 0x141503e50
namespace f4m_141503e50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141503e50(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141503e50

// @f4 0x141503eb0
namespace f4m_141503eb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141503eb0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141503eb0

// @f4 0x141503f10
namespace f4m_141503f10 {
void FUN_1417c8910(void* self);

extern char DAT_142c4a7c0;
extern uint32_t DAT_145b02960;

struct Allocator_141503f10
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock_141503f10
{
    char pad00[0x58];
    Allocator_141503f10* allocator;
};

struct Object_141503f10
{
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

Object_141503f10* FUN_141503f10(Object_141503f10* self, int flags)
{
    FUN_1417c8910((char*)self + 0x10);
    self->vtable = &DAT_142c4a7c0;

    if (flags & 1)
    {
        uint32_t size = 0x30;
        if (self->memSize != 0xffff)
            size = self->memSize;

        TlsBlock_141503f10* tls = (TlsBlock_141503f10*)TlsGetValue(DAT_145b02960);
        tls->allocator->unk10(self, size);
    }

    return self;
}
}   // namespace f4m_141503f10

// @f4 0x141503f80
namespace f4m_141503f80 {
extern uint32_t DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint64_t pad00[11];
    hkMemoryAllocator* m_heap;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_pad08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_referenceCount;

    static void operator delete(void* p) {
        hkReferencedObject* obj = static_cast<hkReferencedObject*>(p);
        uint16_t memSize = obj->m_memSizeAndFlags;
        int size = sizeof(hkReferencedObject);
        if (memSize != 0xffff) {
            size = memSize;
        }
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_heap->blockFree(obj, size);
    }
};

// src: PC_PDB_2019 0x141503f80
void* FUN_141503f80(hkReferencedObject* self, unsigned int flags) {
    self->hkBaseObject::~hkBaseObject();
    if (flags & 1) {
        hkReferencedObject::operator delete(self);
    }
    return self;
}
}   // namespace f4m_141503f80

// @f4 0x141503fe0
namespace f4m_141503fe0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141503fe0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141503fe0
