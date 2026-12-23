// src/f4staging/f4blk_1401e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <atomic>
#include <new>

// @f4 0x1401ec030
namespace f4m_1401ec030 {
// src: reasoned name (initializes a handler and copies the settings from another).

extern "C" char DAT_1436dba00[];
extern "C" void* FUN_141b41ca0(void* result);
extern "C" void FUN_141b9a9c0(void* self, const void* other);

struct HandlerSettings
{
    uint8_t m_auPad00[0x40];
};

struct Handler
{
    uint8_t m_auPad00[0x0c];
    int32_t m_i0c;                 // 0x0c
    int32_t m_i10;                 // 0x10
    int32_t m_i14;                 // 0x14
    void* m_p18;                   // 0x18
    uint8_t m_auPad20[0x08];
    void* m_p28;                   // 0x28
    HandlerSettings m_settings;    // 0x30
};

Handler* FUN_1401ec030(Handler* self, const Handler* other)
{
    self->m_i0c = 0;
    self->m_i10 = 0;
    self->m_i14 = 0;
    self->m_p18 = DAT_1436dba00;
    self->m_p28 = 0;
    FUN_141b41ca0(&self->m_settings);
    FUN_141b9a9c0(self, other);
    return self;
}
}   // namespace f4m_1401ec030

// @f4 0x1401ec080
namespace f4m_1401ec080 {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t DAT_1436dba00;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The empty string.  src: reasoned (.data)
extern BSFixedString DAT_145c08f00;

// The flags of a geometry's segments, by segment.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSGeometrySegmentFlagData {
public:
    BSGeometrySegmentFlagData();

    BSTHashMap<&DAT_1436dba00> flags;
    BSFixedString name;
};

// src: modding community (Buffout 4 PDB)
BSGeometrySegmentFlagData::BSGeometrySegmentFlagData() : name(DAT_145c08f00)
{
}
}   // namespace f4m_1401ec080

// @f4 0x1401ec0c0
namespace f4m_1401ec0c0 {
// The engine's interned string; its copy constructor lives in the shared
// symbol map.  src: reasoned name (shared symbol map)
class BSFixedString
{
public:
    void* data;  // 0x00

    __declspec(nothrow) BSFixedString(const BSFixedString& aOther);
};

#pragma pack(push, 4)
// The object being constructed.  src: reasoned name
struct Self
{
    void* m_p0;             // 0x00
    char pad008[0x0c];      // 0x08
    void* m_p14;            // 0x14
    unsigned int m_u1c;     // 0x1c
    void* m_p20;            // 0x20
    char pad028[0x08];      // 0x28
    void* m_p30;            // 0x30
    BSFixedString m_str38;  // 0x38

    Self();
};
#pragma pack(pop)

// The initial vtable and string.  src: reasoned name
extern "C" char DAT_1436dba00[];
extern "C" char DAT_145c08f00[];

// Initialises the object.
// src: reasoned name
Self::Self()
    : m_p0(NULL),
      m_p14(NULL),
      m_u1c(0),
      m_p20(DAT_1436dba00),
      m_p30(NULL),
      m_str38(*(const BSFixedString*)DAT_145c08f00)
{
}
}   // namespace f4m_1401ec0c0

// @f4 0x1401ec110
namespace f4m_1401ec110 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_1401ec390(void*);
void FUN_141b10fc0(void*);
void FUN_141b111f0(Object*);
void FUN_141b11250(Object*);
void FUN_141b41e60(void*);

void FUN_1401ec110(Object* apArg1)
{
    Object2* value13;
    value13 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value11 = apArg1->m0;
        if (apArg1->m10 != 0)
        {
            int value2;
            value2 = apArg1->m10;
            unsigned __int64 cur = (unsigned int)value2;
            Object2* cur2 = (Object2*)(apArg1->m0);
            void* cur3 = (&apArg1->m0->m10);
            do
            {
                FUN_141b41e60((bool*)cur3 + 0x28);
                FUN_1401ec390(cur3);
                if (cur2->m0 != 0)
                {
                    Object3* __restrict value9 = cur2->m0;
                    long count0;
                    count0 = _InterlockedDecrement((long*)&cur2->m0->m8);
                    if (!count0)
                    {
                        value9->vf1();
                    }
                }
                cur2 = (Object2*)((uint8_t*)cur2 + 0x40);
                cur3 = (uint8_t*)cur3 + 0x40;
                cur = cur - 1;
            } while (0 != (cur));
            value11 = cur2;
        }
        FUN_141b111f0(apArg1);
        apArg1->m10 = 0;
        value13 = value11;
    }
    FUN_141b10fc0(&apArg1->m10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_1401ec110

// @f4 0x1401ec1b0
namespace f4m_1401ec1b0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void FUN_1401ecda0(Object* object, bool flag);
void FUN_141b10fc0(uint8_t* field);
void FUN_141b11250(Object* object);

void FUN_1401ec1b0(Object* object)
{
    FUN_1401ecda0(object, true);
    FUN_141b10fc0(&object->unknown010);
    FUN_141b11250(object);
}
}   // namespace f4m_1401ec1b0

