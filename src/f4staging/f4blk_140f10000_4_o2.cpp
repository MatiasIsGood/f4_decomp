// src/f4staging/f4blk_140f10000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x140f14060
namespace f4m_140f14060 {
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
bool FUN_140f14060(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f14060

// @f4 0x140f140e0
namespace f4m_140f140e0 {
struct TargetObject;
// Registry of objects by id (contents opaque here).
struct ObjectRegistry
{
    uint8_t data[8];
};

void FUN_140006a20(ObjectRegistry* registry, TargetObject* object, uint32_t id);

// Global manager that owns the registry.
struct RegistryManager
{
    uint8_t pad000[0x200];
    ObjectRegistry registry;  // 0x200
};

extern RegistryManager* DAT_1438ccfd0;

// Visitor that passes each visited object to the registry with a fixed id.
struct RegisterVisitor
{
    uint32_t id;

    bool FUN_140f140e0(TargetObject** object);
};

// Hands the object (if any) to the registry and keeps visiting.
bool RegisterVisitor::FUN_140f140e0(TargetObject** object)
{
    if (*object)
        FUN_140006a20(&DAT_1438ccfd0->registry, *object, id);
    return false;
}
}   // namespace f4m_140f140e0

// @f4 0x140f14170
namespace f4m_140f14170 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f14170(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f14170

// @f4 0x140f14190
namespace f4m_140f14190 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f14190(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f14190

// @f4 0x140f141e0
namespace f4m_140f141e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f141e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f141e0

// @f4 0x140f14230
namespace f4m_140f14230 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f14230(ManagedObject* const& object)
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
}   // namespace f4m_140f14230

// @f4 0x140f14310
namespace f4m_140f14310 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140f14310(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f14310

// @f4 0x140f14350
namespace f4m_140f14350 {
void FUN_1400115b0(void* apArg1);

int FUN_140f14350(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f14350

// @f4 0x140f144a0
namespace f4m_140f144a0 {
// src: reasoned name (unlink/release helper of the referral handle family).

extern "C" int FUN_140d24370(void** slot);

struct ReferralHandle
{
    virtual void Slot000();
    virtual void Slot008();
    virtual void Slot010();
    virtual void Slot018();
    virtual void Slot020();
    virtual void Slot028();
    virtual void Slot030();
    virtual void Slot038();
    virtual void Slot040();
    virtual void Slot048();
    virtual void Slot050();
    virtual void Slot058();
    virtual void Slot060();
    virtual void Slot068();
    virtual void Slot070();
    virtual void Slot078();
    virtual void Slot080();
    virtual void Slot088();
    virtual void Slot090();
    virtual void Slot098();
    virtual void Slot0a0();
    virtual void Slot0a8();
    virtual void Slot0b0();
    virtual void Slot0b8();
    virtual void Slot0c0();
    virtual void Slot0c8();
    virtual void Slot0d0();
    virtual void Slot0d8();
    virtual void Slot0e0();
    virtual void Slot0e8();
    virtual void Slot0f0();
    virtual void Slot0f8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual bool Release();  // 0x170

    uint8_t m_auPad08[0x10];  // 0x08
    void* m_pOwnerId;         // 0x18
};

struct OwnerId
{
    void* m_pId;  // 0x00
};

struct ReferralContext
{
    OwnerId* m_pOwnerId;  // 0x00
};

int FUN_140f144a0(ReferralContext* context, ReferralHandle** slot, bool* changed)
{
    bool result = true;
    ReferralHandle* handle = *slot;
    if (handle)
    {
        if (handle->m_pOwnerId == context->m_pOwnerId->m_pId)
        {
            handle->m_pOwnerId = 0;
            result = handle->Release();
        }
        else
        {
            result = false;
        }
    }
    *changed = result;
    if (result && *slot)
        FUN_140d24370((void**)slot);
    return 1;
}
}   // namespace f4m_140f144a0

// @f4 0x140f14520
namespace f4m_140f14520 {
uint64_t FUN_140f196a0(uint64_t, uint64_t);
uint64_t FUN_140d24370(uint64_t);

uint32_t FUN_140f14520(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = FUN_140f196a0(value1, value2);
    *reinterpret_cast<uint8_t*>(arg3) = static_cast<uint8_t>(callResult1);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value5 == 0) {
        return 1;
    }
    FUN_140d24370(arg2);
    return 1;
}
}   // namespace f4m_140f14520

// @f4 0x140f14590
namespace f4m_140f14590 {
struct Form_140f14590
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f14590
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f14590** form);

struct Functor_140f14590
{
    const uint8_t* formType;
    Collector_140f14590** collector;

    uint32_t operator()(Form_140f14590** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f14590(Functor_140f14590* self, Form_140f14590** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f14590

// @f4 0x140f145d0
namespace f4m_140f145d0 {
struct Entry {
    __forceinline Entry(void* form, float weight, bool flag) : weight(weight), form(form), flag(flag) {}

    void* form;
    float weight;
    bool flag;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140f145d0(void* form, float weight, bool flag);
};

// Appends an entry.
uint32_t EntryArray::FUN_140f145d0(void* form, float weight, bool flag) {
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, cap, sizeof(Entry));
    if (index != 0xffffffff) {
        new (&static_cast<Entry*>(data)[index]) Entry(form, weight, flag);
    }
    return index;
}
}   // namespace f4m_140f145d0

// @f4 0x140f14650
namespace f4m_140f14650 {
class BSScrapArrayAllocator
{
public:
    void* heap;
    void* storage;
    uint32_t capacity;
};

struct ReferenceCount;
struct ReferenceMethods
{
    void (*Destroy)(ReferenceCount*);
    void (*DeleteThis)(ReferenceCount*);
};

struct ReferenceCount
{
    ReferenceMethods* methods;
    long packedCount;

    void Release()
    {
        if (!(_InterlockedDecrement(&packedCount) & 0x3ff))
            methods->DeleteThis(this);
    }
};

struct PreviewObject
{
    uint8_t objectState[0x20];
    ReferenceCount references;
};

struct PreviewPointer
{
    PreviewObject* object;

    explicit PreviewPointer(PreviewObject* target) : object(target) {}
    PreviewPointer(const PreviewPointer& source) : object(source.object) {}

    void AddReference()
    {
        if (object)
            _InterlockedIncrement(&object->references.packedCount);
    }

    void Release()
    {
        if (object)
            object->references.Release();
    }
};

struct PreviewArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase count;
};

uint32_t FUN_140f14650(PreviewArray* array, PreviewPointer* item)
{
    const uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    const uint32_t index = array->count.AddUninitialized(allocator, capacity, sizeof(PreviewPointer));
    if (index != uint32_t(-1))
    {
        PreviewObject* object = item->object;
        PreviewPointer value(object);
        value.AddReference();
        PreviewPointer* entries = static_cast<PreviewPointer*>(array->allocator.storage);
        new (entries + index) PreviewPointer(object);
        if (object)
            object->references.Release();
    }
    item->Release();
    return index;
}
}   // namespace f4m_140f14650

// @f4 0x140f14710
namespace f4m_140f14710 {
struct ScrapHeap;

// Array block taken from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    virtual void v00();    // +0x00 vtable
    void** data;           // +0x08
    uint32_t capacity;     // +0x10
};

// Handle-counted part of a tracked object: reference count in the low ten bits of a flags word.
class HandleRefObject
{
public:
    virtual ~HandleRefObject();    // vtable slot 0
    virtual void DeleteThis();     // vtable slot 1

    volatile long refCountAndFlags;    // +0x08

    void IncRef() { _InterlockedIncrement(&refCountAndFlags); }
    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// Tracked object: the counted part sits behind 0x20 bytes of object data.
class TrackedObject
{
public:
    void* unknown00;             // +0x00
    void* unknown08;             // +0x08
    void* unknown10;             // +0x10
    void* unknown18;             // +0x18
    HandleRefObject counted;     // +0x20
};

// BSTArray<TrackedObject*, BSScrapArrayAllocator>: allocator at +0, element count at +0x18.
class TrackedArray : BSScrapArrayAllocator
{
public:
    BSTArrayBase base;    // +0x18

    uint32_t FUN_140f14710(TrackedObject** value);
};

// Stores the counted pointer in a new element and hands its reference over to the array.
uint32_t TrackedArray::FUN_140f14710(TrackedObject** value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(TrackedObject*));
    if (index != (uint32_t)-1) {
        TrackedObject* object = *value;
        if (object)
            object->counted.IncRef();
        TrackedObject** slot = reinterpret_cast<TrackedObject**>(data) + index;
        if (slot != nullptr) {
            *slot = object;
            if (object)
                object->counted.IncRef();
        }
        if (object)
            object->counted.DecRef();
    }
    if (*value)
        (*value)->counted.DecRef();
    return index;
}
}   // namespace f4m_140f14710

// @f4 0x140f147e0
namespace f4m_140f147e0 {
// src: PC_PDB_2019 0x140f147e0

class Actor;

template <int ID, int Version>
class BSUntypedPointerHandle
{
public:
    uint32_t m_value;
};

template <class T, class U>
class BSPointerHandle : public U
{
public:
    bool operator==(BSPointerHandle const& arOther) const
    {
        return m_value == arOther.m_value;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

typedef BSTArray<ActorHandle, BSTArrayHeapAllocator> ActorHandleArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
            *pEntry = arValue;
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}

template unsigned int AddUnique<ActorHandle, BSTArrayHeapAllocator>(
    ActorHandleArray& arArray, ActorHandle const& arValue);
}   // namespace f4m_140f147e0

// @f4 0x140f14890
namespace f4m_140f14890 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

class Element_140f14890;

// A BSTArray of NiPointer<Element_140f14890>: data, capacity, then the array base holding the size.
class PointerArray_140f14890
{
public:
	struct Allocator
	{
		NiPointer<Element_140f14890>* m_data;    // 00
		unsigned int m_capacity;    // 08
	};

	Allocator m_allocator;          // 00 (the heap allocator: data and capacity, padded to 16 bytes)
	unsigned int m_size;        // 10

	unsigned int Find(const NiPointer<Element_140f14890>& a_object) const
	{
		unsigned int result = 0xFFFFFFFF;
		for (unsigned int i = 0; i < m_size && result == 0xFFFFFFFF; ++i) {
			if (m_allocator.m_data[i].m_object == a_object.m_object) {
				result = i;
			}
		}
		return result;
	}

	unsigned int FUN_140f19db0(const NiPointer<Element_140f14890>& a_object);
	unsigned int FUN_140f14890(const NiPointer<Element_140f14890>& a_object);
};

// Adds the pointer unless the array already holds it; returns its index either way.
unsigned int PointerArray_140f14890::FUN_140f14890(const NiPointer<Element_140f14890>& a_object)
{
	unsigned int index = Find(a_object);
	if (index == 0xFFFFFFFF) {
		index = FUN_140f19db0(a_object);
	}
	return index;
}
}   // namespace f4m_140f14890

// @f4 0x140f14a00
namespace f4m_140f14a00 {
// src: PC_PDB_2019 0x140f14a00

class Actor;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
};

template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct ActorScoreFunctor {
	int operator()(const BSTTuple<Actor*, float>& arLeft, const BSTTuple<Actor*, float>& arRight) const
	{
		if (arLeft.second > arRight.second)
			return 1;
		return arLeft.second < arRight.second ? -1 : 0;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSTTuple<Actor*, float>, ActorScoreFunctor, BSScrapArrayAllocator>(BSTArray<BSTTuple<Actor*, float>, BSScrapArrayAllocator>&, const ActorScoreFunctor&, unsigned int, unsigned int);
}   // namespace f4m_140f14a00

// @f4 0x140f14be0
namespace f4m_140f14be0 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_140f14a00(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_140f14be0(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_140f14a00(sorter, data, low, high);
            if (pivot != 0)
                FUN_140f14be0(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_140f14be0

// @f4 0x140f14c90
namespace f4m_140f14c90 {
extern const void* const DAT_142c4a948[];
extern bool FUN_141b10f40(BSTArrayBase*, void*, uint32_t, uint32_t, uint32_t);
extern void FUN_140f158e0(uint8_t*, void* const*, bool);
// src: REASONED from the removal call and half-full capacity test.
void RemoveEntryAndShrink_140f14c90(uint8_t* fields, void* item) {
    void* selected = item;
    FUN_140f158e0(fields, &selected, true);
    auto* storage = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    auto* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    const uint32_t count = entries->size;
    const uint32_t capacity = storage->capacity;
    if (capacity >= count * 2) {
        const void* callback[] = {DAT_142c4a948, fields};
        FUN_141b10f40(entries, callback, capacity, count, 8);
    }
}
}   // namespace f4m_140f14c90

// @f4 0x140f14cf0
namespace f4m_140f14cf0 {
extern const void* const DAT_142c4a948[];
extern bool FUN_141b10f40(BSTArrayBase*, void*, uint32_t, uint32_t, uint32_t);
extern void FUN_140f155f0(uint8_t*, void* const*, bool);
// src: REASONED from the removal call and half-full capacity test.
void RemoveEntryAndShrink_140f14cf0(uint8_t* fields, void* item) {
    void* selected = item;
    FUN_140f155f0(fields, &selected, true);
    auto* storage = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    auto* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    const uint32_t count = entries->size;
    const uint32_t capacity = storage->capacity;
    if (capacity >= count * 2) {
        const void* callback[] = {DAT_142c4a948, fields};
        FUN_141b10f40(entries, callback, capacity, count, 8);
    }
}
}   // namespace f4m_140f14cf0
