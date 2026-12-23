// src/f4staging/f4blk_141c10000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c10060
namespace f4m_141c10060 {
// NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence>>> (Gamebryo array: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiPointer_NiControllerSequence {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence>>> (src: RTTI)
extern const void* const DAT_142e1c3c0[];
// NiTNewInterface allocation (count elements)
void* FUN_141c10b30(size_t count);

// src: RTTI: constructor of NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence>>>(maxSize, growBy)
NiTArray_NiPointer_NiControllerSequence* ConstructNiTArray_NiPointer_NiControllerSequence(NiTArray_NiPointer_NiControllerSequence* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e1c3c0;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141c10b30(maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141c10060

// @f4 0x141c100b0
namespace f4m_141c100b0 {
// NiTObjectArray<NiPointer<NiControllerSequence>>::NiTObjectArray(maxSize, growBy)
// src: RTTI (vtables of NiTArray / NiTObjectArray for NiPointer<NiControllerSequence>)

class NiControllerSequence;

template <class T> class NiPointer
{
public:
    T* m_pObject;
};

template <class T> class NiTNewInterface
{
public:
    // Allocate(uiNumElements): new T[uiNumElements], one out-of-line copy per element type
    static T* FUN_141c10b30(unsigned int uiNumElements);
};

template <class T, class TAlloc> class NiTArray
{
public:
    NiTArray(unsigned short maxSize, unsigned short growBy)
    {
        m_usMaxSize = maxSize;
        m_usGrowBy = growBy;
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
            m_pBase = TAlloc::FUN_141c10b30(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray() {}

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
public:
    NiTObjectArray(unsigned short maxSize, unsigned short growBy)
        : NiTArray<T, NiTNewInterface<T> >(maxSize, growBy)
    {
    }
    virtual ~NiTObjectArray() {}
};

template NiTObjectArray<NiPointer<NiControllerSequence> >::NiTObjectArray(unsigned short, unsigned short);
}   // namespace f4m_141c100b0

// @f4 0x141c10110
namespace f4m_141c10110 {
void* FUN_141c10b30(uint32_t count);

// A buffer of count slots, allocated up front.  src: reasoned name
class SlotBuffer {
public:
    SlotBuffer(uint32_t count);

    void* data;
    uint32_t capacity;
    uint32_t size;
};

SlotBuffer::SlotBuffer(uint32_t count) {
    if (count) {
        data = FUN_141c10b30(count);
    } else {
        data = 0;
    }
    capacity = count;
    size = 0;
}
}   // namespace f4m_141c10110

// @f4 0x141c10150
namespace f4m_141c10150 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
};

unsigned __int64 FUN_141b3d6c0(unsigned __int64);

Object* FUN_141c10150(Object* apThis, unsigned int auiArg1)
{
	if ((unsigned int)auiArg1)
	{
	unsigned __int64 r0 = FUN_141b3d6c0((unsigned __int64)((unsigned int)auiArg1) << 3);
	apThis->u0 = r0;
	}
	else
	{
	apThis->u0 = 0;
	}
	apThis->u8 = (unsigned int)auiArg1;
	apThis->uc = 0;
	return apThis;
}
}   // namespace f4m_141c10150

// @f4 0x141c101a0
namespace f4m_141c101a0 {
// Allocates a raw byte block; returns its base address.
extern "C" void* FUN_141b3d6c0(uint64_t byteCount);

// A dynamically sized array: a pointer to its storage followed by its capacity and element count.
struct ArrayStorage {
    void* data;          // +0x00
    uint32_t capacity;   // +0x08
    uint32_t size;       // +0x0c
};

// Initialises an array with room for count eight-byte elements.  src: layout shared with BSTArray.
ArrayStorage* FUN_141c101a0(ArrayStorage* self, uint32_t count) {
    if (count)
        self->data = FUN_141b3d6c0((uint64_t)count * 8);
    else
        self->data = 0;
    self->capacity = count;
    self->size = 0;
    return self;
}
}   // namespace f4m_141c101a0

// @f4 0x141c101f0
namespace f4m_141c101f0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
};

unsigned __int64 FUN_141c10b30(unsigned int);

Object* FUN_141c101f0(Object* apThis, unsigned int auiArg1)
{
	if ((unsigned int)auiArg1)
	{
	unsigned __int64 r0 = FUN_141c10b30((unsigned int)auiArg1);
	unsigned __int64 v0 = r0;
	apThis->u0 = v0;
	}
	else
	{
	apThis->u0 = 0;
	}
	apThis->u8 = (unsigned int)auiArg1;
	apThis->uc = 0;
	return apThis;
}
}   // namespace f4m_141c101f0

// @f4 0x141c102b0
namespace f4m_141c102b0 {
// One chained hash-table slot.
struct HashEntry
{
    void* key;        // 00
    void* value;      // 08
    HashEntry* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable
{
    int unk00;
    uint32_t count;    // 04
    uint32_t limit;    // 08
    uint32_t unk0C;    // 0C
    void* end;         // 10
    int unk18;
    HashEntry* buckets;  // 20
};

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141c11240(HashEntry* entry, void** value);
void FUN_141b41e60(HashEntry* entry);
void FUN_141b0f450(void* global, void* flag);
void FUN_141b0f2e0(void* global, void* block, int mode);

// Releases every node of the table and frees its bucket array.
void FUN_141c102b0(HashTable* table)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                FUN_141c11240(entry, &entry->value);
                entry->next = 0;
                FUN_141b41e60(entry);
            }
            ++entry;
        }
        entry = table->buckets;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, entry, 0);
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
}   // namespace f4m_141c102b0

