// src/f4staging/f4blk_141040000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x141046130
namespace f4m_141046130 {
struct Target_141046130 {
    void* pad;
    void* key;                  // 0x08
};

struct Object_141046130;

struct Item_141046130 {
    uint8_t pad0[0x18];
    Object_141046130* object;   // 0x18
    int32_t count;              // 0x20
    uint16_t bit0 : 1;
    uint16_t bit1 : 1;
    uint16_t bit2 : 1;
    uint16_t bit3 : 1;

    bool IsBit3() const { return bit3; }
};

struct Owner_141046130 {
    uint8_t pad[0x118];
    uint8_t list[8];            // 0x118
};

extern float DAT_142c48d68;

void* FUN_14008a430(Object_141046130* object);
float FUN_14008b3b0(Object_141046130* object);
void FUN_1401c80e0(void* list, Target_141046130* target);

struct Visitor_141046130 {
    Target_141046130* target;   // 0x00
    float* threshold;           // 0x08
    int32_t* total;             // 0x10
    Owner_141046130* owner;     // 0x18

    int FUN_141046130(Item_141046130* item);
};

int Visitor_141046130::FUN_141046130(Item_141046130* item)
{
    void* key = target->key;
    if (FUN_14008a430(item->object) == key) {
        float value;
        if (!(0.0f >= *threshold)) {
            value = FUN_14008b3b0(item->object);
            if (!(value > 0.0f))
                goto add;
        } else {
            value = DAT_142c48d68;
        }
        if (value >= *threshold) {
add:
            *total += item->count;
        }
        if (item->IsBit3())
            FUN_1401c80e0(owner->list, target);
    }
    return 1;
}
}   // namespace f4m_141046130

// @f4 0x141046200
namespace f4m_141046200 {
// Copies the 16-byte key value and adds a reference to its second word.  src: reasoned name
extern "C" void FUN_1402f7bf0(void* dst, void* src);

// Reference-counted object.  src: reasoned name
struct RefObj {
    void** vtable;      // +0
    volatile long refs; // +8
};

struct RefVtbl {
    void (*destroy)(RefObj* self, int flags);   // +0
};

// Key/token pair compared here.  src: reasoned name
struct KeyValue {
    uint64_t token;     // +0
    RefObj* object;     // +8
};

// Object holding the expected key and a slot for the current value.  src: reasoned name
struct Owner {
    KeyValue** slot;    // +0
    KeyValue* expected; // +8
};

// Installs the value when it matches the expected key, then reports whether none is set.  src: reasoned name
int FUN_141046200(Owner* self, KeyValue* value)
{
    KeyValue local;
    FUN_1402f7bf0(&local, (char*)value + 0x10);

    KeyValue* expected = self->expected;
    int equal = expected->token == local.token && expected->object == local.object ? 1 : 0;

    *self->slot = (uint8_t)equal ? value : 0;

    RefObj* obj = local.object;
    if (obj) {
        if (_InterlockedDecrement(&obj->refs) == 0)
            ((RefVtbl*)obj->vtable)->destroy(obj, 1);
    }
    int result = *(uint64_t*)self->slot == 0;
    return result;
}
}   // namespace f4m_141046200

// @f4 0x1410462b0
namespace f4m_1410462b0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1410462b0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1410462b0

// @f4 0x1410462c0
namespace f4m_1410462c0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1410462c0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410462c0