// @f4 0x1401ec1e0
namespace f4m_1401ec1e0 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSGeometrySegmentData : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};


// BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>
struct NiPointerBSGeometrySegmentDataArray : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1401ec1e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerBSGeometrySegmentDataArray::FUN_1401ec1e0()
{
    if (data) {
        NiPointer<BSGeometrySegmentData>* items = (NiPointer<BSGeometrySegmentData>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSGeometrySegmentData>();
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1401ec1e0

// @f4 0x1401ec250
namespace f4m_1401ec250 {
// src: PC_PDB_2019 0x1401ec250
// BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32> >::~BSTArray() (Shared/misc/VatsEffectControl.cpp):
// releases the elements, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class NiAVObject : public NiRefObject
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template class BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32> >;
}   // namespace f4m_1401ec250

// @f4 0x1401ec390
namespace f4m_1401ec390 {
struct PoolEntry2;
struct PoolTable2;

void FUN_1401ed3e0(void*, void*);
void FUN_141b41e60(void*);
void FUN_141b0f2e0(uint64_t*, void*, int);
void FUN_141b0f450(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void FUN_1401ec390(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    FUN_1401ed3e0(entry, &entry->unk08);
                    entry->unk10 = 0;
                    FUN_141b41e60(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace f4m_1401ec390

// @f4 0x1401ec4d0
namespace f4m_1401ec4d0 {
struct OwnedObject;

// Allocator instance used for the block and the lock word that guards it.
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};
void FUN_1401e7e60(OwnedObject*);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,void*,int);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_1401ec4d0(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_1401e7e60((OwnedObject*)object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0((uint64_t*)&DAT_1438cc980, object, false);
}
}   // namespace f4m_1401ec4d0

// @f4 0x1401ec530
namespace f4m_1401ec530 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1401ec530(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_1401ec530

// @f4 0x1401ec550
namespace f4m_1401ec550 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_1401ec390(uint64_t);

uint64_t FUN_1401ec550(uint64_t arg1)
{
    FUN_141b41e60((arg1 + 0x30));
    return FUN_1401ec390(arg1 + 0x8);
}
}   // namespace f4m_1401ec550

// @f4 0x1401ec570
namespace f4m_1401ec570 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_1401ec390(uint64_t);
class DispatchInterface1401ec570_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1401ec570(uint64_t arg1)
{
    FUN_141b41e60((arg1 + 0x38));
    const uint64_t callResult2 = FUN_1401ec390(arg1 + 0x10);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value3 == 0) {
        return callResult2;
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return callResult2;
    }
    return reinterpret_cast<DispatchInterface1401ec570_31*>(value3)->Invoke();
}
}   // namespace f4m_1401ec570

// @f4 0x1401ec5c0
namespace f4m_1401ec5c0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1401ec5c0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1401ec5c0

// @f4 0x1401ec790
namespace f4m_1401ec790 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1401ec790(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401ec790

// @f4 0x1401ec7e0
namespace f4m_1401ec7e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1401ec7e0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1401ec7e0

// @f4 0x1401ec850
namespace f4m_1401ec850 {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void FUN_1401e7e60(void* ptr);
void FUN_141b0f450(void* tracker, void* state);
void FUN_141b0f2e0(void* tracker, void* ptr, void* tag);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct RefCounted {
    long refCount;
};

struct ManagedPointer {
    RefCounted* object;

    ManagedPointer* FUN_1401ec850(unsigned int flags);
};

ManagedPointer* ManagedPointer::FUN_1401ec850(unsigned int flags) {
    RefCounted* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            FUN_1401e7e60(object);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1401ec850

// @f4 0x1401ec8f0
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1401ec8f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_1401ec8f0(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1401ec8f0
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1401ec960
namespace f4m_1401ec960 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    unsigned char m38; // +0x38
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1401ec390(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*, int);

void* FUN_1401ec960(Object* apArg1, int apArg2)
{
    FUN_141b41e60(&apArg1->m38, apArg2);
    FUN_1401ec390(&apArg1->m10);
    if (apArg1->m0 != 0)
    {
        Object2* value3 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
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
}   // namespace f4m_1401ec960

// @f4 0x1401ec9e0
namespace f4m_1401ec9e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401e7e60(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401ec9e0(void* object, uint32_t flags)
{
    FUN_1401e7e60(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401ec9e0

// @f4 0x1401ecaf0
namespace f4m_1401ecaf0 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class VatsEffectTarget : public BSIntrusiveRefCounted {
};

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> VatsEffectTargetPtr;

// BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct VatsEffectTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const VatsEffectTargetPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t VatsEffectTargetPtrArray::Add(const VatsEffectTargetPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(VatsEffectTargetPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<VatsEffectTargetPtr*>(data)[index]) VatsEffectTargetPtr(item);
    }
    return index;
}
}   // namespace f4m_1401ecaf0

// @f4 0x1401ecb60
namespace f4m_1401ecb60 {
// src: PC_PDB_2019 0x1401ecb60
// BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32> >::Add: appends one reference to the array and
// returns its index, or 0xFFFFFFFF when the array could not grow.

// A reference-counted engine object: the count follows the vtable pointer.
class NiRefObject
{
public:
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    uint32_t m_uiRefCount;   // 0x08
};

class NiAVObject : public NiRefObject
{
};

// The engine's reference-counting pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& rhs)
    {
        m_pObject = rhs.m_pObject;
        T* pObject = rhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
        return *this;
    }

    T* m_pObject;   // 0x00
};

// The block a BSTArray draws its elements from: the count at +0 carries a flag in its top bit that says the
// elements sit in the 32-byte inline buffer at +8 instead of in a heap block.
template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCount() const { return m_uiCount & 0x7FFFFFFF; }

    void* GetData()
    {
        if (m_uiCount & 0x80000000)
            return m_inlineData;
        return m_pData;
    }

    uint32_t m_uiCount;      // 0x00
    uint32_t m_uiUnknown04;  // 0x04
    union
    {
        void* m_pData;             // 0x08
        char m_inlineData[SIZE];   // 0x08
    };
};

// The engine's dynamic array: the allocator's state comes first, the element count after it.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aValue);
};

template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(const T& aValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = BSTArrayBase::AddUninitialized(functor, GetCount(), sizeof(T));
    if (index != 0xFFFFFFFF)
    {
        T* pItem = &static_cast<T*>(GetData())[index];
        if (pItem)
            *pItem = aValue;
    }
    return index;
}

template class BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32> >;
}   // namespace f4m_1401ecb60

// @f4 0x1401ecbf0
namespace f4m_1401ecbf0 {
struct VatsEffectTarget_GeometrySegmentState;  // VatsEffectTarget::GeometrySegmentState

// BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>
struct VatsEffectTarget_GeometrySegmentStateArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VatsEffectTarget_GeometrySegmentStateArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(VatsEffectTarget::GeometrySegmentState) */);
}
}   // namespace f4m_1401ecbf0

// @f4 0x1401ecc30
namespace f4m_1401ecc30 {
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1401ecc30

// @f4 0x1401ecc70
namespace f4m_1401ecc70 {
struct NiPointerBSGeometrySegmentData;  // NiPointer<BSGeometrySegmentData>
class ScrapHeap;

// BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>
struct NiPointerBSGeometrySegmentDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSGeometrySegmentDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSGeometrySegmentData>) */);
}
}   // namespace f4m_1401ecc70

// @f4 0x1401eccb0
namespace f4m_1401eccb0 {
struct NiPointerNiAVObject;  // NiPointer<NiAVObject>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>
struct NiPointerNiAVObjectArraySmall32 : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiAVObjectArraySmall32::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiAVObject>) */);
}
}   // namespace f4m_1401eccb0

