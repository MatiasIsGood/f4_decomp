// src/f4staging/f4blk_1416f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1416f02d0
namespace f4m_1416f02d0 {
extern char DAT_145b03560;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1416f02d0() const;
};

const void* BGSProcedureRangeExecState::FUN_1416f02d0() const
{
    return &DAT_145b03560;
}
}   // namespace f4m_1416f02d0

// @f4 0x1416f02e0
namespace f4m_1416f02e0 {
struct SpeedContourStream_1416f02e0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual size_t Read(void* data, uint32_t size);

    size_t position;
};

struct SpeedContourArray_1416f02e0 {
    BSTArrayHeapAllocator storage;
    BSTArrayBase elements;
};

struct CollectionAnimationSpeedContour {
    char unknown[0x58];
    SpeedContourArray_1416f02e0 contours;
    uint8_t option;

    void FUN_1416f02e0(SpeedContourStream_1416f02e0* stream, uint32_t version);
};

void FUN_1416ebe00(SpeedContourStream_1416f02e0* stream, uint32_t version,
                   SpeedContourArray_1416f02e0* contours);

void CollectionAnimationSpeedContour::FUN_1416f02e0(SpeedContourStream_1416f02e0* stream, uint32_t version)
{
    FUN_1416ebe00(stream, version, &contours);
    if (version >= 2) {
        stream->position += stream->Read(&option, sizeof(option));
    }
}
}   // namespace f4m_1416f02e0

// @f4 0x1416f0c90
namespace f4m_1416f0c90 {
// src: PC_PDB_2019 0x1416f0c90
class BSFixedString {
public:
    void* pData;

    BSFixedString(const BSFixedString& other);
};

struct BSTObjectArenaScrapAlloc {
    void* pHeap;
};

namespace AnimationSpeedInformationTypes {

struct AnimationStateAdjustment {
    BSFixedString name;
    float value;
    bool flagA;
    bool flagB;
};

} // namespace AnimationSpeedInformationTypes

template <class T, class Alloc, unsigned int Capacity>
class BSTObjectArena : public Alloc {
    void* Reserve();

public:
    template <class NameArg, class ValueArg>
    unsigned int Add(NameArg aP0, ValueArg aP1) {
        T* item = static_cast<T*>(Reserve());
        if (item) {
            item->name.BSFixedString::BSFixedString(aP0);
            float* valueSlot = &item->value;
            *valueSlot = aP1;
            item->flagA = true;
            item->flagB = true;
        }
        return Size - 1;
    }

    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

template unsigned int BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Add<const BSFixedString&, float>(const BSFixedString&, float);
}   // namespace f4m_1416f0c90

// @f4 0x1416f0cf0
namespace f4m_1416f0cf0 {
struct RequestedSpeed {
    uint32_t value;
};

struct SpeedEntry {
    float speed;
    RequestedSpeed requested;
};

// The engine array this function appends to. It keeps its allocator first and the element count at +8.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_1416f0cf0(ArrayObject* object, float value, RequestedSpeed extra)
{
    uint32_t capacity = object->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&object->allocator);
    uint32_t index = object->base.AddUninitialized(functor, capacity, sizeof(SpeedEntry));
    if (index != 0xFFFFFFFF) {
        RequestedSpeed copy = extra;
        SpeedEntry* slot = static_cast<SpeedEntry*>(object->allocator.data) + index;
        if (slot) {
            slot->speed = value;
            slot->requested = copy;
        }
    }
    return index;
}
}   // namespace f4m_1416f0cf0

// @f4 0x1416f0d60
namespace f4m_1416f0d60 {
// src: PC_PDB_2019 0x1416f0d60

class BSScrapArrayAllocator
{
public:
	BSSpinLock lock;	// 0x00
	void* data;			// 0x08
	uint32_t capacity;	// 0x10
	uint32_t pad;		// 0x14
};

namespace AnimationSpeedInformationTypes
{
	struct RequestedSpeed
	{
		float fRequestedSpeed;	// 0x00
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
};

template <class T1, class T2>
struct ArrayEqualFunctor
{
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

template <class T, class Functor, class Allocator, class Value>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const T& arValue, unsigned int uiStartIndex, const Functor& arFunctor);

template <>
unsigned int AddUnique<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>(
	BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>& arArray,
	const AnimationSpeedInformationTypes::RequestedSpeed& arValue)
{
	ArrayEqualFunctor<AnimationSpeedInformationTypes::RequestedSpeed, AnimationSpeedInformationTypes::RequestedSpeed> equalFunctor;
	unsigned int index = Find<AnimationSpeedInformationTypes::RequestedSpeed,
		ArrayEqualFunctor<AnimationSpeedInformationTypes::RequestedSpeed, AnimationSpeedInformationTypes::RequestedSpeed>,
		BSScrapArrayAllocator,
		AnimationSpeedInformationTypes::RequestedSpeed>(arArray, arValue, 0, equalFunctor);
	if (index == static_cast<unsigned int>(-1))
	{
		BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&arArray);
		index = arArray.AddUninitialized(functor, arArray.capacity, 4);
		if (index != static_cast<unsigned int>(-1))
		{
			AnimationSpeedInformationTypes::RequestedSpeed* item =
				&reinterpret_cast<AnimationSpeedInformationTypes::RequestedSpeed*>(arArray.data)[index];
			if (item)
			{
				item->fRequestedSpeed = arValue.fRequestedSpeed;
			}
		}
	}
	return index;
}
}   // namespace f4m_1416f0d60

// @f4 0x1416f0ed0
namespace f4m_1416f0ed0 {
namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
    float speed;
};
}

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1416f0ed0
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_1416f0ed0

// @f4 0x1416f0ff0
namespace f4m_1416f0ff0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1416f0ff0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown1416f0ff0Array;

bool FUN_141b10f40(BSTArrayBase* base, Unknown1416f0ff0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void FUN_1416f3010(Unknown1416f0ff0Array* array, uint32_t count);

// A pair of 32-bit values.
struct Unknown1416f0ff0Item {
    Unknown1416f0ff0Item(const Unknown1416f0ff0Item& other) : first(other.first), second(other.second) {}
    Unknown1416f0ff0Item& operator=(const Unknown1416f0ff0Item& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    uint32_t first;
    uint32_t second;
};

// A position in an array.
template <class T>
class Unknown1416f0ff0Iterator {
public:
    explicit Unknown1416f0ff0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown1416f0ff0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1416f0ff0Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pairs on the heap allocator.
class Unknown1416f0ff0Array {
public:
    typedef Unknown1416f0ff0Item Item;

    Item* Data() const { return static_cast<Item*>(allocator.data); }

    Unknown1416f0ff0Iterator<Item> begin() const
    {
        Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown1416f0ff0Iterator<Item>(first);
    }
    Unknown1416f0ff0Iterator<Item> end() const
    {
        Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown1416f0ff0Iterator<Item>(last);
    }

    void Push(const Item& item)
    {
        Unknown1416f0ff0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Item(item);
        }
    }

    bool CopyTo(Unknown1416f0ff0Array& other) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown1416f0ff0Array::CopyTo(Unknown1416f0ff0Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        FUN_1416f3010(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown1416f0ff0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &other.allocator;
        if (!FUN_141b10f40(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_1416f0ff0
