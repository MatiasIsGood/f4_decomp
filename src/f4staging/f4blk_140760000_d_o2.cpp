// src/f4staging/f4blk_140760000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <string.h>

// @f4 0x14076d0e0
namespace f4m_14076d0e0 {
struct Key_14076d0e0 {
    uint32_t unk00;
    uint32_t unk04;
};

struct Entry_14076d0e0 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

struct Cls_14076d0e0 {
    uint8_t* data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" void FUN_14076d0e0(Cls_14076d0e0* self, Key_14076d0e0* key, uint32_t* outMatch, uint32_t* outNearest)
{
    *outNearest = 0xFFFFFFFFU;
    *outMatch = 0xFFFFFFFFU;
    uint32_t count = self->count;
    uint64_t best = 0xFFFFFFFFFFFFFFFFULL;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (*outMatch != 0xFFFFFFFFU) {
                break;
            }
            uint8_t* data = self->data;
            Entry_14076d0e0* entry = *reinterpret_cast<Entry_14076d0e0**>(data + offset + 8);
            if (entry->unk10 == key->unk00 && entry->unk14 == key->unk04) {
                *outMatch = i;
                *outNearest = 0xFFFFFFFFU;
            } else {
                uint64_t v = *reinterpret_cast<uint64_t*>(data + offset);
                if (v < best) {
                    best = v;
                    *outNearest = i;
                }
            }
            ++i;
            offset += 0x10;
        } while (i < count);
    }
}
}   // namespace f4m_14076d0e0

