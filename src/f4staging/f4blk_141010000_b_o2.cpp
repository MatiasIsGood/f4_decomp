// src/f4staging/f4blk_141010000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14101b0c0
namespace f4m_14101b0c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoverSearch;

void FUN_14100ac40(CombatCoverSearch* object);  // CombatCoverSearch's destructor

// src: RTTI (slot 0 of CombatCoverSearch's vtable, .?AVCombatCoverSearch@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatCoverSearch* object, unsigned int flags)
{
    FUN_14100ac40(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14101b0c0

// @f4 0x14101b120
namespace f4m_14101b120 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoverSearchDebugData;

void FUN_141019720(CombatCoverSearchDebugData* object);  // CombatCoverSearchDebugData's destructor

// src: RTTI (slot 0 of CombatCoverSearchDebugData's vtable, .?AVCombatCoverSearchDebugData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatCoverSearchDebugData* object, unsigned int flags)
{
    FUN_141019720(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14101b120

// @f4 0x14101b180
namespace f4m_14101b180 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoverSearchResult;

void FUN_14100b560(CombatCoverSearchResult* object);  // CombatCoverSearchResult's destructor

// src: RTTI (slot 0 of CombatCoverSearchResult's vtable, .?AVCombatCoverSearchResult@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatCoverSearchResult* object, unsigned int flags)
{
    FUN_14100b560(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14101b180

// @f4 0x14101b1e0
namespace f4m_14101b1e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatEnterCoverPathController;

void FUN_1410197b0(CombatEnterCoverPathController* object);  // CombatEnterCoverPathController's destructor

// src: RTTI (slot 0 of CombatEnterCoverPathController's vtable, .?AVCombatEnterCoverPathController@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatEnterCoverPathController* object, unsigned int flags)
{
    FUN_1410197b0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14101b1e0

// @f4 0x14101b240
namespace f4m_14101b240 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMantlePathController;

void FUN_141012e60(CombatMantlePathController* object);  // CombatMantlePathController's destructor

// src: RTTI (slot 0 of CombatMantlePathController's vtable, .?AVCombatMantlePathController@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMantlePathController* object, unsigned int flags)
{
    FUN_141012e60(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14101b240

// @f4 0x14101b2d0
namespace f4m_14101b2d0 {
struct ArrayRecord;

struct HeapArrayAllocator
{
    ArrayRecord* entries;
    uint32_t capacity;
};

struct AllocatorFunctor
{
    const void* vtable;
    HeapArrayAllocator* allocator;
};

struct RecordArray
{
    HeapArrayAllocator allocator;
    uint32_t count;

    uint32_t FUN_14101b2d0(const ArrayRecord& record);
};

extern const void* const DAT_142c4a948[];
uint32_t FUN_141b10d80(uint32_t* count, AllocatorFunctor* allocator,
                      uint32_t capacity, uint32_t elementSize);
void FUN_141014b50(RecordArray* array, uint32_t index, uint32_t count, const ArrayRecord& record);

uint32_t RecordArray::FUN_14101b2d0(const ArrayRecord& record)
{
    const uint32_t recordSize = 0x58;
    AllocatorFunctor allocatorFunctor = { DAT_142c4a948, &allocator };
    uint32_t index = FUN_141b10d80(&count, &allocatorFunctor, allocator.capacity, recordSize);
    if (index != uint32_t(-1))
        FUN_141014b50(this, index, 1, record);
    return index;
}
}   // namespace f4m_14101b2d0

// @f4 0x14101b340
namespace f4m_14101b340 {
// src: RTTI (class key and template parameter)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return (capacity & 0x80000000) ? localBuffer : heapBuffer; }

    uint32_t capacity;   // bit 31: the local buffer is in use
    union {
        void* heapBuffer;
        char localBuffer[N];
    };
};

// A 24-byte record of six 32-bit values; its meaning is not identified yet.  src: reasoned name
struct Record_14101b340
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
};

// A small array of records with room for 16 of them in place.  src: reasoned name
struct RecordArray_14101b340
{
    BSTSmallArrayHeapAllocator<0x180> allocator;  // 000
    BSTArrayBase base;                            // 188
};

// Appends a copy of one record and returns its index (0xFFFFFFFF when the array cannot grow).
uint32_t FUN_14101b340(RecordArray_14101b340* records, const Record_14101b340& record)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x180> > functor(&records->allocator);
    uint32_t index = records->base.AddUninitialized(functor, records->allocator.capacity & 0x7FFFFFFF, sizeof(Record_14101b340));
    if (index != 0xFFFFFFFF) {
        new (static_cast<Record_14101b340*>(records->allocator.QBuffer()) + index) Record_14101b340(record);
    }
    return index;
}
}   // namespace f4m_14101b340

// @f4 0x14101b3e0
namespace f4m_14101b3e0 {
// CombatCoverEdgeSegment
struct CombatCoverEdgeSegment {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
    uint32_t value5;
};

// BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>
struct CombatCoverEdgeSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const CombatCoverEdgeSegment& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t CombatCoverEdgeSegmentArray::Add(const CombatCoverEdgeSegment& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatCoverEdgeSegment));
    if (index != (uint32_t)-1) {
        new (&static_cast<CombatCoverEdgeSegment*>(data)[index]) CombatCoverEdgeSegment(item);
    }
    return index;
}
}   // namespace f4m_14101b3e0

// @f4 0x14101b470
namespace f4m_14101b470 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108;
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20;
};

struct StackObj50
{
    int m0;
};

unsigned char FUN_140076460(Object2*, void*, int, void*, void*, void*);
void FUN_140077260(Object2*);
void FUN_141b10830(void*, void*, int);

void FUN_14101b470(Object* apArg1, void* apArg2)
{
    StackObj50 tmp;
    char tmp2;
    Object2* sub = (Object2*)&apArg1->m108;
    FUN_141b10830(&tmp, apArg2, 0);
    int value2 = tmp.m0;
    if ((FUN_140076460(sub, sub->m20, tmp.m0, &apArg2, &apArg2, &tmp2)) == 0)
    {
        do
        {
            FUN_140077260(sub);
        } while ((FUN_140076460(sub, sub->m20, value2, &apArg2, &apArg2, &tmp2)) == 0);
    }
}
}   // namespace f4m_14101b470

// @f4 0x14101bc00
namespace f4m_14101bc00 {
extern "C" void FUN_141014410(void* array, unsigned char height, float length);

template<class T> inline T MinValue(T a, T b) { return b < a ? b : a; }
template<class T> inline T MaxValue(T a, T b) { T result = b; if (a > b) result = a; return result; }

namespace {
struct CoverHeightArray
{
    uint8_t pad00[0x210];
    uint8_t minHeight;
    uint8_t maxHeight;

    // src: PC_PDB_2019 0x14101bc00
    void AddHeight(unsigned char aucHeight, float afLength)
    {
        FUN_141014410(this, aucHeight, afLength);
        minHeight = MinValue(aucHeight, minHeight);
        maxHeight = MaxValue(maxHeight, aucHeight);
    }
};
}

void FUN_14101bc00(CoverHeightArray* obj, unsigned char aucHeight, float afLength)
{
    obj->AddHeight(aucHeight, afLength);
}
}   // namespace f4m_14101bc00
