// src/f4staging/f4blk_140be0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140bed200
namespace f4m_140bed200 {
// src: PC_PDB_2019 0x140bed200

class TESForm {
public:
	void* vfptr;
	void* SourceFiles;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned short sInGameFormFlags;
	unsigned char cFormType;

	bool GetFlag(unsigned int aiBit) const { return (iFormFlags >> aiBit) & 1; }
};

class TESBoundObject : public TESForm {
};

class BGSInventoryItem {
public:
	TESBoundObject* pObject;
	void* spStackData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct InventoryItemFunctor {
	static bool Matches(const TESBoundObject* apObject)
	{
		return apObject && apObject->cFormType == 0x23 && apObject->GetFlag(7);
	}

	bool operator()(const BGSInventoryItem& arLeft, const BGSInventoryItem& arRight) const
	{
		const TESBoundObject* pLeft = arLeft.pObject;
		const TESBoundObject* pRight = arRight.pObject;
		return Matches(pLeft) && !Matches(pRight);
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
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot))
			--uiHigh;
		while (uiLow < uiHigh && !arFunctor(arArray[uiLow], kPivot))
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BGSInventoryItem, InventoryItemFunctor, BSTArrayHeapAllocator>(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>&, const InventoryItemFunctor&, unsigned int, unsigned int);
}   // namespace f4m_140bed200

// @f4 0x140bed340
namespace f4m_140bed340 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140bece00(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140bed340(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140bece00(range, items, low, high);
        if (split != 0) {
            FUN_140bed340(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140bed340

// @f4 0x140bed3d0
namespace f4m_140bed3d0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140bed200(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140bed3d0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140bed200(range, items, low, high);
        if (split != 0) {
            FUN_140bed3d0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140bed3d0

// @f4 0x140bed4f0
namespace f4m_140bed4f0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140bed4f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown140bed4f0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140bed4f0Iterator {
public:
    explicit Unknown140bed4f0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140bed4f0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140bed4f0Iterator& other) const { return item != other.item; }

    T* item;
};

// An item of the array: a pointer and a 32-bit value.
struct Unknown140bed4f0Item {
    Unknown140bed4f0Item(const Unknown140bed4f0Item& other) : unk00(other.unk00), unk08(other.unk08) {}
    Unknown140bed4f0Item& operator=(const Unknown140bed4f0Item& other)
    {
        if (&other != this) {
            unk00 = other.unk00;
            unk08 = other.unk08;
        }
        return *this;
    }

    void* unk00;
    uint32_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown140bed4f0 {
public:
    Unknown140bed4f0Iterator<const Unknown140bed4f0Item> begin() const
    {
        const Unknown140bed4f0Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown140bed4f0Iterator<const Unknown140bed4f0Item>(first);
    }
    Unknown140bed4f0Iterator<const Unknown140bed4f0Item> end() const
    {
        const Unknown140bed4f0Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140bed4f0Iterator<const Unknown140bed4f0Item>(last);
    }

    Unknown140bed4f0Item* Data() const { return static_cast<Unknown140bed4f0Item*>(allocator.data); }
    Unknown140bed4f0Item& operator[](uint32_t index) const { return Data()[index]; }

    void FUN_140bedc40(uint32_t count);

    void Push(const Unknown140bed4f0Item& item)
    {
        Unknown140bed4f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 16);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) Unknown140bed4f0Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies source into dest, reusing dest's items and growing its block first when it is too small; false when the
// block could not grow.
bool FUN_140bed4f0(const Unknown140bed4f0& source, Unknown140bed4f0& dest)
{
    if (dest.base.size >= source.base.size) {
        uint32_t i = 0;
        for (auto& item : source) {
            dest[i++] = item;
        }
        dest.FUN_140bedc40(source.base.size);
        return true;
    }
    if (dest.allocator.capacity < source.base.size) {
        Unknown140bed4f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &dest.allocator;
        bool grown = FUN_141b10f40(&dest.base, functor, dest.allocator.capacity, source.base.size, 16);
        functor.vtable = DAT_142c496c8;
        if (!grown) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = dest.base.size;
    for (auto& item : source) {
        if (i < count) {
            dest[i++] = item;
        } else {
            dest.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_140bed4f0

// @f4 0x140bed680
namespace f4m_140bed680 {
struct Tuple_140bed680 {
    void* first;
    uint16_t second;
};

struct Array_140bed680 {
    void* allocator;
    Tuple_140bed680* data;
    uint32_t cap;
    uint32_t pad;
    uint32_t size;

    inline Tuple_140bed680* begin() { return size == 0 ? 0 : data; }
    inline Tuple_140bed680* end() { return size == 0 ? 0 : data + size; }
};

struct ExtraListProvider_140bed680 {
    char pad[0x300];
    void* extraList;
};

struct Ctx_140bed680 {
    void* a;
    ExtraListProvider_140bed680* b;
};

void FUN_1401ab460(void* a, void* first, uint32_t second, void* extraList, uint16_t flag);

int FUN_140bed680(Array_140bed680* arr, Ctx_140bed680* ctx)
{
    Tuple_140bed680* it = arr->begin();
    Tuple_140bed680* last = arr->end();
    for (; it != last; ++it) {
        void* first = it->first;
        uint32_t second = it->second;
        FUN_1401ab460(ctx->a, first, second, ctx->b->extraList, 0);
    }
    return 1;
}
}   // namespace f4m_140bed680

// @f4 0x140bed720
namespace f4m_140bed720 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140bece00(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140bed340(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140bed720(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140bece00(list, key, 0, last);
            if (found != 0) {
                FUN_140bed340(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140bed340(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140bed720

// @f4 0x140bed7a0
namespace f4m_140bed7a0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140bed200(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140bed3d0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140bed7a0(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140bed200(list, key, 0, last);
            if (found != 0) {
                FUN_140bed3d0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140bed3d0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140bed7a0

// @f4 0x140bed850
namespace f4m_140bed850 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140bed850(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140bed850

// @f4 0x140bed8b0
namespace f4m_140bed8b0 {
struct BSTTupleBGSPerkUint;  // BSTTuple<BGSPerk*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140bed8b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSPerkUintArray::FUN_140bed8b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140bed8b0

// @f4 0x140bed9d0
namespace f4m_140bed9d0 {
extern "C" void FUN_140bea2d0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140bed9d0(unsigned int flag);
};

void *ObjectStub::FUN_140bed9d0(unsigned int flag)
{
    FUN_140bea2d0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140bed9d0

// @f4 0x140beda10
namespace f4m_140beda10 {
// BSTTuple<BGSPerk*,uint>
struct BSTTupleBGSPerkUint {
    BSTTupleBGSPerkUint(const BSTTupleBGSPerkUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleBGSPerkUint&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleBGSPerkUintArray::Add(BSTTupleBGSPerkUint&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSPerkUint));
    new (&static_cast<BSTTupleBGSPerkUint*>(data)[index]) BSTTupleBGSPerkUint(static_cast<BSTTupleBGSPerkUint&&>(item));
    return index;
}
}   // namespace f4m_140beda10

// @f4 0x140beda70
namespace f4m_140beda70 {
// BSTTuple<BGSPerk*,uint>
struct BSTTupleBGSPerkUint {
    BSTTupleBGSPerkUint(const BSTTupleBGSPerkUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSPerkUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSPerkUintArray::Add(const BSTTupleBGSPerkUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSPerkUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSPerkUint*>(data)[index]) BSTTupleBGSPerkUint(item);
    }
    return index;
}
}   // namespace f4m_140beda70

// @f4 0x140bedad0
namespace f4m_140bedad0 {
uint32_t FUN_141b10d80(char*, void*, uint32_t, uint32_t);
extern char DAT_142c4a948[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bedad0(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c4a948;
    uint32_t result2 = FUN_141b10d80((arg0 + 0x10), &out1, value1, 0x10);
    return result2;
}
}   // namespace f4m_140bedad0

// @f4 0x140bedb10
namespace f4m_140bedb10 {
struct BSTTupleBGSPerkUint;  // BSTTuple<BGSPerk*,uint>

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSPerkUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140bedb10

// @f4 0x140bedb80
namespace f4m_140bedb80 {
extern int DAT_145a69128;
extern unsigned char DAT_145a69120[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bd1c30();

void* FUN_140bedb80()
{
    if ((DAT_145a69128 & 1) == 0)
    {
        DAT_145a69128 = DAT_145a69128 | 1;
        FUN_141b41d40(DAT_145a69120, "RobotModMenu");
        FUN_142936bcc(FUN_142bd1c30);
    }
    return DAT_145a69120;
}
}   // namespace f4m_140bedb80

// @f4 0x140bedc00
namespace f4m_140bedc00 {
struct BSTTupleBGSPerkUint;  // BSTTuple<BGSPerk*,uint>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTTupleBGSPerkUintArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BSTTuple<BGSPerk*,uint>) */);
}
}   // namespace f4m_140bedc00

// @f4 0x140bedc40
namespace f4m_140bedc40 {
struct BSTTupleBGSPerkUint;  // BSTTuple<BGSPerk*,uint>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSPerkUintArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 16  /* sizeof(BSTTuple<BGSPerk*,uint>) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSPerk*,uint>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140bedc40

// @f4 0x140bedcd0
namespace f4m_140bedcd0 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void FUN_141b11260(Record16* first, Record16* second, Record16* result, uint64_t size);

void FUN_140bedcd0(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    FUN_141b11260(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_140bedcd0

// @f4 0x140bedd10
namespace f4m_140bedd10 {
void FUN_141b11260(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void FUN_140bedd10(void* apA, void* apB)
{
	char acBuffer[16];
	FUN_141b11260(apA, apB, acBuffer, 16);
}
}   // namespace f4m_140bedd10

// @f4 0x140beddf0
namespace f4m_140beddf0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140beddf0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140beddf0

// @f4 0x140bede40
namespace f4m_140bede40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bede40(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140bede40