// @f4 0x141c10480
namespace f4m_141c10480 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

void FUN_141b41ed0();

Object* FUN_141c10480(Object* apThis, Arg1* apArg1)
{
	FUN_141b41ed0();
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	return apThis;
}
}   // namespace f4m_141c10480

// @f4 0x141c104c0
namespace f4m_141c104c0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141c104c0(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_141c104c0

// @f4 0x141c10500
namespace f4m_141c10500 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141c10500(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c10500

// @f4 0x141c10640
namespace f4m_141c10640 {
// src: PC_PDB_2019 0x14282c700

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* FUN_141c10640(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_141c10640

// @f4 0x141c10730
namespace f4m_141c10730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_141c10730(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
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
}   // namespace f4m_141c10730

// @f4 0x141c10790
namespace f4m_141c10790 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e1c3c0;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141c10ee0(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141c10790(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e1c3c0;
    FUN_141c10ee0(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c10790

// @f4 0x141c10800
namespace f4m_141c10800 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e1c3c0;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141c10ee0(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141c10800(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e1c3c0;
    FUN_141c10ee0(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c10800

// @f4 0x141c10870
namespace f4m_141c10870 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c26e30(void*, int);

void* FUN_141c10870(void* apArg1, int apArg2)
{
    FUN_141c26e30(apArg1, apArg2);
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
}   // namespace f4m_141c10870

// @f4 0x141c108d0
namespace f4m_141c108d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c0cb20(void*, int);

void* FUN_141c108d0(void* apArg1, int apArg2)
{
    FUN_141c0cb20(apArg1, apArg2);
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
}   // namespace f4m_141c108d0

// @f4 0x141c10940
namespace f4m_141c10940 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    Object5* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1(void*);
    int m8; // +0x8
};


void FUN_141c11260(Object*, int);

void FUN_141c10940(Object* apArg1, Object3* apArg2)
{
    if (apArg1->mc == apArg1->m8)
    {
        FUN_141c11260(apArg1, apArg1->m8 ? apArg1->m8 + apArg1->m8 : 1);
    }
    Object2* value4 = (Object2*)((int8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)apArg1->mc) * 8);
    auto t1 = apArg1->mc;
    apArg1->mc = t1 + 1;
    if ((void*)value4->m0 != (void*)apArg2->m0)
    {
        Object5* value8;
        void* value7 = (&apArg2->m0)[0];

        value8 = value4->m0;
        if (apArg2->m0 != 0)
        {
            void* value5 = value4->m0;
            void* value6 = apArg2->m0;
            _InterlockedIncrement((long*)&apArg2->m0->m8);
            value7 = value6;
            value8 = (Object5*)value5;
        }
        value4->m0 = (Object5*)value7;
        if (0 != value8)
        {
            unsigned long count0 = _InterlockedDecrement((long*)&value8->m8);
            if (count0 == 0)
            {
                value8->vf1(value4);
            }
        }
    }
}
}   // namespace f4m_141c10940

// @f4 0x141c109b0
namespace f4m_141c109b0 {
class NiControllerSequence {
public:
    virtual void Unk0();
    virtual void Delete();

    volatile long m_uiRefCount;
};

template <class T> class NiPointer {
public:
    T* m_pObject;
};

template <class T> class NiTNewInterface {};

// src: PC_PDB_2019 0x141c109b0
template <class T, class Alloc>
class NiTArray {
public:
    virtual void Unk00() {}

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;

    unsigned int AddLastEmpty(const T& element);
    void SetAt(unsigned int index, const T& element);
    void SetSize(unsigned int size);
};

// src: PC_PDB_2019 0x141c109b0
template <class T, class Alloc>
unsigned int NiTArray<T, Alloc>::AddLastEmpty(const T& element)
{
    bool bNull = element.m_pObject == 0;
    if (bNull & bNull)
        return (unsigned int)-1;

    if (m_usESize < m_usSize)
    {
        short index = (short)m_usSize;
        for (short i = (short)m_usSize - 1; i >= 0; i--)
        {
            bool bEmpty = m_pBase[i].m_pObject == 0;
            if (bEmpty & bEmpty)
                index = i;
            else if (index != m_usSize)
                break;
        }

        if (index != m_usSize)
        {
            NiControllerSequence** slot = &m_pBase[index].m_pObject;
            NiControllerSequence* oldObject = *slot;
            NiControllerSequence* newObject = element.m_pObject;
            if (oldObject != newObject)
            {
                if (newObject)
                    _InterlockedIncrement(&newObject->m_uiRefCount);
                *slot = newObject;
                if (oldObject)
                {
                    long count0 = _InterlockedDecrement(&oldObject->m_uiRefCount);
                    if (count0 == 0)
                        oldObject->Delete();
                }
            }
            ++m_usESize;
            return (unsigned int)index;
        }
    }

    unsigned int result = (unsigned int)m_usSize;
    if (result >= (unsigned int)m_usMaxSize)
        SetSize(result + m_usGrowBy);
    SetAt(result, element);
    return result;
}

template unsigned int NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence> > >::AddLastEmpty(const NiPointer<NiControllerSequence>& element);
}   // namespace f4m_141c109b0

// @f4 0x141c10ad0
namespace f4m_141c10ad0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141c10ad0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141c10ad0

// @f4 0x141c10c50
namespace f4m_141c10c50 {
// Resolve the name argument.
void* FUN_141b41fe0(void* name);
// The worker.
void FUN_141c15860(void* first, void* second, float scale, void* resolved, int32_t mode, float a, float b, void* extra);

// Forward to FUN_141c15860, resolving the name first (the first argument is unused).
void FUN_141c10c50(void* unused, void* first, void* second, float scale, void* name, int32_t mode, float a, float b, void* extra)
{
    void* resolved = FUN_141b41fe0(name);
    FUN_141c15860(first, second, scale, resolved, mode, a, b, extra);
}
}   // namespace f4m_141c10c50

// @f4 0x141c10e40
namespace f4m_141c10e40 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_141c10e40(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_141c10e40

// @f4 0x141c10e90
namespace f4m_141c10e90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141c10e90(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141c10e90

// @f4 0x141c10ee0
namespace f4m_141c10ee0 {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void FUN_141c10ee0(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, header, false);
    }
}
}   // namespace f4m_141c10ee0
