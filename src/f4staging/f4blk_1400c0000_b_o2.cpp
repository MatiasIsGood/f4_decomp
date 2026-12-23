// src/f4staging/f4blk_1400c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x1400cb060
namespace f4m_1400cb060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400cb060(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400cb060

// @f4 0x1400cb0b0
namespace f4m_1400cb0b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400cb0b0(ManagedObject* const& object)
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
}   // namespace f4m_1400cb0b0

// @f4 0x1400cb130
namespace f4m_1400cb130 {
class TESForm;
class FormEntryArray;

struct FormEntry1400cb130 {
    TESForm* form;
};

struct FormTypeCollector1400cb130 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1400cb130* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1400cb130(FormTypeCollector1400cb130* collector, const FormEntry1400cb130& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1400cb130

// @f4 0x1400cb170
namespace f4m_1400cb170 {
// Callback: runs FUN_1400115b0 on the object the captured reference points at; returns 1 (continue).

struct CallbackTarget
{
	void FUN_1400115b0();
};

struct CallbackContext
{
	uint32_t FUN_1400cb170();

	CallbackTarget** target;  // 00
};

uint32_t CallbackContext::FUN_1400cb170()
{
	(*target)->FUN_1400115b0();
	return 1;
}
}   // namespace f4m_1400cb170

// @f4 0x1400cb1b0
namespace f4m_1400cb1b0 {
struct Form_1400cb1b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1400cb1b0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1400cb1b0** form);

struct Functor_1400cb1b0
{
    const uint8_t* formType;
    Collector_1400cb1b0** collector;

    uint32_t operator()(Form_1400cb1b0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1400cb1b0(Functor_1400cb1b0* self, Form_1400cb1b0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1400cb1b0

// @f4 0x1400cb3b0
namespace f4m_1400cb3b0 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned int u0;
	unsigned int u4;
};



unsigned int FUN_1400cb3b0(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	v1->u4 = (unsigned int)auiArg2;
	}
	}
	return r0;
}
}   // namespace f4m_1400cb3b0

// @f4 0x1400cb420
namespace f4m_1400cb420 {
// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2, class A3>
    uint32_t Add(A1 first, A2 second, A3 third);

private:
    // src: PC_PDB_2019
    template <class A1, class A2, class A3>
    void ConstructItems(uint32_t index, uint32_t count, A1 first, A2 second, A3 third);
};

class Actor;

// src: PC_PDB_2019
struct MarkerUsedData {
public:
    // Built only through ConstructItems; this function uses only its size.

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

// src: PC_PDB_2019 0x1400cb420
template <>
template <>
uint32_t BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::Add<unsigned int, Actor*, float>(unsigned int first, Actor* second, float third)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(MarkerUsedData));
    if (index != 0xFFFFFFFF) {
        ConstructItems<unsigned int, Actor*, float>(index, 1, first, second, third);
    }
    return index;
}
}   // namespace f4m_1400cb420

// @f4 0x1400cb4b0
namespace f4m_1400cb4b0 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

struct PairElement_1400cb4b0
{
    void* first;
    void* second;
};

struct PairArray_1400cb4b0 : public BSTSmallArrayHeapAllocator<0x10>
{
    BSTArrayBase base;

    uint32_t FUN_1400cb4b0(void* first, void* second);
};

uint32_t PairArray_1400cb4b0::FUN_1400cb4b0(void* first, void* second)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(PairElement_1400cb4b0));
    if (index != 0xffffffff)
    {
        PairElement_1400cb4b0* element = &((PairElement_1400cb4b0*)GetData())[index];
        if (element)
        {
            element->first = first;
            element->second = second;
        }
    }
    return index;
}
}   // namespace f4m_1400cb4b0

// @f4 0x1400cb540
namespace f4m_1400cb540 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
};



unsigned int FUN_1400cb540(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = auiArg1;
	v1->u8 = (unsigned char)((unsigned char)auiArg2);
	}
	}
	return r0;
}
}   // namespace f4m_1400cb540

// @f4 0x1400cb640
namespace f4m_1400cb640 {
struct Elem_1400cb640
{
    Elem_1400cb640(void* a, bool b) : target(a), flag(b) {}

    void* target;       // 0x00
    bool flag;          // 0x08
};

class FlagArray_1400cb640 : public BSTArrayHeapAllocator
{
public:
    uint32_t FUN_1400cb640(void* target, bool flag);