// @f4 0x141046340
namespace f4m_141046340 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141046340(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141046340

// @f4 0x1410463c0
namespace f4m_1410463c0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410463c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410463c0

// @f4 0x141046450
namespace f4m_141046450 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141046450(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141046450

// @f4 0x141046470
namespace f4m_141046470 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141046470(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141046470

// @f4 0x1410464c0
namespace f4m_1410464c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410464c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410464c0

// @f4 0x141046510
namespace f4m_141046510 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141046510(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141046510

// @f4 0x141046590
namespace f4m_141046590 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141046590 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141046590 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141046590* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry141046590* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141046590(void* context, Entry141046590** item)
{
    EntryManager141046590* manager = DAT_1458cd0a0;
    Entry141046590* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141046590

// @f4 0x1410465e0
namespace f4m_1410465e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410465e0(ManagedObject* const& object)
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
}   // namespace f4m_1410465e0

// @f4 0x141046660
namespace f4m_141046660 {
struct EntryFilter141046660 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_141046660(const EntryFilter141046660* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_141046660

// @f4 0x1410466a0
namespace f4m_1410466a0 {
void FUN_1400115b0(void* apArg1);

int FUN_1410466a0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1410466a0

// @f4 0x141046730
namespace f4m_141046730 {
// src: PC_PDB_2019 0x141046730 (declaration types; members are read and written at byte offsets)

void FUN_141048620(uint64_t, uint8_t*);

uint32_t FUN_141046730(uint8_t* a0, uint8_t* a1)
{
    uint64_t l28[4];
    uint8_t h10;
    uint64_t v0;
    uint64_t t0;
    uint32_t t1;
    uint64_t t2;
    uint64_t t3;
    if (((uint64_t)a1 != (uint64_t)0)) {
        t0 = *(uint64_t*)(a0);
        t1 = *(uint32_t*)(a1);
        *(uint64_t*)((uint8_t*)(uint8_t*)t0) = *(uint64_t*)(a1 + 0x8);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8);
        if ((t2 != (uint64_t)0)) {
            *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) = ((t1 < 1) ? 1 : t1);
            v0 = t2;
        } else {
            v0 = (uint64_t)0;
        }
        t3 = *(uint64_t*)(a0);
        *(uint64_t*)((uint8_t*)l28 + 0x10) = *(uint64_t*)(a0 + 0x8);
        h10 = (uint8_t)0x0;
        *(uint64_t*)((uint8_t*)l28) = (uint64_t)(uint8_t*)&h10;
        *(uint64_t*)((uint8_t*)l28 + 0x8) = t3;
        FUN_141048620(t3, ((uint8_t*)l28));
        return 1;
    } else {
        return 1;
    }
}
}   // namespace f4m_141046730

// @f4 0x141046800
namespace f4m_141046800 {
void FUN_1410488a0(__int64, __int64, __int64, int);

struct Closure
{
    __int64 item; // +0
    __int64 inventory; // +8
    int FUN_141046800(__int64 a1);
};

int Closure::FUN_141046800(__int64 a1)
{
    struct { __int64 q[4]; } frame;
    __int64 item;
    __int64 value;
    uint32_t count;
    __int64 target;
    uint32_t one;
    __int64 held;
    __int64 first;
    __int64 stored;
    uint8_t flag;
    __int64 tail;
    __int64 frameAddr;
    uint32_t result;
    int fallback;

    if (a1 != 0)
    {
        item = *(__int64*)this;
        value = *(__int64*)((uint8_t*)a1 + 8);
        count = *(uint32_t*)a1;
        *(__int64*)item = value;
        target = *(__int64*)((uint8_t*)item + 8);
        one = (uint32_t)1;
        if (target != 0)
        {
            count = (count < one) ? one : count;
            *(int*)((uint8_t*)target + 32) = (int)count;
        }
        first = *(__int64*)this;
        held = *(__int64*)((uint8_t*)this + 8);
        stored = (__int64)(uintptr_t)&flag;
        tail = *(__int64*)held;
        flag = 0;
        frame.q[0] = stored;
        frame.q[2] = tail;
        tail = held + 8;
        frame.q[1] = first;
        frame.q[3] = tail;
        frameAddr = (__int64)(uintptr_t)&frame;
        FUN_1410488a0(first, frameAddr, held, (int)count);
        result = one;
        return (int)result;
    }
    else
    {
        fallback = (int)1;
        return (int)fallback;
    }
}
}   // namespace f4m_141046800

// @f4 0x1410468b0
namespace f4m_1410468b0 {
struct Form_1410468b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1410468b0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1410468b0** form);

struct Functor_1410468b0
{
    const uint8_t* formType;
    Collector_1410468b0** collector;

    uint32_t operator()(Form_1410468b0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1410468b0(Functor_1410468b0* self, Form_1410468b0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1410468b0

// @f4 0x141046980
namespace f4m_141046980 {
struct Element_141046980
{
    Element_141046980(float a, float b) : x(a), y(a), z(b) { first = 0; }

    void* first;                // 0x00
    float x;                    // 0x08
    float y;                    // 0x0c
    float z;                    // 0x10
    float pad14;
};

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Element_141046980* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_141046980 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

uint32_t FUN_141046980(ScrapArray_141046980* array, void* unused, float a, float b)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Element_141046980));
    if (index != 0xffffffff)
        new (array->data + index) Element_141046980(a, b);
    return index;
}
}   // namespace f4m_141046980

// @f4 0x141046a10
namespace f4m_141046a10 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_141046a10(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_141046a10

// @f4 0x141046a80
namespace f4m_141046a80 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	char pad00[0x8];
	volatile long u8;
};

struct Elem2_0
{
	Arg1* p0;
	float f8;
	char pad0c[0x4];
};

extern float DAT_145ac7a08;

unsigned int FUN_141046a80(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->p0 = apArg1;
	if (apArg1)
	{
	_InterlockedIncrement(&apArg1->u8);
	}
	float v2 = DAT_145ac7a08;
	v1->f8 = v2;
	}
	}
	return r0;
}
}   // namespace f4m_141046a80

// @f4 0x141046af0
namespace f4m_141046af0 {
struct Element_141046af0
{
    Element_141046af0(void* f, float a, float b) : x(a), y(a), z(b) { first = f; }

    void* first;                // 0x00
    float x;                    // 0x08
    float y;                    // 0x0c
    float z;                    // 0x10
    float pad14;
};

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Element_141046af0* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_141046af0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

uint32_t FUN_141046af0(ScrapArray_141046af0* array, void* p, float a, float b)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Element_141046af0));
    if (index != 0xffffffff)
        new (array->data + index) Element_141046af0(p, a, b);
    return index;
}
}   // namespace f4m_141046af0

