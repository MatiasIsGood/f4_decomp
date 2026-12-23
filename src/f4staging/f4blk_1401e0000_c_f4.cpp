// src/f4staging/f4blk_1401e0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1401eca60
namespace f4m_1401eca60 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401eca60Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

class Unknown1401eca60Entry;
class Unknown1401eca60Segment;

// The end-of-chain marker shared by the hash tables.
extern Unknown1401eca60Entry DAT_1436dba00;

// The default base bone name.  src: PC_PDB_2019 BSGeometrySegmentFlagData::SegmentBoneDefaultC (static member)
extern const BSFixedString DAT_145c08f00;

// A hash table from segment index to bone name.  src: PC_PDB_2019 BSTHashMap<unsigned int,BSFixedString,BSTDefaultScatterTable>
class Unknown1401eca60Map {
public:
    Unknown1401eca60Map() : capacity(0), freeCount(0), freeIndex(0), sentinel(&DAT_1436dba00), entries(nullptr) {}

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Unknown1401eca60Entry* sentinel;
    uint64_t unk20;
    Unknown1401eca60Entry* entries;
};

// The saved segment flags of a geometry.  src: PC_PDB_2019 BSGeometrySegmentFlagData
class Unknown1401eca60FlagData {
public:
    Unknown1401eca60FlagData() : baseBoneName(DAT_145c08f00) {}

    Unknown1401eca60Map segmentDeltas;
    BSFixedString baseBoneName;
};

// The state of one geometry segment.  src: PC_PDB_2019 VatsEffectTarget::GeometrySegmentState
struct Unknown1401eca60State {
    Unknown1401eca60State() : geometrySegment(nullptr) {}

    Unknown1401eca60Segment* geometrySegment;
    Unknown1401eca60FlagData savedSegmentState;
};

// A BSTArray of segment states on the heap allocator.
class Unknown1401eca60Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Adds a default-constructed state and returns its index.
    // src: PC_PDB_2019 0x1401eca60 (BSTArray<VatsEffectTarget::GeometrySegmentState,BSTArrayHeapAllocator>::Add)
    uint32_t FUN_1401eca60();
};

uint32_t Unknown1401eca60Array::FUN_1401eca60()
{
    Unknown1401eca60Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1401eca60State));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown1401eca60State*>(data) + index) Unknown1401eca60State();
    }
    return index;
}
}   // namespace f4m_1401eca60