    BSTArrayBase base;      // 0x10
    Elem_1400cb640* items() { return (Elem_1400cb640*)data; }
};

uint32_t FlagArray_1400cb640::FUN_1400cb640(void* target, bool flag)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t capacity = this->capacity;
    uint32_t index = base.AddUninitialized(functor, capacity, 0x10);
    if (index != 0xffffffff)
    {
        Elem_1400cb640* item = items() + index;
        new (item) Elem_1400cb640(target, flag);
    }
    return index;
}
}   // namespace f4m_1400cb640

// @f4 0x1400cb6b0
namespace f4m_1400cb6b0 {
// src: PC_PDB_2019 0x1400cb6b0

struct Handle {
    uint32_t raw;
    Handle(const Handle& other) : raw(other.raw) {}
};

struct Entry {
    Handle key;
    uint32_t value;

    Entry(Handle k, int v) : key(k), value(v) {}
};

class Container {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    static void Construct(Entry* p, Handle k, int v)
    {
        new (p) Entry(k, v);
    }

    uint32_t Add(Handle key, int value);
};

uint32_t Container::Add(Handle key, int value)
{
    uint32_t cap = allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Entry));
    if (index != -1) {
        Construct(static_cast<Entry*>(allocator.data) + index, key, value);
    }
    return index;
}
}   // namespace f4m_1400cb6b0

// @f4 0x1400cb720
namespace f4m_1400cb720 {
// twin propagate: copied from matched 0x1400cb6b0 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x1400cb6b0

struct Handle {
    uint32_t raw;
    Handle(const Handle& other) : raw(other.raw) {}
};

struct Entry {
    Handle key;
    uint32_t value;

    Entry(Handle k, int v) : key(k), value(v) {}
};

class Container {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    static void Construct(Entry* p, Handle k, int v)
    {
        new (p) Entry(k, v);
    }

    uint32_t FUN_1400cb720(Handle key, int value);
};

uint32_t Container::FUN_1400cb720(Handle key, int value)
{
    uint32_t cap = allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Entry));
    if (index != -1) {
        Construct(static_cast<Entry*>(allocator.data) + index, key, value);
    }
    return index;
}
}   // namespace f4m_1400cb720

// @f4 0x1400cb790
namespace f4m_1400cb790 {
// Vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c49db8[];

struct ScrapHeap;
struct TESObjectREFR;

// BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct KeywordFormArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// The allocator callback value passed to AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const void* vftable;
    KeywordFormArray* allocator;
};

// BSHandleRefObject  // src: CommonLibF4
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject() {}
    virtual void DeleteThis() {}
    uint32_t m_uiRefCount;  // +8

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// IKeywordFormBase  // src: PDB 1.10.155
struct IKeywordFormBase
{
    void* vftable;
};

// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject;   // +0x20
    char pad30[0x20];
    IKeywordFormBase keywordForm;        // +0x50
};

// BSPointerHandleSmartPointer  // src: PDB 1.10.155
struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;
};

// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<...>>  // src: PDB 1.10.155
uint32_t FUN_1400cb790(KeywordFormArray* this_, const BSPointerHandleSmartPointer& aP0)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = DAT_142c49db8;
    arFunctor.allocator = this_;
    uint32_t capacity = this_->capacity;
    uint32_t index = this_->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), capacity, 8);

    if (index != 0xFFFFFFFFu)
    {
        TESObjectREFR* pObject = aP0.m_pObject;
        if (pObject != nullptr)
            pObject->handleRefObject.IncRefCount();
        IKeywordFormBase const** slot =
            reinterpret_cast<IKeywordFormBase const**>(this_->data) + index;
        if (slot != nullptr)
            *slot = (pObject != nullptr) ? &pObject->keywordForm : nullptr;
        if (pObject != nullptr)
            pObject->handleRefObject.DecRefCount();
    }
    if (aP0.m_pObject != nullptr)
        aP0.m_pObject->handleRefObject.DecRefCount();
    return index;
}
}   // namespace f4m_1400cb790

// @f4 0x1400cb860
namespace f4m_1400cb860 {
class BGSKeyword;
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};
extern void FUN_141b11260(void *apBuffer1, void *apBuffer2, void *apBufferTemp, unsigned int aiElemSize);

typedef BSTTuple<const BGSKeyword*, bool> KeywordEntry;
typedef int KeywordOrder(const KeywordEntry&, const KeywordEntry&);