// @f4 0x14076d190
namespace f4m_14076d190 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14076d190(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14076d190

// @f4 0x14076d210
namespace f4m_14076d210 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14076d210(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14076d210

// @f4 0x14076d2c0
namespace f4m_14076d2c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14076d2c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14076d2c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14076d2c0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry14076d2c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14076d2c0(void* context, Entry14076d2c0** item)
{
    EntryManager14076d2c0* manager = DAT_1438ccfd0;
    Entry14076d2c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14076d2c0

// @f4 0x14076d310
namespace f4m_14076d310 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14076d310(ManagedObject* const& object)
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
}   // namespace f4m_14076d310

// @f4 0x14076d390
namespace f4m_14076d390 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14076d390(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14076d390

// @f4 0x14076d3b0
namespace f4m_14076d3b0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14076d3b0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14076d3b0

// @f4 0x14076d520
namespace f4m_14076d520 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_14076d520(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_14076d520

// @f4 0x14076d570
namespace f4m_14076d570 {
// addr: 0x14076d570
// src: PC_PDB_2019 0x14076d570
// src: public symbol BSTArray Add of a pathing avoid node from a point and two floats

struct NiPoint3_14076d570
{
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

struct BSPathingAvoidNode_14076d570
{
    NiPoint3_14076d570 position;  // 0x00
    float unk0c;                  // 0x0c
    float unk10;                  // 0x10
    float unk14;                  // 0x14
    float f18;                    // 0x18
    float f1c;                    // 0x1c
    uint32_t unk20;               // 0x20
};

struct AvoidNodeArray_14076d570 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

unsigned int FUN_14076d570(AvoidNodeArray_14076d570* arr, NiPoint3_14076d570 const& aP0, float aP1, float aP2)
{
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(arr);
    uint32_t index = arr->base.AddUninitialized(functor, capacity, sizeof(BSPathingAvoidNode_14076d570));
    if (index != 0xffffffff)
    {
        BSPathingAvoidNode_14076d570* element = (BSPathingAvoidNode_14076d570*)arr->data + index;
        if (element)
        {
            NiPoint3_14076d570& pos = element->position;
            pos.x = aP0.x;
            pos.y = aP0.y;
            pos.z = aP0.z;
            element->unk20 = 0;
            element->f18 = aP1;
            element->f1c = aP2;
        }
    }
    return index;
}
}   // namespace f4m_14076d570

// @f4 0x14076d610
namespace f4m_14076d610 {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t FUN_14076d610(ScrapArray<void*>* array, void* item)
{
    return array->push_back(item);
}
}   // namespace f4m_14076d610

// @f4 0x14076d670
namespace f4m_14076d670 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_14076d670(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_14076d670

// @f4 0x14076d6d0
namespace f4m_14076d6d0 {
struct Object_14076d6d0;
struct Object2_14076d6d0;
struct Object3_14076d6d0;
struct Object4_14076d6d0;
struct Object5_14076d6d0;

struct Object_14076d6d0
{
    void* mHeap;
    void* m0; 
    int m8; 
    uint8_t padc[0x4]; 
    unsigned char m10; 
};

struct Object2_14076d6d0
{
    Object3_14076d6d0* m0; 
};

struct Object3_14076d6d0
{
    virtual void* unk0(int);
    uint8_t pad8[0x20]; 
    unsigned char m28; 
    uint8_t pad29[0x7]; 
    int m30; 
};

struct Object4_14076d6d0
{
    void* m0; 
};

struct Object5_14076d6d0
{
    virtual void* unk0(int);
};

struct StackObj20_14076d6d0
{
    void* m0; 
    void* m8; 
    uint8_t pad10[0x10]; 
    Object5_14076d6d0* m20; 
};

extern unsigned char DAT_142c49db8[];   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable
int FUN_141b10d80(void*, void*, int, int);

// FUN_14076d6d0: BSTArray<BSTSmartPointer<BSNavmesh>, BSScrapArrayAllocator>::Add<BSTSmartPointer<NavMesh>> (the
// scrap-array twin of 0x14076d7b0).
int FUN_14076d6d0(Object_14076d6d0* apArg1, Object2_14076d6d0* apArg2)
{
    void* functor[2];
    StackObj20_14076d6d0* tmp = (StackObj20_14076d6d0*)functor;
    int value;
    unsigned int result;
    Object3_14076d6d0* value4;
    void* value3;
    Object3_14076d6d0* value7;
    Object4_14076d6d0* sub;
    void* result2;
    Object3_14076d6d0* value9;
    void* result3;
    value = apArg1->m8;
    tmp->m8 = apArg1;
    tmp->m0 = DAT_142c49db8;
    result = FUN_141b10d80(&apArg1->m10, tmp, value, 8);
    if (result != -1)
    {
        tmp->m20 = (Object5_14076d6d0*)apArg2->m0;
        value4 = apArg2->m0;
        if (apArg2->m0 != 0)
        {
            value3 = apArg2->m0;
            _InterlockedIncrement((long*)&apArg2->m0->m30);
            value4 = (Object3_14076d6d0*)tmp->m20;
        }
        value7 = value4;
        void** base = (void**)apArg1->m0;
        uintptr_t slotAddr = (uintptr_t)(base + result);
        if (slotAddr != 0)
        {
            void* value5;
            if (value4 != 0)
                value5 = &value4->m28;
            else
                value5 = 0;
            sub = (Object4_14076d6d0*)slotAddr;
            sub->m0 = value5;
            if (value4 == 0)
                goto L_a5;
            _InterlockedIncrement((long*)&value4->m30);
            value7 = (Object3_14076d6d0*)tmp->m20;
        }
        if (value7 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value7->m30);
            if (count0 == 0)
                result2 = tmp->m20->unk0(1);
        }
    }
L_a5:
    if (apArg2->m0 != 0)
    {
        value9 = apArg2->m0;
        long count1 = _InterlockedDecrement((long*)&apArg2->m0->m30);
        if (count1 == 0)
        {
            result3 = value9->unk0(1);
        }
    }
    return result;
}
}   // namespace f4m_14076d6d0

// @f4 0x14076d7b0
namespace f4m_14076d7b0 {
struct Object_14076d7b0;
struct Object2_14076d7b0;
struct Object3_14076d7b0;
struct Object4_14076d7b0;
struct Object5_14076d7b0;

struct Object_14076d7b0
{
    void* m0; 
    int m8; 
    uint8_t padc[0x4]; 
    unsigned char m10; 
};

struct Object2_14076d7b0
{
    Object3_14076d7b0* m0; 
};

struct Object3_14076d7b0
{
    virtual void* unk0(int);
    uint8_t pad8[0x20]; 
    unsigned char m28; 
    uint8_t pad29[0x7]; 
    int m30; 
};

struct Object4_14076d7b0
{
    void* m0; 
};

struct Object5_14076d7b0
{
    virtual void* unk0(int);
};

struct StackObj20_14076d7b0
{
    void* m0; 
    void* m8; 
    uint8_t pad10[0x10]; 
    Object5_14076d7b0* m20; 
};

extern unsigned char DAT_142c4a948[];
int FUN_141b10d80(void*, void*, int, int);

int FUN_14076d7b0(Object_14076d7b0* apArg1, Object2_14076d7b0* apArg2)
{
    void* functor[2];
    StackObj20_14076d7b0* tmp = (StackObj20_14076d7b0*)functor;
    int value;
    unsigned int result;
    Object3_14076d7b0* value4;
    void* value3;
    Object3_14076d7b0* value7;
    Object4_14076d7b0* sub;
    void* result2;
    Object3_14076d7b0* value9;
    void* result3;
    value = apArg1->m8;
    tmp->m8 = apArg1;
    tmp->m0 = DAT_142c4a948;
    result = FUN_141b10d80(&apArg1->m10, tmp, value, 8);
    if (result != -1)
    {
        tmp->m20 = (Object5_14076d7b0*)apArg2->m0;
        value4 = apArg2->m0;
        if (apArg2->m0 != 0)
        {
            value3 = apArg2->m0;
            _InterlockedIncrement((long*)&apArg2->m0->m30);
            value4 = (Object3_14076d7b0*)tmp->m20;
        }
        value7 = value4;
        void** base = (void**)apArg1->m0;
        uintptr_t slotAddr = (uintptr_t)(base + result);
        if (slotAddr != 0)
        {
            void* value5;
            if (value4 != 0)
                value5 = &value4->m28;
            else
                value5 = 0;
            sub = (Object4_14076d7b0*)slotAddr;
            sub->m0 = value5;
            if (value4 == 0)
                goto L_a5;
            _InterlockedIncrement((long*)&value4->m30);
            value7 = (Object3_14076d7b0*)tmp->m20;
        }
        if (value7 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value7->m30);
            if (count0 == 0)
                result2 = tmp->m20->unk0(1);
        }
    }
L_a5:
    if (apArg2->m0 != 0)
    {
        value9 = apArg2->m0;
        long count1 = _InterlockedDecrement((long*)&apArg2->m0->m30);
        if (count1 == 0)
        {
            result3 = value9->unk0(1);
        }
    }
    return result;
}
}   // namespace f4m_14076d7b0

// @f4 0x14076d8f0
namespace f4m_14076d8f0 {
// src: PC_PDB_2019 0x14076d8f0

class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

class PathingCell
{
public:
    virtual ~PathingCell();
    BSIntrusiveRefCounted kRef; // +0x08
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        if (rhs.pPtr)
            _InterlockedIncrement(&rhs.pPtr->kRef.iRefCount);
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->kRef.iRefCount) == 0)
            delete p;
    }
    T* pPtr;
};

template <class T1, class T2> struct BSTTuple
{
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1> void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1);
    }
    template <class P0, class P1> __declspec(nothrow) unsigned int Add(P0 aP0, P1 aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1);
        return uiIndex;
    }
};

