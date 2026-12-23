// src/f4staging/f4blk_140b30000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x140b31090
namespace f4m_140b31090 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_140b31090(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140b31090

// @f4 0x140b31240
namespace f4m_140b31240 {
void FUN_140b31240(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x10);
        base->size -= count;
    }
}
}   // namespace f4m_140b31240

// @f4 0x140b312b0
namespace f4m_140b312b0 {
class TESBoundObject;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140b312b0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTTuple<TESBoundObject*, uint32_t> > BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<TESBoundObject*, uint32_t> >);
}   // namespace f4m_140b312b0

// @f4 0x140b31350
namespace f4m_140b31350 {
class ScrapHeap;
class TESBoundObject;
template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<TESBoundObject*, unsigned> ObjectCount;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ObjectCount, BSScrapArrayAllocator> ObjectCountArray;
typedef BSTArrayIterator<ObjectCount> ObjectCountIterator;

template<>
// src: PC_PDB_2019 0x140b31350
ObjectCountIterator ObjectCountArray::RemoveFast(ObjectCountIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ObjectCount));
    --size;
    return ObjectCountIterator(*this, index);
}
}   // namespace f4m_140b31350

// @f4 0x140b313e0
namespace f4m_140b313e0 {
void FUN_140b313e0(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x10);
    base->size -= count;
}
}   // namespace f4m_140b313e0

// @f4 0x140b31440
namespace f4m_140b31440 {
struct RefHandle
{
    uint32_t handle;

    RefHandle& FUN_1401a34e0(const RefHandle& other);
};

void FUN_1401a3530(RefHandle* handle);

struct HandleHolder
{
    uint8_t unk000[0x1bc];
    RefHandle target;
    uint32_t value;

    void FUN_140b31440(RefHandle& newTarget, uint32_t newValue);
};

// Takes over the passed handle as the target together with its value, then releases the passed handle.
void HandleHolder::FUN_140b31440(RefHandle& newTarget, uint32_t newValue)
{
    target.FUN_1401a34e0(newTarget);
    value = newValue;
    FUN_1401a3530(&newTarget);
}
}   // namespace f4m_140b31440

// @f4 0x140b31490
namespace f4m_140b31490 {
// The object being reset.  src: reasoned name
struct Self
{
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
    void* m_p18;                  // 0x18
    unsigned int m_u20;           // 0x20
};

// Resets the array and stores the new value.
// src: reasoned name
void FUN_140b31490(Self* self, void* a2)
{
    self->m_p18 = a2;
    self->m_u20 = 0;
    BSTArrayHeapAllocator* alloc = &self->alloc;
    if (alloc->data != NULL)
    {
        alloc->Deallocate();
        self->base.size = 0;
    }
}
}   // namespace f4m_140b31490

// @f4 0x140b314c0
namespace f4m_140b314c0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_140b314c0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140b314c0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_140b314c0

