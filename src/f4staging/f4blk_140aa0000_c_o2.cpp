// src/f4staging/f4blk_140aa0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>

// @f4 0x140aac160
namespace f4m_140aac160 {
void FUN_140ab0930(void* first, void* second, uint32_t mode);  // the mode-0 step
bool FUN_140ab0b00(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140ab0930 and succeeds; other modes go to 0x140ab0b00.
bool FUN_140aac160(void* first, void* second, uint32_t mode)
{
    if (mode == 0) {
        FUN_140ab0930(first, second, mode);
        return true;
    }
    return FUN_140ab0b00(first, second, mode);
}
}   // namespace f4m_140aac160

// @f4 0x140aac180
namespace f4m_140aac180 {
void FUN_140ab09b0(void* first, void* second, uint32_t mode);  // the mode-0 step
bool FUN_140ab0bb0(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140ab09b0 and succeeds; other modes go to 0x140ab0bb0.
bool FUN_140aac180(void* first, void* second, uint32_t mode)
{
    if (mode == 0) {
        FUN_140ab09b0(first, second, mode);
        return true;
    }
    return FUN_140ab0bb0(first, second, mode);
}
}   // namespace f4m_140aac180

// @f4 0x140aac1a0
namespace f4m_140aac1a0 {
void FUN_140ab0a30(void* first, void* second, uint32_t mode);  // the mode-0 step
bool FUN_140ab0c60(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140ab0a30 and succeeds; other modes go to 0x140ab0c60.
bool FUN_140aac1a0(void* first, void* second, uint32_t mode)
{
    if (mode == 0) {
        FUN_140ab0a30(first, second, mode);
        return true;
    }
    return FUN_140ab0c60(first, second, mode);
}
}   // namespace f4m_140aac1a0

// @f4 0x140aac400
namespace f4m_140aac400 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140aac400(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aac400

// @f4 0x140aac450
namespace f4m_140aac450 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140aac450(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aac450

// @f4 0x140aac4a0
namespace f4m_140aac4a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140aac4a0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aac4a0

// @f4 0x140aac4f0
namespace f4m_140aac4f0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140aac4f0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aac4f0

// @f4 0x140aac540
namespace f4m_140aac540 {
uint32_t FUN_140aac540(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 136);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_140aac540

// @f4 0x140aac5a0
namespace f4m_140aac5a0 {
struct ListenerArray_140aac5a0 {
    uint32_t unk00;          
    uint32_t unk04;          
    void** unk08;            
    uint32_t unk10;          
    uint32_t unk14;          
    uint32_t unk18;          
    uint32_t unk1c;          
    uint32_t unk20;          
    uint32_t unk24;          
    uint32_t unk28;          
    uint32_t unk2c;          
    uint32_t unk30;          
    uint32_t unk34;          
    uint32_t unk38;          
    uint32_t unk3c;          
    uint32_t unk40;          
    uint32_t unk44;          
    uint32_t unk48;          
    uint32_t unk4c;          
    uint32_t unk50;          
    uint32_t unk54;          
    uint32_t unk58;          
    uint32_t unk5c;          
    uint32_t unk60;          
    uint32_t unk64;          
    uint32_t unk68;          
    uint32_t unk6c;          
    uint32_t unk70;          
    uint32_t unk74;          
    uint32_t unk78;          
    uint32_t unk7c;          
    uint32_t unk80;          
    uint32_t unk84;          
    uint32_t count;          
};

uint32_t FUN_140aac5a0(ListenerArray_140aac5a0* array, void** item)
{
    uint32_t found = UINT32_MAX;
    uint32_t count = array->count;
    for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i) {
        void** storage = (array->unk00 & 0x80000000) ? (void**)&array->unk08 : array->unk08;
        if (storage[i] == *item)
            found = i;
    }
    return found;
}
}   // namespace f4m_140aac5a0

// @f4 0x140aac600
namespace f4m_140aac600 {
// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    const void* QBuffer() const { if (uiUsingInternalBuffer) return &pBuffer; return pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::QBuffer())[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, unsigned int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != (unsigned int)-1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x140aac600
template <>
unsigned int FindFirstGreaterEqualSorted<float, ArrayQuickSortFunctor<float>, BSTSmallArrayHeapAllocator<104>, float>(const BSTArray<float, BSTSmallArrayHeapAllocator<104>>& arArray, const float& arKey, const ArrayQuickSortFunctor<float>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiResult = (unsigned int)-1;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, uiResult, arbFoundExact);
        if (uiResult == (unsigned int)-1)
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace f4m_140aac600

// @f4 0x140aac720
namespace f4m_140aac720 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140aab2b0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140aac720(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140aab2b0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140aac720

// @f4 0x140aac790
namespace f4m_140aac790 {
class TESObjectREFR;

void FUN_140aac720(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140aac790();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140aac790()
{
    unk18++;
    FUN_140aac720(this);
    unk18--;
}
}   // namespace f4m_140aac790

// @f4 0x140aac7b0
namespace f4m_140aac7b0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140aac720(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140aac7b0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140aac720(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140aac7b0

// @f4 0x140aac7f0
namespace f4m_140aac7f0 {
extern unsigned char DAT_145a66080[];
extern void* DAT_145a66008;
void* FUN_140aad3f0(void*, void*);

void FUN_140aac7f0(void* apArg1)
{
    if (DAT_145a66008 == 0)
    {
        DAT_145a66008 = FUN_140aad3f0(DAT_145a66080, apArg1);
    }
}
}   // namespace f4m_140aac7f0

// @f4 0x140aac820
namespace f4m_140aac820 {
extern unsigned char DAT_145a66010[];
extern void* DAT_145a66000;
void* FUN_140aad4a0(void*, void*);

void FUN_140aac820(void* apArg1)
{
    if (DAT_145a66000 == 0)
    {
        DAT_145a66000 = FUN_140aad4a0(DAT_145a66010, apArg1);
    }
}
}   // namespace f4m_140aac820

// @f4 0x140aac850
namespace f4m_140aac850 {
extern unsigned char DAT_145a66080[];
extern void* DAT_145a66008;
void* FUN_140aad3f0(void*, void*);

void FUN_140aac850(void* apArg1)
{
    if (DAT_145a66008 == 0)
    {
        DAT_145a66008 = FUN_140aad3f0(DAT_145a66080, apArg1);
    }
}
}   // namespace f4m_140aac850

// @f4 0x140aac880
namespace f4m_140aac880 {
extern unsigned char DAT_145a66010[];
extern void* DAT_145a66000;
void* FUN_140aad4a0(void*, void*);

void FUN_140aac880(void* apArg1)
{
    if (DAT_145a66000 == 0)
    {
        DAT_145a66000 = FUN_140aad4a0(DAT_145a66010, apArg1);
    }
}
}   // namespace f4m_140aac880

// @f4 0x140aac8b0
namespace f4m_140aac8b0 {
struct BSTEventSinkCurrentRadiationSourceCount;  // BSTEventSink<CurrentRadiationSourceCount>

// BSTArray<BSTEventSink<CurrentRadiationSourceCount>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CurrentRadiationSourceCount>*, BSTEventSink<CurrentRadiationSourceCount>*>: tells whether two items are the same.
struct BSTEventSinkCurrentRadiationSourceCountEqualFunctor {
    bool operator()(const BSTEventSinkCurrentRadiationSourceCount* a, const BSTEventSinkCurrentRadiationSourceCount* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCurrentRadiationSourceCountPtrArray& array, BSTEventSinkCurrentRadiationSourceCount*& key, BSTEventSinkCurrentRadiationSourceCountEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCurrentRadiationSourceCount**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140aac8b0

// @f4 0x140aac910
namespace f4m_140aac910 {
// IsInArray<BSTEventSink<CurrentRadiationSourceCount>*>  // src: PDB 1.10.155
struct A_140aac910 {
    void** data;
    unsigned long long pad;
    unsigned int count;
};

bool FUN_140aac910(A_140aac910* a1, void** a2)
{
    unsigned int n = a1->count;
    int idx = -1;
    unsigned int i = 0;
    for (; i < n && idx == -1; ++i) {
        if (a1->data[i] == *a2)
            idx = (int)i;
    }
    return idx != -1;
}
}   // namespace f4m_140aac910

// @f4 0x140aac970
namespace f4m_140aac970 {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount* a, const BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray& array, BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount*& key, BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140aac970

// @f4 0x140aac9d0
namespace f4m_140aac9d0 {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray& array, BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140aac9d0

// @f4 0x140aaca30
namespace f4m_140aaca30 {
// Creates the shared registry on first use, then forwards the item to its +0x10 member.
// src: reasoned name unknown; kept as the placeholder.

struct Registry140aaca30 {
    uint8_t unk00[0x10];
    uint8_t member10[8];
};

extern Registry140aaca30* DAT_145a66008;   // the registry
extern uint8_t DAT_145a66080[];            // its storage
extern uint8_t* DAT_1458cec18;

Registry140aaca30* FUN_140aad3f0(void* storage, void* source);
void FUN_140aaf110(void* member, void* item);

void FUN_140aaca30(void* item)
{
    Registry140aaca30* registry = DAT_145a66008;
    if (!registry) {
        registry = FUN_140aad3f0(DAT_145a66080, DAT_1458cec18 + 0x10);
        DAT_145a66008 = registry;
    }
    FUN_140aaf110(registry->member10, item);
}
}   // namespace f4m_140aaca30

// @f4 0x140aaca80
namespace f4m_140aaca80 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65ed8;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65f50;
Owner* FUN_140aa8350(Pool* pool, Part* part);
void FUN_140aaf410(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140aaca80(Item* item)
{
    if (!DAT_145a65ed8)
        DAT_145a65ed8 = FUN_140aa8350(&DAT_145a65f50, &DAT_1458cec18->part);
    FUN_140aaf410(&DAT_145a65ed8->part, item);
}
}   // namespace f4m_140aaca80

// @f4 0x140aacad0
namespace f4m_140aacad0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65618;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65690;
Owner* FUN_140a825a0(Pool* pool, Part* part);
void FUN_140aaf710(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140aacad0(Item* item)
{
    if (!DAT_145a65618)
        DAT_145a65618 = FUN_140a825a0(&DAT_145a65690, &DAT_1458cec18->part);
    FUN_140aaf710(&DAT_145a65618->part, item);
}
}   // namespace f4m_140aacad0

// @f4 0x140aacb20
namespace f4m_140aacb20 {
// Sorts the whole array with a_compare: partitions it once, then sorts the parts on either side of the pivot.

struct SortableArray
{
	uint32_t FUN_140aabd60(void* a_compare, uint32_t a_low, uint32_t a_high);
	void FUN_140aabf00(void* a_compare, uint32_t a_low, uint32_t a_high);
	void FUN_140aacb20(void* a_compare);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint32_t size;   // 70
};

void SortableArray::FUN_140aacb20(void* a_compare)
{
	if (size > 1) {
		uint32_t high = size - 1;
		if (high) {
			uint32_t pivot = FUN_140aabd60(a_compare, 0, high);
			if (pivot)
				FUN_140aabf00(a_compare, 0, pivot - 1);
			if (pivot < size - 1)
				FUN_140aabf00(a_compare, pivot + 1, high);
		}
	}
}
}   // namespace f4m_140aacb20

// @f4 0x140aacba0
namespace f4m_140aacba0 {
struct Tag {};
struct Functor
{
  uint8_t value; // +0x0
};

uint32_t FUN_140aabd60(uint32_t *array, uint64_t functor, uint32_t start, uint32_t end);
void FUN_140aabf00(int64_t array, uint64_t functor, uint32_t start, uint32_t end);

void FUN_140aacba0(int64_t arArray, Tag)
{
  Functor functor = {};
  uint32_t pivot;
  int last;

  if ((1 < *(uint32_t *)(arArray + 0x70)) && (last = *(uint32_t *)(arArray + 0x70) - 1, last != 0)) {
    pivot = FUN_140aabd60((uint32_t *)(arArray), (uint64_t)&functor, 0, (uint32_t)last);
    if (pivot != 0) {
      FUN_140aabf00(arArray, (uint64_t)&functor, 0, pivot - 1);
    }
    if (pivot < *(int *)(arArray + 0x70) - 1U) {
      FUN_140aabf00(arArray, (uint64_t)&functor, pivot + 1, (uint32_t)last);
    }
  }
  return;
}
}   // namespace f4m_140aacba0

// @f4 0x140aacd90
namespace f4m_140aacd90 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray68* FUN_140aacd90(SmallArray68* array)
{
    array->capacityAndFlag = 0x80000000;
    FUN_141b10d00(array);
    return array;
}
}   // namespace f4m_140aacd90

// @f4 0x140aacdc0
namespace f4m_140aacdc0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140aacdc0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140aacdc0

// @f4 0x140aacde0
namespace f4m_140aacde0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140aacde0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140aacde0

// @f4 0x140aace00
namespace f4m_140aace00 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x80 bytes inline (count after the inline space).
struct SmallArray80 : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray80* FUN_140aace00(SmallArray80* array)
{
    array->capacityAndFlag = 0x80000000;
    FUN_141b10d00(array);
    return array;
}
}   // namespace f4m_140aace00