typedef BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell> >, BSTArrayHeapAllocator> PathingCellPairArray;

template unsigned int PathingCellPairArray::Add<unsigned __int64, BSTSmartPointer<PathingCell> >(unsigned __int64, BSTSmartPointer<PathingCell>);
}   // namespace f4m_14076d8f0

// @f4 0x14076d9c0
namespace f4m_14076d9c0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_14076d9c0: hash a 64-bit value with the supplied seed.
uint32_t FUN_14076d9c0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14076d9c0

// @f4 0x14076d9e0
namespace f4m_14076d9e0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_14076d9e0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_14076d9e0

// @f4 0x14076da00
namespace f4m_14076da00 {
struct CellKey_14076da00 {
    uint32_t a;
    uint32_t b;
};

struct RefObj_14076da00 {
    virtual ~RefObj_14076da00();
    volatile long refCount;
};

struct SmartPtr_14076da00 {
    RefObj_14076da00* ptr;
    __forceinline ~SmartPtr_14076da00() {
        RefObj_14076da00* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            delete p;
        }
    }
};

struct ScatterEntry_14076da00 {
    CellKey_14076da00 key;
    SmartPtr_14076da00 value;
    ScatterEntry_14076da00* next;
    __forceinline ~ScatterEntry_14076da00() { next = 0; }
};