template<class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, F&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x1400cb860
unsigned ArrayPartitionRecursive(BSTArray<KeywordEntry, BSTArrayHeapAllocator>& arArray,
    KeywordOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const KeywordEntry& pivot = arArray[aiLowIndex];
    KeywordEntry temporary;
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            FUN_141b11260(&arArray[left], &arArray[last], &temporary, sizeof(temporary));
    }
    FUN_141b11260(&arArray[aiLowIndex], &arArray[last], &temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_1400cb860

// @f4 0x1400cb950
namespace f4m_1400cb950 {
class BGSKeyword;
class TESObjectREFR;
class ExtraLinkedRef {
public:
    struct LinkedRef {
        BGSKeyword* keyword;
        TESObjectREFR* ref;
        bool operator>(const LinkedRef& pivot) const {
            return ref == pivot.ref ? keyword > pivot.keyword : ref > pivot.ref;
        }
    };
};
template<class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& value, const T& pivot) const { return value > pivot; }
};
template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heapStorage;
        unsigned char localStorage[Bytes];
    };
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) {
        return static_cast<T*>(local ? localStorage : heapStorage)[index];
    }
};

extern void FUN_141b11260(void * apBuffer1, void * apBuffer2, void * apBufferTemp, unsigned int aiElemSize);
template<class Item, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<Item, Allocator>&, const Order&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x1400cb950
unsigned ArrayPartitionRecursive(BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>& arArray,
                                 const ArrayQuickSortFunctor<ExtraLinkedRef::LinkedRef>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex) {
  typedef ExtraLinkedRef::LinkedRef Item;
  unsigned left = aiLowIndex;
  const Item &pivot = arArray[aiLowIndex];
  Item temporary;
  unsigned last = aiHighIndex;
  while (left < last) {
    while (left < last && arFunctor(arArray[last], pivot))
      --last;
    while (left < last && !arFunctor(arArray[left], pivot))
      ++left;
    if (left < last)
      FUN_141b11260(&arArray[left], &arArray[last], &temporary,
                    sizeof(temporary));
  }
  FUN_141b11260(&arArray[aiLowIndex], &arArray[last], &temporary,
                sizeof(temporary));
  return last;
}
}   // namespace f4m_1400cb950

// @f4 0x1400cbab0
namespace f4m_1400cbab0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1400cb860(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_1400cbab0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1400cb860(range, items, low, high);
        if (split != 0) {
            FUN_1400cbab0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1400cbab0

// @f4 0x1400cbb40
namespace f4m_1400cbb40 {
// FUN_1400cbb40: sorts the items from index low to index high (inclusive) with a quicksort; FUN_1400cb950
// partitions the range and returns the pivot's index. The array and the comparison are private stand-ins.

class Comparison;

struct SortedArray
{
    uint32_t FUN_1400cb950(Comparison* comparison, uint32_t low, uint32_t high);
    void FUN_1400cbb40(Comparison* comparison, uint32_t low, uint32_t high);

    uint8_t unknown000[0x18];
    uint32_t size;
};

void SortedArray::FUN_1400cbb40(Comparison* comparison, uint32_t low, uint32_t high)
{
    if (low < high)
    {
        uint32_t pivot = FUN_1400cb950(comparison, low, high);
        if (pivot != 0)
            FUN_1400cbb40(comparison, low, pivot - 1);
        if (pivot < size - 1)
            FUN_1400cbb40(comparison, pivot + 1, high);
    }
}
}   // namespace f4m_1400cbb40

// @f4 0x1400cbbd0
namespace f4m_1400cbbd0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1400cbbd0: hash a 64-bit value with the supplied seed.
uint32_t FUN_1400cbbd0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1400cbbd0

// @f4 0x1400cbbf0
namespace f4m_1400cbbf0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1400cbbf0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1400cbbf0

// @f4 0x1400cbd00
namespace f4m_1400cbd00 {
class BGSLocationRefType;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T& left, const U& right) const { return left == right; }
};

template<class T, class F, class A, class B>
// src: PC_PDB_2019 0x1400cbd00
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray, const F& arFunctor) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator> LocationRefTypes;
template bool CompareArrays(const LocationRefTypes&, const LocationRefTypes&,
                            const ArrayEqualFunctor<BGSLocationRefType*, BGSLocationRefType*>&);
}   // namespace f4m_1400cbd00

// @f4 0x1400cbd60
namespace f4m_1400cbd60 {
// src: reasoned name
bool EqualQwordArrays(const BSTArrayHeapAllocator* left,
                      const BSTArrayHeapAllocator* right)
{
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(left + 1)->size;
    if (reinterpret_cast<const BSTArrayBase*>(right + 1)->size == count) {
        bool equal = true;
        for (uint32_t i = 0; i < count; ++i) {
            if (!equal)
                break;
            equal = static_cast<const uint64_t*>(left->data)[i] ==
                    static_cast<const uint64_t*>(right->data)[i];
        }
        return equal;
    }
    return false;
}
}   // namespace f4m_1400cbd60

