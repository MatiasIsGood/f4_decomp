// src/f4staging/f4blk_141da0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <new>

// @f4 0x141da9030
namespace f4m_141da9030 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};


void FUN_1414b0180(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* FUN_141da9030(Object2* apArg1, Object* apArg2)
{
    FUN_1414b0180(apArg1, apArg2);
    FUN_1414b0180(&apArg1->m8, &apArg2->m8);
    if (apArg2->m10 != 0)
    {
        HkAddReference(apArg2->m10);
    }
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_141da9030

// @f4 0x141da90d0
namespace f4m_141da90d0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141da90d0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141da90d0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141da90d0

// @f4 0x141da9100
namespace f4m_141da9100 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141da9100();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141da9100()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141da9100

// @f4 0x141da9130
namespace f4m_141da9130 {
void FUN_141da9d20(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_141da9130(void* apArg1)
{
    FUN_141da9d20(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_141da9130

// @f4 0x141da9160
namespace f4m_141da9160 {
// A BSTArray of Havok reference-counted pointers (hkRefPtr): its clear() drops each
// element's 16-bit reference count and calls the object's deleteThis when it reaches zero.
// src: reasoned name (element release pattern of hkReferencedObject)
struct HkRefPtrArray
{
    ~HkRefPtrArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

void FUN_141da9dd0(HkRefPtrArray* array, bool freeMemory);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

HkRefPtrArray::~HkRefPtrArray()
{
    FUN_141da9dd0(this, true);
    FUN_141b10fc0(&base);
    FUN_141b11250(&allocator);
}
}   // namespace f4m_141da9160

// @f4 0x141da91c0
namespace f4m_141da91c0 {
extern "C" {
void __fastcall FUN_141b138c0(void* q, void* page);
void __fastcall FUN_141b114b0(void* alloc);
void __fastcall FUN_141b10fc0(void* base);
void __fastcall FUN_141b13890(void* q);
}

struct MeshItem {
    uint64_t f00;
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad1c;
    uint32_t size;
    uint32_t pad24;
    __forceinline ~MeshItem() {
        if (data) {
            FUN_141b114b0(&scrapHeap);
            size = 0;
        }
        FUN_141b10fc0(&size);
    }
};
struct MeshPage {
    MeshItem items[32];
    MeshPage* next;
};
struct MeshArena {
    uint64_t unk00;
    MeshPage* head;
    MeshPage** tailNext;
    MeshPage* tail;
    MeshPage* freeList;
    MeshItem* headPtr;
    MeshItem* curItem;
    uint32_t count;
    void PopFrontPage(MeshPage* cur, MeshPage* next) {
        if (cur == tail) {
            headPtr = 0; curItem = 0; tailNext = &head; tail = 0;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }
    // src: PC_PDB_2019 0x141da91c0
    ~MeshArena();
};
MeshArena::~MeshArena() {
    while (count != 0) {
        curItem->~MeshItem();
        MeshPage* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != 0) {
        PopFrontPage(head, head->next);
    }
    tail = 0; headPtr = 0; curItem = 0; tailNext = &head;
    while (freeList != 0) {
        MeshPage* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_141da91c0

// @f4 0x141da9320
namespace f4m_141da9320 {
// Releases a handle: clears its second word, then, when the object is live (upper half of its count word set),
// atomically decrements the 16-bit reference count in the low half of +8 and destroys the object (virtual slot 3)
// when it reaches zero; finally clears the object pointer. Real names unknown.

class Counted141da9320
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Destroy();   // slot 3

    bool DecRef() throw()
    {
        long oldValue, newValue;
        do {
            oldValue = refCount;
            newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
        } while (_InterlockedCompareExchange(&refCount, newValue, oldValue) != oldValue);
        return (uint16_t)newValue == 0;
    }

    union
    {
        volatile long refCount;   // 08: low 16 bits count, high 16 bits live marker
        struct
        {
            uint16_t count;       // 08
            uint16_t live;        // 0a
        };
    };
};

struct CountedPtr141da9320
{
    void Reset() throw()
    {
        Counted141da9320* p = object;
        if (p && p->live != 0) {
            if (p->DecRef())
                p->Destroy();
        }
        object = 0;
    }

    Counted141da9320* object;   // 00
};

struct Handle141da9320
{
    void Release();

    CountedPtr141da9320 ptr;    // 00
    void* extra;                // 08
};

void Handle141da9320::Release()
{
    extra = 0;
    ptr.Reset();
}
}   // namespace f4m_141da9320

// @f4 0x141da9400
namespace f4m_141da9400 {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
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
}   // namespace f4m_141da9400

// @f4 0x141da9460
namespace f4m_141da9460 {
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

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_141da9460(SharedObject** slot)
{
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
    *slot = nullptr;
}
}   // namespace f4m_141da9460

// @f4 0x141da94c0
namespace f4m_141da94c0 {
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

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_141da94c0(SharedObject** slot)
{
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
    *slot = nullptr;
}
}   // namespace f4m_141da94c0

// @f4 0x141da9520
namespace f4m_141da9520 {
struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
};
void FUN_141da91c0(void* apThis);
extern void* DAT_142c4a7c0[];

void FUN_141da9520(Object* apThis)
{
	FUN_141da91c0(&apThis->k28);
	apThis->pVtable = DAT_142c4a7c0;
}
}   // namespace f4m_141da9520

// @f4 0x141da9560
namespace f4m_141da9560 {
extern "C" {
    void FUN_141b114b0(void* param);
    void FUN_141b10fc0(void* param);
}

struct TargetObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t field_18;
};

void FUN_141da9560(TargetObject* self) {
    TargetObject* sub_obj = reinterpret_cast<TargetObject*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->field_10 != 0) {
        FUN_141b114b0(sub_obj);
        sub_obj->field_18 = 0;
    }

    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}
}   // namespace f4m_141da9560

// @f4 0x141da95e0
namespace f4m_141da95e0 {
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

void FUN_141da95e0(SharedObject** slot, SharedObject* object)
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
}   // namespace f4m_141da95e0

// @f4 0x141da9670
namespace f4m_141da9670 {
// A reference-counted object with a packed 32-bit word: the low half is the
// reference count and the high half is a lock/flag word.
struct RefCountedObject {
    void* vtable;            // 0x00
    uint16_t refCount;       // 0x08
    uint16_t refFlags;       // 0x0a
};

struct RefHandle {
    RefCountedObject* object; // 0x00

    // src: reasoned name from interlocked intrusive-refcount reassignment
    void assign(const RefHandle& other);
};

static uint32_t adjustRefCount(RefCountedObject* object, uint32_t delta)
{
    uint32_t* word = (uint32_t*)&object->refCount;
    uint32_t old;
    uint32_t next;
    for (;;) {
        old = *word;
        next = (old & 0xFFFF0000u) | ((old + delta) & 0xFFFFu);
        if (_InterlockedCompareExchange((long*)word, (long)next, (long)old) == (long)old)
            break;
    }
    return next;
}

void RefHandle::assign(const RefHandle& other)
{
    RefHandle* self = this;
    RefCountedObject* incoming = other.object;
    if (incoming && incoming->refFlags)
        adjustRefCount(incoming, 1u);

    RefCountedObject* previous = self->object;
    if (previous && previous->refFlags) {
        uint32_t left = adjustRefCount(previous, 0xFFFFFFFFu);
        if ((uint16_t)left == 0) {
            void** vt = (void**)previous->vtable;
            ((void (__fastcall*)(RefCountedObject*))vt[3])(previous);
        }
    }
    self->object = other.object;
}
}   // namespace f4m_141da9670

// @f4 0x141da9850
namespace f4m_141da9850 {
void FUN_141daa820(void* apThis, void* apA, void* apB);

int FUN_141da9850(char** apThis, void* apA)
{
	FUN_141daa820(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace f4m_141da9850

// @f4 0x141da9870
namespace f4m_141da9870 {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void FUN_141daa820(uint8_t* field, void* source, void* other);

int FUN_141da9870(Outer* object, void* source)
{
    Inner* inner = object->unknown000;
    FUN_141daa820(&inner->unknown000->unknown008, source, source);
    return 1;
}
}   // namespace f4m_141da9870

// @f4 0x141da98b0
namespace f4m_141da98b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141da9320(void*, int);

void* FUN_141da98b0(void* apArg1, int apArg2)
{
    FUN_141da9320(apArg1, apArg2);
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
}   // namespace f4m_141da98b0

// @f4 0x141da9910
namespace f4m_141da9910 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141da9910 {
    hkRefPtr_141da9910& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_141da9910& hkRefPtr_141da9910::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_141da9910

// @f4 0x141da9980
namespace f4m_141da9980 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141da9980 {
    hkRefPtr_141da9980& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_141da9980& hkRefPtr_141da9980::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_141da9980

// @f4 0x141da99f0
namespace f4m_141da99f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141da6720(void*, int);

void* FUN_141da99f0(void* apArg1, int apArg2)
{
    FUN_141da6720(apArg1, apArg2);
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
}   // namespace f4m_141da99f0

// @f4 0x141da9a50
namespace f4m_141da9a50 {
// src: PC_PDB_2019 0x141da9a50

extern "C" {
    extern char DAT_1438cc980[];        // cbuffer
    extern unsigned int DAT_1438cce00;  // uiinitFence
    void FUN_141b0f450(char*, unsigned int*);     // MemoryManager::UpdateInitState
    void FUN_141b0f2e0(char*, void*, bool);       // MemoryManager::Deallocate
    void FUN_141b114b0(void*);                    // BSScrapArrayAllocator::Deallocate
    void FUN_141b10fc0(void*);                    // BSTArrayBase::~BSTArrayBase
}

// The allocator subobject of BSScrapArray<T>.
typedef struct {
    void* scrapHeap;
    void* data;
    unsigned int capacity;
} BSScrapArrayAllocatorData;

// The array object: allocator at +0, BSTArrayBase (size) at +0x10.
typedef struct {
    BSScrapArrayAllocatorData alloc;
    unsigned int size;
} ScrapArrayData;

// BSClothUtils::BSInstantiationUtil::Mesh: pName at +0, SectionA at +8.
class Mesh {
public:
    char* pName;
    ScrapArrayData SectionA;
};

extern "C" void* FUN_141da9a50(Mesh* pArray, unsigned int uiFlags)
{
    unsigned int* pSize = &pArray->SectionA.size;
    if (pArray->SectionA.alloc.data != 0) {
        FUN_141b114b0(&pArray->SectionA.alloc);
        *pSize = 0;
    }
    FUN_141b10fc0(pSize);

    if (uiFlags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pArray, false);
    }
    return pArray;
}
}   // namespace f4m_141da9a50

// @f4 0x141da9ad0
namespace f4m_141da9ad0 {
// Reference-counted base of the Havok objects held by the array.  src: Havok 2014.1.0 SDK
class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    void addReference() const;

    int getMemorySizeAndFlags() const
    {
        return (m_memSizeAndRefCount >> 16) & 0xFFFF;
    }

    uint32_t m_memSizeAndRefCount;
};

inline void hkReferencedObject::addReference() const
{
    if (getMemorySizeAndFlags() != 0)
    {
        uint32_t* address = const_cast<uint32_t*>(&m_memSizeAndRefCount);
        uint32_t oldValue;
        uint32_t newValue;
        do
        {
            oldValue = *address;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) + 1) & 0xFFFF);
        }
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(address), static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
    }
}

// Smart pointer that adds a reference to the object it copies.  src: Havok 2014.1.0 SDK
template <class T>
class hkRefPtr
{
public:
    hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

struct ArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_141da9ad0(ArrayStorage* array, const hkRefPtr<hkReferencedObject>& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(hkRefPtr<hkReferencedObject>));
    if (index != static_cast<uint32_t>(-1))
    {
        hkRefPtr<hkReferencedObject>* slot = static_cast<hkRefPtr<hkReferencedObject>*>(array->allocator.data) + index;
        if (slot)
        {
            new (slot) hkRefPtr<hkReferencedObject>(value);
        }
    }
    return index;
}
}   // namespace f4m_141da9ad0

// @f4 0x141da9b70
namespace f4m_141da9b70 {
struct HkRefPtrHclClothData;  // hkRefPtr<hclClothData>

// BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>
struct HkRefPtrHclClothDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HkRefPtrHclClothDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(hkRefPtr<hclClothData>) */);
}
}   // namespace f4m_141da9b70

// @f4 0x141da9bb0
namespace f4m_141da9bb0 {
struct HkRefPtrHclClothInstance;  // hkRefPtr<hclClothInstance>

// BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>
struct HkRefPtrHclClothInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HkRefPtrHclClothInstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(hkRefPtr<hclClothInstance>) */);
}
}   // namespace f4m_141da9bb0

// @f4 0x141da9bf0
namespace f4m_141da9bf0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141da9bf0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141da9bf0

// @f4 0x141da9c40
namespace f4m_141da9c40 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_141da9c40(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141da9c40

// @f4 0x141da9cf0
namespace f4m_141da9cf0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_141da9cf0(bool enable);
};

void NiCamera::FUN_141da9cf0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141da9cf0

// @f4 0x141da9d20
namespace f4m_141da9d20 {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();

    void DecRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue - 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct RefCountedArray_141da9d20 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141da9d20(RefCountedArray_141da9d20* array, bool freeMemory)
{
    RefCountedObject** item = static_cast<RefCountedObject**>(array->allocator.data);
    if (item) {
        uint32_t size = array->base.size;
        for (uint32_t i = 0; i < size; ++i) {
            RefCountedObject* object = *item;
            if (object && (uint16_t)(object->refCount >> 16) != 0) {
                object->DecRef();
            }
            *item = 0;
            ++item;
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_141da9d20

// @f4 0x141da9dd0
namespace f4m_141da9dd0 {
// A reference-counted element: slot 3 destroys it, and the low word of the
// state field is the count with the flag word above it.  src: reasoned name
struct Element {
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Destroy();

    union {
        volatile long state;
        struct {
            short refcount;  // +0x08
            short flags;     // +0x0a
        };
    };
};

// The array of element pointers.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// Releases every element and optionally frees the block.  src: reasoned name
void ReleaseAll(ElementArray* self, bool deallocate)
{
    if (self->allocator.data != NULL) {
        if (self->base.size != 0) {
            size_t count = self->base.size;
            Element** cursor = (Element**)self->allocator.data;
            do {
                Element* element = *cursor;
                if (element != NULL && element->flags != 0) {
                    long old;
                    for (;;) {
                        old = element->state;
                        long next = (old & ~0xFFFFL) | ((old - 1) & 0xFFFFL);
                        if (_InterlockedCompareExchange(&element->state, next, old) == old) {
                            if ((short)next == 0)
                                element->Destroy();
                            break;
                        }
                    }
                }
                *cursor = NULL;
                ++cursor;
            } while (--count != 0);
        }

        if (deallocate)
            self->allocator.Deallocate();

        self->base.size = 0;
    }
}
}   // namespace f4m_141da9dd0

// @f4 0x141da9e80
namespace f4m_141da9e80 {
extern "C" {
void __fastcall FUN_141b138c0(void* q, void* page);
void __fastcall FUN_141b114b0(void* alloc);
void __fastcall FUN_141b10fc0(void* base);
}

struct MeshItem {
    uint64_t f00;
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad1c;
    uint32_t size;
    uint32_t pad24;
    __forceinline ~MeshItem() {
        if (data) {
            FUN_141b114b0(&scrapHeap);
            size = 0;
        }
        FUN_141b10fc0(&size);
    }
};
struct MeshPage {
    MeshItem items[32];
    MeshPage* next;
};
struct MeshArena {
    uint64_t unk00;
    MeshPage* head;
    MeshPage** tailNext;
    MeshPage* tail;
    MeshPage* freeList;
    MeshItem* headPtr;
    MeshItem* curItem;
    uint32_t count;
    void PopFrontPage(MeshPage* cur, MeshPage* next, bool freePages) {
        if (cur == tail) {
            headPtr = 0; curItem = 0; tailNext = &head; tail = 0;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList; freeList = head;
        }
        head = next;
    }
    // src: PC_PDB_2019 0x141da9e80
    void Clear(bool freePages);
};
void MeshArena::Clear(bool freePages) {
    while (count != 0) {
        curItem->~MeshItem();
        MeshPage* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != 0) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = 0; headPtr = 0; curItem = 0; tailNext = &head;
    if (freePages) {
        while (freeList != 0) {
            MeshPage* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_141da9e80