// @f4 0x1401eccf0
namespace f4m_1401eccf0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_1401eccf0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 32); }
}   // namespace f4m_1401eccf0

// @f4 0x1401ecd00
namespace f4m_1401ecd00 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_1401ecd00(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0x20);
}
}   // namespace f4m_1401ecd00

// @f4 0x1401ecd10
namespace f4m_1401ecd10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_1401ec390(void*);
void FUN_141b111f0(Object*);
void FUN_141b41e60(void*);

void FUN_1401ecd10(Object* apArg1, unsigned char apArg2)
{
    Object2* value13 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value11 = apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            void* value3 = &apArg1->m0->m10;
            Object2* cur = (Object2*)value;
            void* cur2 = value3;
            unsigned __int64 cur3 = (unsigned int)value2;
            do
            {
                FUN_141b41e60((uint8_t*)cur2 + 0x28);
                FUN_1401ec390(cur2);
                Object3* hoist0 = cur->m0;
                if (hoist0 != 0)
                {
                    Object3* value9 = hoist0;
                    long fc_t1 = _InterlockedDecrement ( ( long * ) & cur -> m0 -> m8 ) ;
                    if ( fc_t1 == 0 ) {
                        value9->vf1();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x40);
                cur2 = (uint8_t*)cur2 + 0x40;
                cur3 = cur3 - 1;
            } while ((cur3) != 0);
            value11 = cur;
        }
        if (apArg2 != 0)
        {
            FUN_141b111f0(apArg1);
        }
        apArg1->m10 = 0;
        value13 = value11;
    }
}
}   // namespace f4m_1401ecd10