// @f4 0x141046b80
namespace f4m_141046b80 {
class CombatInventoryItem;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef NiPointer<CombatInventoryItem> ItemPtr;
typedef int (*ItemOrder)(const ItemPtr&, const ItemPtr&);

// src: PC_PDB_2019 0x141046b80
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            CombatInventoryItem* temp = lower->m_pObject;
            lower->m_pObject = upper->m_pObject;
            upper->m_pObject = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    CombatInventoryItem* temp = first.m_pObject;
    first.m_pObject = end.m_pObject;
    end.m_pObject = temp;
    return last;
}
}   // namespace f4m_141046b80

// @f4 0x141046c50
namespace f4m_141046c50 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_141046b80(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_141046c50(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_141046b80(range, items, low, high);
        if (split != 0) {
            FUN_141046c50(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_141046c50

// @f4 0x141046ce0
namespace f4m_141046ce0 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void FUN_141b10740(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-16 handle for the object and value.
uint32_t FUN_141046ce0(Object* object, uint32_t value)
{
    Handle handle;
    FUN_141b10740(&handle, object, 16, value);
    return handle.value;
}
}   // namespace f4m_141046ce0

// @f4 0x141046d10
namespace f4m_141046d10 {
// src: modding community (Buffout 4 PDB)
template <uint32_t N>
struct BSIntToType {
};

// class key unknown (no RTTI)
class BGSObjectInstance;

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10740(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 16 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<BGSObjectInstance, 16>(BGSObjectInstance& data, uint32_t seed, BSIntToType<16>)
{
    uint32_t result;
    FUN_141b10740(result, &data, 16, seed);
    return result;
}
}   // namespace f4m_141046d10