// @f4 0x1400cbdc0
namespace f4m_1400cbdc0 {
class BGSKeyword;
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    bool operator==(const BSTTuple& other) const {
        return first == other.first && second == other.second;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class L, class R>
struct ArrayEqualFunctor {
    bool operator()(const L& left, const R& right) const { return left == right; }
};

template<class T, class F, class A, class B>
// src: PC_PDB_2019 0x1400cbdc0
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray, const F& arFunctor) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef BSTTuple<const BGSKeyword*, bool> KeywordItem;
typedef BSTArray<KeywordItem, BSTArrayHeapAllocator> KeywordArray;
template bool CompareArrays<KeywordItem, ArrayEqualFunctor<KeywordItem, KeywordItem>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const KeywordArray&, const KeywordArray&, const ArrayEqualFunctor<KeywordItem, KeywordItem>&);
}   // namespace f4m_1400cbdc0

// @f4 0x1400cbe30
namespace f4m_1400cbe30 {
class BGSKeyword;
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    bool operator==(const BSTTuple& other) const {
        return first == other.first && second == other.second;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class A, class B>
// src: PC_PDB_2019 0x1400cbe30
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arArray[i] == arOtherArray[i];
    }
    return equal;
}

typedef BSTTuple<const BGSKeyword*, bool> KeywordItem;
typedef BSTArray<KeywordItem, BSTArrayHeapAllocator> KeywordArray;
template bool CompareArrays<KeywordItem, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const KeywordArray&, const KeywordArray&);
}   // namespace f4m_1400cbe30

// @f4 0x1400cbea0
namespace f4m_1400cbea0 {
class BGSKeyword;
class TESObjectREFR;

class ExtraLinkedRef {
public:
    struct LinkedRef {
        BGSKeyword* keyword;
        TESObjectREFR* ref;

        bool operator==(const LinkedRef& other) const {
            return keyword == other.keyword && ref == other.ref;
        }
    };
};

template<unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    const void* GetData() const { return capacity & 0x80000000u ? local : heap; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};

template<class Left, class Right>
struct ArrayEqualFunctor {
    bool operator()(const Left& left, const Right& right) const {
        return left == right;
    }
};

template<class T, class Compare, class LeftAllocator, class RightAllocator>
// src: PC_PDB_2019 0x1400cbea0
bool CompareArrays(const BSTArray<T, LeftAllocator>& arArray,
                   const BSTArray<T, RightAllocator>& arOtherArray, const Compare& arFunctor)
{
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef ExtraLinkedRef::LinkedRef Link;
typedef BSTArray<Link, BSTSmallArrayHeapAllocator<16> > Links;
template bool CompareArrays(const Links&, const Links&, const ArrayEqualFunctor<Link, Link>&);
}   // namespace f4m_1400cbea0

// @f4 0x1400cbf20
namespace f4m_1400cbf20 {
class BGSKeyword;
class TESObjectREFR;

class ExtraLinkedRef {
public:
    struct LinkedRef {
        BGSKeyword* keyword;
        TESObjectREFR* ref;

        bool operator==(const LinkedRef& other) const {
            return keyword == other.keyword && ref == other.ref;
        }
    };
};

template<unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    const void* GetData() const { return capacity & 0x80000000u ? local : heap; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};

template<class T, class LeftAllocator, class RightAllocator>
// src: PC_PDB_2019 0x1400cbf20
bool CompareArrays(const BSTArray<T, LeftAllocator>& arArray,
                   const BSTArray<T, RightAllocator>& arOtherArray)
{
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arArray[i] == arOtherArray[i];
    }
    return equal;
}

typedef ExtraLinkedRef::LinkedRef Link;
typedef BSTArray<Link, BSTSmallArrayHeapAllocator<16> > Links;
template bool CompareArrays(const Links&, const Links&);
}   // namespace f4m_1400cbf20

// @f4 0x1400cbfa0
namespace f4m_1400cbfa0 {
// src: reasoned name
bool AreUInt32ArraysEqual(const BSTArrayHeapAllocator* left,
                          const BSTArrayHeapAllocator* right)
{
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(left + 1)->size;
    if (reinterpret_cast<const BSTArrayBase*>(right + 1)->size == count) {
        bool equal = true;
        for (uint32_t index = 0; index < count; ++index) {
            if (!equal)
                break;

            equal = static_cast<const uint32_t*>(left->data)[index] ==
                    static_cast<const uint32_t*>(right->data)[index];
        }
        return equal;
    }
    return false;
}
}   // namespace f4m_1400cbfa0