// @f4 0x1401ecda0
namespace f4m_1401ecda0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// An object with an intrusive reference count at 0x00.
struct Counted_1401ecda0
{
    void FUN_1401e7e60(); // destructor

    volatile long refCount; // 0x00
};

// A heap array of counted pointers.
struct Array_1401ecda0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_1401ecda0(bool freeMemory);
};

// Releases every element, then empties the array (and frees its storage when asked).
void Array_1401ecda0::FUN_1401ecda0(bool freeMemory)
{
    Counted_1401ecda0** items = static_cast<Counted_1401ecda0**>(data);
    if (items)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                Counted_1401ecda0* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0)
                {
                    item->FUN_1401e7e60();
                    FUN_141b0f2e0(&MemoryManager::GetSingleton(), item, false);
                }
                ++items;
            } while (--remaining);
        }
        if (freeMemory)
        {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401ecda0

// @f4 0x1401ece50
namespace f4m_1401ece50 {
struct RefCountedObject {
    virtual void DeleteThis();
    virtual void DeleteThisWithFlag();
    uint32_t refCount;

    uint32_t DecRefCount()
    {
        uint32_t count = static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&refCount)));
        if (count == 0) {
            DeleteThisWithFlag();
        }
        return count;
    }
};

struct RefCountedArray {
    uint64_t field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b114b0(void*);

void FUN_1401ece50(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object) {
                    object->DecRefCount();
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            FUN_141b114b0(array);
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_1401ece50

// @f4 0x1401eced0
namespace f4m_1401eced0 {
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    bool IsLocal() const { return (capacity >> 31) != 0; }

    uint32_t capacity;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* GetData() { return IsLocal() ? (void*)local : heap; }

    union {
        void* heap;
        char local[N];
    };
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiPointerNiAVObject {
public:
    ~NiPointerNiAVObject() throw()
    {
        NiAVObject* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    NiAVObject* object;
};

class SmallArray : public BSTSmallArrayHeapAllocator<32>, public BSTArrayBase {
public:
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x1401eced0
void SmallArray::Clear(bool abFreeMemory)
{
    NiPointerNiAVObject* data = (NiPointerNiAVObject*)GetData();
    if (data) {
        uint32_t count = size;
        NiPointerNiAVObject* it = (NiPointerNiAVObject*)GetData();
        if (count) {
            size_t n = count;
            do {
                it->~NiPointerNiAVObject();
                ++it;
                --n;
            } while (n);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1401eced0

// @f4 0x1401ecf90
namespace f4m_1401ecf90 {
class NiAVObject;
template<class T> struct NiPointer {
    T* ptr;
    NiPointer() : ptr(0) {}
};

class BSFixedString;
extern void FUN_141b41d70(BSFixedString*, const BSFixedString&) throw();
class BSFixedString {
    const char* entry;
public:
    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, other); }
};
extern const BSFixedString DAT_145c08f00;
extern const unsigned char DAT_1436dba00;
struct SegmentMap {
    unsigned allocatorState;
    unsigned capacity, freeCount, freeOffset;
    const void* sentinel;
    void* allocator;
    void* entries;
    SegmentMap() : capacity(0), freeCount(0), freeOffset(0), sentinel(&DAT_1436dba00), entries(0) {}
};

struct NamedSegment {
    unsigned char state[8];
    SegmentMap segment;
    BSFixedString name;
    NamedSegment() : name(DAT_145c08f00) {}
};

class VatsEffectTarget {
public:
    struct GeometrySegmentState {
        NiPointer<NiAVObject> geometry;
        NamedSegment segment;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1401ecf90
void BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount) {
    VatsEffectTarget::GeometrySegmentState* next = static_cast<VatsEffectTarget::GeometrySegmentState*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) VatsEffectTarget::GeometrySegmentState;
}
}   // namespace f4m_1401ecf90