// @f4 0x140b31520
namespace f4m_140b31520 {
struct BSTTupleNiAVObjectBGSKeyword;  // BSTTuple<NiAVObject*,BGSKeyword*>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleNiAVObjectBGSKeywordArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 16  /* sizeof(BSTTuple<NiAVObject*,BGSKeyword*>) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<NiAVObject*,BGSKeyword*>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140b31520

// @f4 0x140b315b0
namespace f4m_140b315b0 {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSScrapArrayAllocator>
struct BSTTupleTESBoundObjectUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleTESBoundObjectUintArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 16  /* sizeof(BSTTuple<TESBoundObject*,uint>) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<TESBoundObject*,uint>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140b315b0

// @f4 0x140b316f0
namespace f4m_140b316f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x10];
    int m24; // +0x24
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

extern int DAT_145a5fa28;
extern void* DAT_145a5fa20;
Object3* FUN_1409f5c70();
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142bc6fe0();

bool FUN_140b316f0(void* apArg1, Object* apArg2)
{
    if (apArg2->m24 != 2 && apArg2->m10 == 0)
    {
        Object2* result = (Object2*)apArg2->vf2();
        if ((DAT_145a5fa28 & 1) == 0)
        {
            DAT_145a5fa28 = DAT_145a5fa28 | 1;
            FUN_141b41d40(&DAT_145a5fa20, "LTrigger");
            FUN_142936bcc(FUN_142bc6fe0);
        }
        if ((void*)result->m0 != (void*)DAT_145a5fa20)
        {
            Object3* result4 = (Object3*)FUN_1409f5c70();
            if ((void*)result->m0 != (void*)result4->m0)
            {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140b316f0

// @f4 0x140b31780
namespace f4m_140b31780 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a47680(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140b31780(BSTEventSink* sink);
};

void BSTEventSource::FUN_140b31780(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a47680(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b31780

// @f4 0x140b31920
namespace f4m_140b31920 {
struct MovieObjectInterface;
struct MovieValue;
void FUN_1420a8060(MovieObjectInterface* objectInterface, void* object,
    const char* name, MovieValue* result, bool displayObject);
void FUN_1420b9c80(MovieObjectInterface* objectInterface, MovieValue* value, void* object);

struct MovieValue
{
    MovieObjectInterface* objectInterface;
    uint32_t type;
    union
    {
        uint32_t count;
        void* object;
    } payload;
    uintptr_t auxiliaryData;

    MovieValue() : objectInterface(0), type(0) {}

    void GetMember(const char* name, MovieValue& result) const
    {
        FUN_1420a8060(objectInterface, payload.object, name, &result, (type & 0x8f) == 10);
    }

    void Clear()
    {
        if (static_cast<uint8_t>(type >> 6) & 1)
        {
            FUN_1420b9c80(objectInterface, this, payload.object);
            objectInterface = 0;
        }
        type = 0;
    }
};

struct MovieEvent;

struct CountCheckCallback
{
    void* dispatch;
    bool satisfied;

    void FUN_140b31920(const MovieEvent* event, const MovieValue* value);
};

void CountCheckCallback::FUN_140b31920(const MovieEvent*, const MovieValue* value)
{
    MovieValue required;
    MovieValue accounted;
    value->GetMember("requiredCount", required);
    value->GetMember("accountedFor", accounted);
    satisfied = accounted.payload.count >= required.payload.count && satisfied;
    accounted.Clear();
    required.Clear();
}
}   // namespace f4m_140b31920

// @f4 0x140b31a10
namespace f4m_140b31a10 {
struct Movie;
struct MovieValue;
struct ObjectInterface { void* methods; Movie* movie; };
bool FUN_1420a8060(ObjectInterface*, void*, const char*, MovieValue*, bool);
bool FUN_1420d05e0(ObjectInterface*, void*, const char*, const MovieValue*, bool);
void FUN_1420b9c80(ObjectInterface*, MovieValue*, void*);
uint32_t FUN_1420a1e60(ObjectInterface*, void*);
bool FUN_1420a5b50(ObjectInterface*, void*, uint32_t, MovieValue*);
bool FUN_1420cfb60(ObjectInterface*, void*, uint32_t, const MovieValue*);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, Boolean = 2, UInt = 4, Number = 5, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        double number;
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    ValueType Type() const { return static_cast<ValueType>(type & Mask); }
    bool Get(const char* member, MovieValue& result) const {
        return FUN_1420a8060(objectInterface, data.object, member, &result, (type & Mask) == DisplayObject);
    }
    void Set(const char* member, MovieValue& value) {
        FUN_1420d05e0(objectInterface, data.object, member, &value, Type() == DisplayObject);
    }
    void Clear() {
        if (IsManaged()) {
            FUN_1420b9c80(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    uint32_t Size() const { return FUN_1420a1e60(objectInterface, data.object); }
    bool At(uint32_t index, MovieValue& value) const { return FUN_1420a5b50(objectInterface, data.object, index, &value); }
};

struct RecipeComponents {
    void* menu;
    uint32_t satisfied;
    MovieValue components;
    MovieValue displayEntries;
};
void FUN_140b31a10(RecipeComponents* recipe, void* context, MovieValue* source) {
    MovieValue filter, usedCount, text;
    source->Get("filterFlag", filter);
    source->Get("text", text);
    source->Get("usedCount", usedCount);
    for (uint32_t i = 0; i < recipe->components.Size(); ++i) {
        if ((filter.data.integer & (1u << i)) && usedCount.data.integer > 0) {
            MovieValue accounted, component, required;
            recipe->components.At(i, component);
            component.Get("accountedFor", accounted);
            uint32_t previous = accounted.data.integer;
            uint32_t used = usedCount.data.integer;
            MovieValue counts, multiplier;
            if (source->Get("componentCountA", counts) && counts.At(i, multiplier))
                used *= multiplier.data.integer;
            uint32_t accountedBeforeUpdate = accounted.data.integer;
            accounted.Clear();
            accounted.type = MovieValue::UInt;
            accounted.data.integer = accountedBeforeUpdate + used;
            component.Get("requiredCount", required);
            if (previous < required.data.integer && accounted.data.integer >= required.data.integer)
                ++recipe->satisfied;
            component.Set("accountedFor", accounted);
            FUN_1420cfb60(recipe->components.objectInterface, recipe->components.data.object, i, &component);
            MovieValue entry;
            recipe->displayEntries.At(i, entry);
            entry.Set("accountedFor", accounted);
            entry.Clear();
            multiplier.Clear();
            counts.Clear();
            required.Clear();
            component.Clear();
            accounted.Clear();
        }
    }
    text.Clear();
    usedCount.Clear();
    filter.Clear();
}
}   // namespace f4m_140b31a10

// @f4 0x140b31e70
namespace f4m_140b31e70 {
// Scaleform::GFx::Value layout (0x20 bytes) // src: CommonLibF4
struct Scaleform_GFx_Value
{
    void*        pObjectInterface;   // 00
    unsigned int Type;               // 08
    union
    {
        void*    pStringManaged;     // 10
        int32_t  IValue;
        void*    data;
    } mValue;
    size_t       _dataAux;           // 18
};

// Scaleform::GFx::Value::ObjectInterface // src: CommonLibF4
struct Scaleform_GFx_Value_ObjectInterface
{
    // vtable at 00
    void* movieRoot; // 08
};

// TESForm (minimal, for iFormID at offset 0x14) // src: PDB 1.10.155
struct TESForm
{
    char        _pad[0x14];   // 00
    int32_t     iFormID;      // 14
};

// FindFormFunc functor // src: PDB 1.10.155
struct FindFormFunc
{
    char*                    _vtable;        // 00
    Scaleform_GFx_Value      Item;           // 08
    TESForm*                 pForm;          // 28
    bool                     bfound;         // 30
};

// Globals
extern "C" const char DAT_142d1c640[];  // "formID"

// Callees
void FUN_1420a8060(Scaleform_GFx_Value_ObjectInterface* pObjectInterface,
                   void* pStringManaged,
                   const char* name,
                   Scaleform_GFx_Value* result,
                   bool isDObj);

void FUN_1420b9c80(Scaleform_GFx_Value_ObjectInterface* pObjectInterface,
                   Scaleform_GFx_Value* val,
                   void* pStringManaged);

void FUN_140a01aa0(Scaleform_GFx_Value* dst,
                   const Scaleform_GFx_Value* src);

// FUN_140b31e70: `anonymous namespace'::FindFormFunc::Visit // src: PDB 1.10.155
void FUN_140b31e70(FindFormFunc* thisPtr,
                   uint32_t idx,
                   const Scaleform_GFx_Value* val)
{
    void* pStringManaged = val->mValue.pStringManaged;
    Scaleform_GFx_Value_ObjectInterface* pObjectInterface =
        (Scaleform_GFx_Value_ObjectInterface*)val->pObjectInterface;

    Scaleform_GFx_Value formID;
    formID.pObjectInterface = nullptr;
    formID.Type = 0;

    const char* nameStr = DAT_142d1c640;
    bool isDObj = (val->Type & 0x8F) == 10;

    FUN_1420a8060(pObjectInterface,
                  pStringManaged,
                  nameStr,
                  &formID,
                  isDObj);

    if (formID.mValue.IValue == thisPtr->pForm->iFormID)
    {
        thisPtr->bfound = true;
        FUN_140a01aa0(&thisPtr->Item, val);
    }

    if ((unsigned char)(formID.Type >> 6) & 1)
    {
        FUN_1420b9c80((Scaleform_GFx_Value_ObjectInterface*)formID.pObjectInterface,
                      &formID,
                      formID.mValue.pStringManaged);
    }
}
}   // namespace f4m_140b31e70
