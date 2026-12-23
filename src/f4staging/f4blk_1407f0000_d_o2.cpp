// src/f4staging/f4blk_1407f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <atomic>
#include <stdint.h>
#include <string.h>

// @f4 0x1407fd010
namespace f4m_1407fd010 {
struct BGSStoryEvent;  // BGSStoryEvent

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSStoryEventArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 56  /* sizeof(BGSStoryEvent) */);
}
}   // namespace f4m_1407fd010

// @f4 0x1407fd210
namespace f4m_1407fd210 {
void FUN_1407fd210(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1407fd210

// @f4 0x1407fd270
namespace f4m_1407fd270 {
void FUN_1407fd270(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 56);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1407fd270

// @f4 0x1407fd2d0
namespace f4m_1407fd2d0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1407fd2d0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1407fd2d0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1407fd2d0

// @f4 0x1407fd370
namespace f4m_1407fd370 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1407fd370(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1407fd370(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1407fd370

// @f4 0x1407fd400
namespace f4m_1407fd400 {
void FUN_1407fd400(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1407fd400

// @f4 0x1407fd460
namespace f4m_1407fd460 {
// src: reasoned name - builds a sized handle from a scale factor.
extern float DAT_143845850;
extern void* FUN_141b158f0(void*, float);

struct SizedHandle
{
    void*   handle;  // 0x00
    int64_t size;    // 0x08
    int32_t field10; // 0x10
    bool    field14; // 0x14
};

void BuildSizedHandle(SizedHandle* self, float b)
{
    self->field10 = 0;
    self->field14 = false;
    self->handle = FUN_141b158f0(self, b);
    self->size = static_cast<int64_t>(DAT_143845850 * b);
}
}   // namespace f4m_1407fd460

// @f4 0x1407fd4b0
namespace f4m_1407fd4b0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1407fd4b0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1407fd4b0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1407fd4b0

// @f4 0x1407fd5c0
namespace f4m_1407fd5c0 {
// The live-object counter every reference-counted engine object updates.
// src: reasoned name
extern long DAT_145c08e70;

extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void FUN_141b0f450(void* manager, int* state);

// Returns the block to the engine heap.  src: reasoned name
static inline void FreeBlock(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
}

// The engine's base class for reference-counted objects: the vtable at 0 and
// the count at 8.  src: RTTI (??_7NiRefObject@@6B@)
struct NiRefObject {
    long refCount;  // 0x08

    virtual ~NiRefObject() throw()
    {
        _InterlockedDecrement(&DAT_145c08e70);
    }
    virtual void DeleteThis();
};

// The LOD/scene data object: two heap blocks over the reference base.
// src: RTTI (??_7BGSLOSData@@6B@)
struct BGSLOSData : NiRefObject {
    void* m_pBlock10;  // 0x10
    void* m_pBlock18;  // 0x18

    ~BGSLOSData() throw();
};

// Releases both owned blocks and the reference base.
// src: RTTI (the class key names this destructor; its scalar deleting
// destructor calls it)
BGSLOSData::~BGSLOSData()
{
    FreeBlock(m_pBlock10);
    FreeBlock(m_pBlock18);
}
}   // namespace f4m_1407fd5c0

// @f4 0x1407fd660
namespace f4m_1407fd660 {
bool IsBitSet_1407fdea0(const unsigned char* data, unsigned int bit);

static unsigned int CountZeros(unsigned int word)
{
    unsigned int zeros = 0;
    for (unsigned int probe = 1; !(word & probe); probe <<= 1)
        ++zeros;
    return zeros;
}

class BGSLOSData : public NiRefObject
{
public:
    unsigned char* pLOSData;
    unsigned short* pQuadGridOffsetArray;
    unsigned int uiLOSDataSize;
    unsigned short usIndexCount;

    bool CheckLOS(unsigned int auiOffset, unsigned short ausIndex) const;
};

// src: PC_PDB_2019 0x1407fd660
bool BGSLOSData::CheckLOS(unsigned int auiOffset, unsigned short ausIndex) const
{
    unsigned int pos = 1;
    const unsigned char* header = pLOSData + auiOffset;
    unsigned int uifactors[2];
    uifactors[0] = *header & 0xF;
    uifactors[1] = *header >> 4;
    const unsigned char* bits = header + 1;

    bool state = IsBitSet_1407fdea0(bits, 0);
    unsigned int total = 0;
    do
    {
        unsigned int factor = uifactors[!state];
        unsigned int word = *(const unsigned int*)(bits + (pos >> 3)) >> (pos & 7);
        unsigned int zeros = CountZeros(word);
        unsigned int width = zeros + factor;
        pos += width + 1 + zeros;
        state = !state;
        unsigned int mask = (1u << width) - 1;
        total += (((word >> (zeros + 1)) & mask) | (1u << width)) - (1u << factor) + 1;
    } while (total <= ausIndex);
    return state;
}
}   // namespace f4m_1407fd660

// @f4 0x1407fd750
namespace f4m_1407fd750 {
// src: PC_PDB_2019 0x1407fd750
class BGSLOSData : public NiRefObject
{
public:
    void GetFullLOSData(unsigned int auiOffset, unsigned char* apFullLOSData,
        unsigned int auiStartBit, unsigned int auiCount) const;

private:
    unsigned char* pLOSData;
    unsigned short* pQuadGridOffsetArray;
    unsigned int uiLOSDataSize;
    unsigned short usIndexCount;
};

// src: PC_PDB_2019 0x1407fde70
class BGSLOSUtilities
{
public:
    static void SetBit(unsigned char* data, unsigned int bit, bool value);
    static bool TestBit(unsigned char* data, unsigned int bit);
};

// src: PC_PDB_2019 0x1407fd750
void BGSLOSData::GetFullLOSData(unsigned int auiOffset, unsigned char* apFullLOSData,
    unsigned int auiStartBit, unsigned int auiCount) const
{
    unsigned char* header = pLOSData + auiOffset;
    unsigned int uifactors[2];
    uifactors[0] = *header & 0xF;
    uifactors[1] = *header >> 4;
    unsigned char* compressedData = header + 1;

    unsigned int inputBit = 0;
    unsigned int firstBit = inputBit++;
    bool blocked = BGSLOSUtilities::TestBit(compressedData, firstBit);
    unsigned int outputBit = 0;
    while (outputBit < auiCount)
    {
        unsigned int factor = uifactors[!blocked];
        unsigned int bitOffset = inputBit & 7;
        unsigned int bits = *reinterpret_cast<const unsigned int*>(
            compressedData + (static_cast<size_t>(inputBit) >> 3)) >> bitOffset;

        unsigned int prefixLength = 0;
        unsigned int prefixMask = 1;
        while ((bits & prefixMask) == 0)
        {
            prefixMask <<= 1;
            ++prefixLength;
        }

        unsigned int payloadLength = prefixLength + factor;
        unsigned int runBase = 1u << payloadLength;
        bits >>= prefixLength + 1;
        inputBit += payloadLength + prefixLength + 1;
        unsigned int runLength = ((bits & (runBase - 1)) | runBase) - (1u << factor) + 1;
        if (!blocked)
        {
            unsigned int endBit = outputBit + runLength;
            for (unsigned int bit = outputBit; bit < endBit; ++bit)
            {
                BGSLOSUtilities::SetBit(apFullLOSData, bit + auiStartBit, true);
            }
        }
        blocked = !blocked;
        outputBit += runLength;
    }
}
}   // namespace f4m_1407fd750

// @f4 0x1407fd8a0
namespace f4m_1407fd8a0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x8];
	unsigned int u20;
	unsigned short u24;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_1407fd8a0(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned short auiArg3)
{
	unsigned __int64 v0 = apThis->u10;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u10 = auiArg1;
	apThis->u20 = (unsigned int)auiArg2;
	apThis->u24 = (unsigned short)((unsigned short)auiArg3);
}
}   // namespace f4m_1407fd8a0

// @f4 0x1407fd930
namespace f4m_1407fd930 {
// MemoryManager::Instance globals (src: reasoned)
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void __fastcall FUN_141b0f450(char *a1, unsigned int *a2); // MemoryManager::UpdateInitState
void __fastcall FUN_141b0f2e0(unsigned char *a1, void *a2, int a3); // MemoryManager::Deallocate

// BGSLOSData::SetQuadGridOffsetArray  // src: PDB 1.10.155
// Sets the quad grid offset array, deallocating the previous one.
void __fastcall FUN_1407fd930(void *a_this, unsigned short *apOffsetArray)
{
    unsigned short *pQuadGridOffsetArray = *(unsigned short **)((char *)a_this + 0x18);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450((char *)DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, pQuadGridOffsetArray, 0);
    *(unsigned short **)((char *)a_this + 0x18) = apOffsetArray;
}
}   // namespace f4m_1407fd930

// @f4 0x1407fd9a0
namespace f4m_1407fd9a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1407fd5c0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1407fd9a0(void* object, uint32_t flags)
{
    FUN_1407fd5c0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407fd9a0

// @f4 0x1407fda50
namespace f4m_1407fda50 {
// src: PC_PDB_2019 0x1407fda50

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, ReadGolombCode, LoadValue and CountTrailingZeros with their parameters)
class BitReader
{
public:
    unsigned int ReadGolombCode(unsigned int auiFactor);
    unsigned int LoadValue(unsigned int auiOffset) const;
    unsigned int CountTrailingZeros(unsigned int auiValue) const;

    unsigned char* pInput;
    unsigned int uiPosition;
};

unsigned int BitReader::LoadValue(unsigned int auiOffset) const
{
    return *reinterpret_cast<unsigned int*>(pInput + auiOffset);
}

unsigned int BitReader::CountTrailingZeros(unsigned int auiValue) const
{
    unsigned int uiCount = 0;
    unsigned int uiMask = 1;
    while (!(auiValue & uiMask))
    {
        uiMask += uiMask;
        ++uiCount;
    }
    return uiCount;
}

unsigned int BitReader::ReadGolombCode(unsigned int auiFactor)
{
    unsigned int uiValue = LoadValue(uiPosition >> 3) >> (uiPosition & 7);
    unsigned int uiQuotient = CountTrailingZeros(uiValue);
    unsigned int uiBits = uiQuotient + auiFactor;
    uiPosition += uiQuotient + 1 + uiBits;
    uiValue >>= uiQuotient + 1;
    return ((uiValue & ((1u << uiBits) - 1)) | (1u << uiBits)) - (1u << auiFactor);
}
}   // namespace f4m_1407fda50

// @f4 0x1407fdb60
namespace f4m_1407fdb60 {
class DispatchInterface1407fdb60_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_145a58020;
extern uint64_t DAT_145a58028;

void FUN_1407fdb60(uint64_t arg1)
{
    DAT_145a58020 = static_cast<uint64_t>(0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value2 == 0) {
        DAT_145a58028 = static_cast<uint64_t>(0);
        return;
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        DAT_145a58028 = static_cast<uint64_t>(0);
        return;
    }
    reinterpret_cast<DispatchInterface1407fdb60_21*>(value2)->Invoke();
    DAT_145a58028 = static_cast<uint64_t>(0);
    return;
}
}   // namespace f4m_1407fdb60

// @f4 0x1407fde70
namespace f4m_1407fde70 {
class BGSLOSUtilities {
public:
    static void SetBit(unsigned char* bits, unsigned int index, bool value);
};

// src: PC_PDB_2019 0x1407fde70
void BGSLOSUtilities::SetBit(unsigned char* bits, unsigned int index, bool value) {
    const unsigned int byte = index >> 3;
    index &= 7;
    if (value) {
        bits[byte] |= static_cast<unsigned char>(1u << index);
    } else {
        bits[byte] &= static_cast<unsigned char>(~(1u << index));
    }
}
}   // namespace f4m_1407fde70

// @f4 0x1407fdea0
namespace f4m_1407fdea0 {
// name: bit test in byte array

// src: reasoned name (tests bit `index` of a byte array)
bool IsBitSet_1407fdea0(const uint8_t* bits, uint32_t index)
{
    return (bits[index >> 3] & (1 << (index & 7))) != 0;
}
}   // namespace f4m_1407fdea0

// @f4 0x1407fded0
namespace f4m_1407fded0 {
struct Object;

struct Object
{
	unsigned int u0;
	unsigned int u4;
};



unsigned short FUN_1407fded0(Object* apThis)
{
	unsigned int v0 = apThis->u0;
	if ((v0 + 2) <= 4)
	{
	unsigned int v1 = apThis->u4;
	if ((v1 + 2) <= 4)
	{
	return ((v0 + (v1 * 4)) + 0xc) + v1;
	}
	}
	return 0xffff;
}
}   // namespace f4m_1407fded0

// @f4 0x1407fdf00
namespace f4m_1407fdf00 {
// src: PC_PDB_2019 0x1407fdf00 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (TPointCoord, TPointCoordOps, ...) are ours; bytes no
// member names are gaps named by their offset)

class BSGeometryConstructor;

// src: PDB 1.10.155 (the class template, from its instance BSTPointDefaultOps<int>: its methods are static only, so the class is empty)
template <class TPointCoord>
class BSTPointDefaultOps
{
};

// src: PDB 1.10.155 (the class template, from its instance BSTPoint2Base<int> (the parameter names are ours), the constructors, the copy assignment, members at their offsets, the size, 0x8)
template <class TPointCoord>
class BSTPoint2Base
{
public:
    BSTPoint2Base(const BSTPoint2Base<TPointCoord>&);
    BSTPoint2Base(TPointCoord ax, TPointCoord ay);
    BSTPoint2Base();
    BSTPoint2Base<TPointCoord>& operator=(const BSTPoint2Base<TPointCoord>&);

    TPointCoord x;
    TPointCoord y;
};

// src: PDB 1.10.155 (the class template, from its instance BSTPoint2<int, BSTPointDefaultOps<int> > (the parameter names are ours), bases, the constructors, static members, the size, 0x8)
template <class TPointCoord, class TPointCoordOps>
class BSTPoint2 : public BSTPoint2Base<TPointCoord>, private TPointCoordOps
{
public:
    BSTPoint2(TPointCoord ax, TPointCoord ay);
    BSTPoint2();

    static const BSTPoint2<TPointCoord, TPointCoordOps> ZERO;
    static const BSTPoint2<TPointCoord, TPointCoordOps> UNIT_X;
    static const BSTPoint2<TPointCoord, TPointCoordOps> UNIT_Y;
};

// src: PDB 1.10.155 (the class template, from its instance BSTPoint3Base<int> (the parameter names are ours), the constructors, the copy assignment, members at their offsets, the size, 0xc)
template <class TPointCoord>
class BSTPoint3Base
{
public:
    BSTPoint3Base(const BSTPoint3Base<TPointCoord>&);
    BSTPoint3Base(TPointCoord ax, TPointCoord ay, TPointCoord az);
    BSTPoint3Base();
    BSTPoint3Base<TPointCoord>& operator=(const BSTPoint3Base<TPointCoord>&);

    TPointCoord x;
    TPointCoord y;
    TPointCoord z;
};

// src: PDB 1.10.155 (the class template, from its instance BSTPoint3<int, BSTPointDefaultOps<int> > (the parameter names are ours), bases, the constructors, static members, the size, 0xc)
template <class TPointCoord, class TPointCoordOps>
class BSTPoint3 : public BSTPoint3Base<TPointCoord>, private TPointCoordOps
{
public:
    BSTPoint3(TPointCoord ax, TPointCoord ay, TPointCoord az);
    BSTPoint3();

    static const BSTPoint3<TPointCoord, TPointCoordOps> ZERO;
    static const BSTPoint3<TPointCoord, TPointCoordOps> UNIT_X;
    static const BSTPoint3<TPointCoord, TPointCoordOps> UNIT_Y;
    static const BSTPoint3<TPointCoord, TPointCoordOps> UNIT_Z;
    static const BSTPoint3<TPointCoord, TPointCoordOps> UNIT_ALL;
};

class BGSLOSData;
class BGSLOSQuadGrid;

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 2 to 4, methods ContainsPoint, QMaxCorner, QMinCorner, SetMaxCorner, SetMinCorner, parameter names, static members, members at their offsets, the size, 0x28)
class BGSLOSQuadGrid : public NiRefObject
{
public:
    BGSLOSQuadGrid();

    virtual ~BGSLOSQuadGrid();
    virtual unsigned short GetQuadIndex(const BSTPoint3<int, BSTPointDefaultOps<int> >&) const = 0;
    virtual unsigned int GetQuadOffset(unsigned short) const = 0;
    virtual void CreateDebugGeometry(BSGeometryConstructor&, unsigned char*, unsigned short) const = 0;

    const BSTPoint3<int, BSTPointDefaultOps<int> >& QMinCorner() const;
    const BSTPoint3<int, BSTPointDefaultOps<int> >& QMaxCorner() const;
    bool ContainsPoint(const BSTPoint3<int, BSTPointDefaultOps<int> >&) const;
    void SetMinCorner(const BSTPoint3<int, BSTPointDefaultOps<int> >&);
    void SetMaxCorner(const BSTPoint3<int, BSTPointDefaultOps<int> >&);

    static const unsigned int OVERLAPPING_QUAD_FLAG;

    BSTPoint3<int, BSTPointDefaultOps<int> > MinCorner;
    BSTPoint3<int, BSTPointDefaultOps<int> > MaxCorner;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, methods CheckLOS, GetFullLOSData, QHasOffsets, QIndexCount, QQuadOffset, SetLOSData, SetQuadGridOffsetArray, parameter names, static members, members at their offsets, the size, 0x28)
class BGSLOSData : public NiRefObject
{
public:
    BGSLOSData();

    virtual ~BGSLOSData();

    bool CheckLOS(unsigned int auiOffset, unsigned short ausIndex) const;
    void GetFullLOSData(unsigned int auiOffset, unsigned char* apFullLOSData, unsigned int auiStartBit, unsigned int auiCount) const;
    unsigned short QQuadOffset(unsigned int) const;
    bool QHasOffsets() const;
    unsigned short QIndexCount() const;
    void SetLOSData(unsigned char* apLOSData, unsigned int auiLOSDataSize, unsigned short ausIndexCount);
    void SetQuadGridOffsetArray(unsigned short* apOffsetArray);

    static const unsigned int MAX_OFFSET_BITS;
    static const unsigned int MAX_SIZE;
    static const unsigned int GRID_OFFSET_ARRAY_SIZE;

    unsigned char* pLOSData;
    unsigned short* pQuadGridOffsetArray;
    unsigned int uiLOSDataSize;
    unsigned short usIndexCount;
};

// src: PDB 1.10.155 (class, methods CalculateCellIndex, GetFullLOSData, SetBit, TestBit, parameter names; the size, 0x1)
class BGSLOSUtilities
{
public:
    static void SetBit(unsigned char* apBuffer, unsigned int auiBit, bool abValue)
    {
        const unsigned int uiByte = auiBit >> 3;
        const unsigned int uiBit = auiBit & 7;
        if (abValue)
            apBuffer[uiByte] |= 1 << uiBit;
        else
            apBuffer[uiByte] &= ~(1 << uiBit);
    }

    static bool TestBit(unsigned char* apBuffer, unsigned int auiBit);
    static unsigned short CalculateCellIndex(const BSTPoint2<int, BSTPointDefaultOps<int> >& arCellOffset);
    static unsigned char* GetFullLOSData(unsigned short ausQuadIndex, BGSLOSQuadGrid* apGrid, BGSLOSData* apLOSData);

private:
    unsigned char unknown000[0x1];
};

// src: PC_PDB_2019 0x1407fdf00
unsigned char* BGSLOSUtilities::GetFullLOSData(unsigned short ausQuadIndex, BGSLOSQuadGrid* apGrid, BGSLOSData* apLOSData)
{
    const unsigned int uiSize = (apLOSData->usIndexCount + 7) >> 3;
    unsigned char* pFullLOSData =
        static_cast<unsigned char*>(MemoryManager::Instance().Allocate(uiSize, 0, false));
    memset(pFullLOSData, 0, uiSize);

    for (unsigned short usIndex = 0; usIndex < ausQuadIndex; ++usIndex)
    {
        const unsigned int uiOffset = apGrid->GetQuadOffset(usIndex);  // Q14: the quad offset, kept for the bytes (the PDB lists no such local; written in the call the target DIFFERS)
        if (apLOSData->CheckLOS(uiOffset, ausQuadIndex - usIndex - 1))
            SetBit(pFullLOSData, usIndex, true);
    }

    SetBit(pFullLOSData, ausQuadIndex, true);
    const unsigned int uiQuadOffset = apGrid->GetQuadOffset(ausQuadIndex);  // Q14: this quad's offset, kept for the bytes (the PDB lists no such local; written in the call the target DIFFERS)
    apLOSData->GetFullLOSData(uiQuadOffset, pFullLOSData, ausQuadIndex + 1,
                              apLOSData->usIndexCount - ausQuadIndex - 1);
    return pFullLOSData;
}
}   // namespace f4m_1407fdf00