struct AlwaysMatch_14076da00 {};

struct ScatterTable_14076da00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14076da00* sentinel;
    bool ConditionalRemoveAt(ScatterEntry_14076da00* entries, uint32_t hash, const CellKey_14076da00* key, AlwaysMatch_14076da00* pred);
};

// src: PC_PDB_2019 0x14076da00
bool ScatterTable_14076da00::ConditionalRemoveAt(ScatterEntry_14076da00* entries, uint32_t hash, const CellKey_14076da00* key, AlwaysMatch_14076da00* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_14076da00* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_14076da00* prev = 0;
            do {
                if (cur->key.a == key->a && cur->key.b == key->b) {
                    ScatterEntry_14076da00* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) prev->next = sentinel;
                        cur->~ScatterEntry_14076da00();
                    } else {
                        cur->~ScatterEntry_14076da00();
                        memcpy_s(cur, sizeof(ScatterEntry_14076da00), next, sizeof(ScatterEntry_14076da00));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14076da00

// @f4 0x14076db30
namespace f4m_14076db30 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    unsigned capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template <>
template <>
// src: PC_PDB_2019 0x14076db30
void BSTArray<float, BSScrapArrayAllocator>::ConstructItems<const float&>(
    unsigned aiStartIndex, unsigned aiCount, const float& aP0)
{
    float* next = static_cast<float*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) float(aP0);
}
}   // namespace f4m_14076db30

// @f4 0x14076dbc0
namespace f4m_14076dbc0 {
// A 24-byte record copied by this routine.
struct Elem {
    uint64_t field0;
    uint64_t field1;
    uint64_t field2;
};

struct Holder {
    Elem* items;
};

void FUN_14076dbc0(Holder* self, uint32_t index, uint32_t count, const Elem* src)
{
    Elem* dst = self->items + index;
    if (count == 0)
        return;
    size_t remaining = count;
    do {
        if (dst != nullptr)
            *dst = *src;
        ++dst;
    } while (--remaining != 0);
}
}   // namespace f4m_14076dbc0

// @f4 0x14076dc00
namespace f4m_14076dc00 {
class TESObjectREFR;

// A point in 3D space: three floats, copied member by member (members and the copy
// constructor inferred; same shape as the confirmed Library claim on the 3-float point).
class NiPoint3 {
public:
	NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}

	float x;
	float y;
	float z;
};

// A door and where it teleports to, 24 bytes.  src: PC_PDB_2019 0x14076dc00
struct TeleportLink {
	TESObjectREFR* pDoor;
	NiPoint3 DoorTeleportLocation;
};

// A growable array: the heap allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x14076dc00
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	template <class P0>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0);
};

// Copy-constructs aiCount elements from aP0, starting at aiStartIndex.
// src: PC_PDB_2019 0x14076dc00
template <class T, class Allocator>
template <class P0>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0)
{
	T* item = static_cast<T*>(this->data) + aiStartIndex;
	for (uint32_t i = 0; i < aiCount; ++i, ++item) {
		new (item) T(aP0);
	}
}

template void BSTArray<TeleportLink, BSTArrayHeapAllocator>::
	ConstructItems<const TeleportLink&>(uint32_t, uint32_t, const TeleportLink&);
}   // namespace f4m_14076dc00

// @f4 0x14076dda0
namespace f4m_14076dda0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class BSPathingAvoidNode {
    enum AVOID_NODE_TYPE { kPoint };
    NiPoint3 Point1, Point2;
    float fRadius, fCost;
    AVOID_NODE_TYPE eType;
public:
    BSPathingAvoidNode(const NiPoint3& point, float radius, float cost)
        : Point1(point), fRadius(radius), fCost(cost), eType(kPoint) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

template<> template<>
// src: PC_PDB_2019 0x14076dda0
void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<const NiPoint3&, float, float>(
    unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0, float aP1, float aP2)
{
    BSPathingAvoidNode* next = static_cast<BSPathingAvoidNode*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingAvoidNode(aP0, aP1, aP2);
}
}   // namespace f4m_14076dda0
