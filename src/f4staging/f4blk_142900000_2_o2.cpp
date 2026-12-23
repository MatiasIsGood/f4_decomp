// src/f4staging/f4blk_142900000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142902270
namespace f4m_142902270 {
struct State_142902270
{
    float unk00[3];              
    uint32_t key;                
    float unk10[3];              
    union {
        uint32_t packed;         
        struct {
            uint8_t countByte;   
            uint8_t direction;   
            uint8_t flags;       
            uint8_t unk1f;       
        } bytes;
    };
};

struct Node_142902270
{
    State_142902270 state;       
    uint32_t type;               
    uint32_t value;              
};

struct Data_142902270
{
    uint8_t unk00[8];            
    uint32_t* bitArray;          
    uint8_t unk10[0x20];         
    int32_t count;               
    Node_142902270 nodes[1];     
};

int32_t FUN_1428e3630(Data_142902270* data, int32_t key);

inline uint8_t GetDirection(const Data_142902270* data, int32_t key)
{
    return (uint8_t)((data->bitArray[(key * 2) >> 5] >> ((key & 0xf) * 2)) & 3);
}

void FUN_142902270(Data_142902270* data, int32_t mode, float newValue, uint8_t flag,
                   uint32_t valueA, uint32_t valueB)
{
    int32_t extra = 0;
    int32_t isThree = (mode == 3);

    if (isThree)
    {
        int32_t index = data->count;
        data->nodes[index + 1].state = data->nodes[index].state;
    }

    extra = (flag != 0) & isThree;

    int32_t index = data->count;
    int32_t key = (int32_t)data->nodes[index].state.key;
    int32_t result = FUN_1428e3630(data, key);
    int32_t slot = result + result;
    int32_t direction = data->nodes[data->count].state.bytes.direction;

    if (mode & 2)
    {
        Node_142902270& node = data->nodes[data->count + ((extra ^ 1) & isThree)];
        node.state.key = (uint32_t)slot;
        node.state.bytes.direction = GetDirection(data, slot);
        node.value = valueB;
        node.type = 2;
        node.state.unk00[direction] = newValue;
        ++node.state.bytes.countByte;
        uint8_t mask = (uint8_t)(1 << (2 * direction));
        node.state.bytes.flags &= (uint8_t)~mask;
    }

    if (mode & 1)
    {
        Node_142902270& node = data->nodes[data->count + extra];
        int32_t oddSlot = slot - 1;
        node.state.key = (uint32_t)oddSlot;
        node.state.bytes.direction = GetDirection(data, oddSlot);
        node.type = 1;
        node.value = valueA;
        node.state.unk10[direction] = newValue;
        ++node.state.bytes.countByte;
        uint8_t mask = (uint8_t)(2 << (2 * direction));
        node.state.bytes.flags &= (uint8_t)~mask;
    }

    data->count += isThree;
}
}   // namespace f4m_142902270

// @f4 0x142902670
namespace f4m_142902670 {
// src: reasoned layouts. Umbra class and member names from the symbol map (KDTree::getLUTSize 0x1428e28f0,
// ImpTile::getTreeData 0x142904a40 returning DataArray, KDTreePointLocator 0x1429028d0); field roles from the verified
// traversal siblings 0x1429052e0 and 0x1429051c0 and the kept tree-traversal initialiser 0x1428e3180.
namespace Umbra
{
class Vector3
{
public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}

    float x;
    float y;
    float z;
};

class AABB
{
public:
    Vector3 m_min;
    Vector3 m_max;
};

class KDTree
{
public:
    KDTree() : m_numNodes(0), m_treeData(0) {}
    // Q14: the bit-vector dword count is used unsigned (the game zero-extends the shifted count for the pointer)
    KDTree(int numNodes, const uint32_t* treeData)
        : m_numNodes(numNodes), m_treeData(treeData), m_lut(treeData + (uint32_t)((numNodes * 2 + 31) >> 5))
    {
    }

    static int getLUTSize(int numNodes);

    int m_numNodes;
    const uint32_t* m_treeData;
    const uint32_t* m_lut;
};

class DataArray
{
public:
    DataArray() : m_base(0), m_offset(0), m_elemSize(0), m_count(0) {}
    DataArray(const void* base, uint32_t offset, uint32_t elemSize, int count)
        : m_base(base), m_offset(offset), m_elemSize(elemSize), m_count(count)
    {
    }

    const void* getPtr() const
    {
        const void* p = 0;
        if (m_offset)
            p = (const uint8_t*)m_base + m_offset;
        return p;
    }

    const void* m_base;
    uint32_t m_offset;
    uint32_t m_elemSize;
    int m_count;
};

class ImpTile
{
public:
    int getNumNodes() const { return m_treeHeader >> 5; }
    AABB getAABB() const { return m_aabb; }
    DataArray getTreeData() const
    {
        const int numNodes = getNumNodes();
        return DataArray(this, m_treeDataOffset, 4, ((numNodes * 2 + 31) >> 5) + (KDTree::getLUTSize(numNodes) >> 2));
    }
    DataArray getSplitValues() const { return DataArray(this, m_splitValueOffset, 4, m_numSplitValues); }

    AABB m_aabb;
    uint32_t m_treeHeader;
    uint32_t m_treeDataOffset;
    uint32_t unk20;
    int m_numSplitValues;
    uint32_t m_splitValueOffset;
};
}

// A box on the traversal stack: bounds, node index, split side and axis, and a face mask.
struct TraversalBox
{
    TraversalBox() : nodeIndex(-1) {}

    Umbra::Vector3 minimum;
    int32_t nodeIndex;
    Umbra::Vector3 maximum;
    uint8_t side;
    uint8_t axis;
    uint8_t faceMask;
    uint8_t unk1f;
};

struct TraversalEntry
{
    TraversalBox box;
    uint32_t childFlags;
    uint32_t pointMask;
};

// The tree a traversal walks: the node bits and the split-plane values.
struct TreeData
{
    Umbra::KDTree tree;
    Umbra::DataArray splits;
};

struct TraversalStack
{
    // src: the kept copy of this initialiser is 0x1428e3180 (another unit)
    void init(const TreeData& data, const Umbra::AABB& bounds)
    {
        top = -1;
        this->data = data;
        if (data.tree.m_numNodes != 0)
        {
            TraversalBox root;
            root.minimum.x = bounds.m_min.x;
            root.minimum.y = bounds.m_min.y;
            root.minimum.z = bounds.m_min.z;
            root.nodeIndex = 0;
            root.maximum.x = bounds.m_max.x;
            root.maximum.y = bounds.m_max.y;
            root.maximum.z = bounds.m_max.z;
            root.side = 0;
            root.axis = data.tree.m_treeData[0] & 3;
            root.faceMask = 0x3f;
            root.unk1f = 0;
            entries[0].box = root;
            top = 0;
        }
    }

    TreeData data;
    int32_t top;
    TraversalEntry entries[40];
};

struct BoxTraversal
{
    void* unk00;
    TraversalStack stack;
    bool useInitialMask;
};

struct QueryContext;

// The tile node visualizer walked by 0x142903700: a box traversal of the tile's tree plus the tile, the query context
// and the node data value to look for.
struct NodeVisualizer : BoxTraversal
{
    NodeVisualizer(QueryContext* context, const Umbra::ImpTile* tile, uint32_t target);

    const Umbra::ImpTile* tile;
    QueryContext* context;
    uint32_t target;
};

// src: reasoned name (unknown; the constructor of the tile node visualizer walked by 0x142903700)
NodeVisualizer::NodeVisualizer(QueryContext* context, const Umbra::ImpTile* tile, uint32_t target)
    : tile(tile), context(context), target(target)
{
    const Umbra::DataArray splits = tile->getSplitValues();
    const Umbra::DataArray treeData = tile->getTreeData();
    TreeData data = {Umbra::KDTree(tile->getNumNodes(), (const uint32_t*)treeData.getPtr()), splits};
    stack.init(data, tile->getAABB());
    useInitialMask = true;
}
}   // namespace f4m_142902670

// @f4 0x1429028d0
namespace f4m_1429028d0 {
namespace Umbra
{

struct Vector3_1429028d0
{
    float x;
    float y;
    float z;

    Vector3_1429028d0()
        : x(0.0f)
        , y(0.0f)
        , z(0.0f)
    {
    }
};

struct KDTreeStackEntry_1429028d0
{
    Vector3_1429028d0 min;
    int32_t nodeIndex;
    Vector3_1429028d0 max;
    uint8_t flags;
    uint8_t axis;
    uint16_t mask;
    uint32_t unk20;
    uint8_t unk24;
    uint8_t unk25;
    uint8_t unk26;
    uint8_t unk27;

    KDTreeStackEntry_1429028d0()
        : min()
        , nodeIndex(-1)
        , max()
    {
    }
};

struct KDTreeSplitPlanes_1429028d0
{
    const void* base;
    int32_t byteOffset;
    int32_t stride;
    int32_t count;

    KDTreeSplitPlanes_1429028d0()
        : base(nullptr)
        , byteOffset(0)
        , stride(0)
        , count(0)
    {
    }
};

struct KDTreeData_1429028d0
{
    int32_t nodeCount;
    const void* nodes;
    const void* extra;
    KDTreeSplitPlanes_1429028d0 splitPlanes;

    KDTreeData_1429028d0()
        : nodeCount(0)
        , nodes(nullptr)
        , splitPlanes()
    {
    }
};

struct KDTreeTraversal_1429028d0
{
    KDTreeData_1429028d0 data;
    int32_t stackTop;
    KDTreeStackEntry_1429028d0 stack[40];
};

struct KDTreePointLocator
{
    Vector3_1429028d0 point;
    KDTreeTraversal_1429028d0 traversal;
    bool checkBounds;

    KDTreePointLocator();
};

// src: reasoned (Umbra KDTree point-locator constructor called by 0x142903fa0 before 0x1428e2450; initializes point, TreeTraversal data, and 40-entry node stack)
KDTreePointLocator::KDTreePointLocator()
{
}

} // namespace Umbra
}   // namespace f4m_1429028d0

// @f4 0x142902930
namespace f4m_142902930 {
// Umbra visibility query context. Layout matches the destructor at
// 0x142902c00; field names other than the callee are guesses.
namespace Umbra
{
// Bump allocator that takes its block from the top of a parent allocator.
struct StackAlloc
{
    StackAlloc(StackAlloc* pParent) :
        parent(pParent)
    {
        size_t size = (pParent->end - pParent->current - 16) & ~(size_t)15;
        start = (uint8_t*)pParent->allocate(size, NULL);
        current = start;
        end = start + size;
        capacity = end - start;
    }
    void* allocate(size_t size, const char* info)
    {
        size = (size + 15) & ~(size_t)15;
        if (current + size > end)
            return NULL;
        uint8_t* p = current;
        current += size;
        return p;
    }

    StackAlloc* parent;    // 00
    uint8_t* start;        // 08
    uint8_t* end;          // 10
    uint8_t* current;      // 18
    size_t capacity;       // 20
};

class TagManager
{
public:
    uint32_t uiUnknown00;  // meaning unknown
    int iTag;              // 04
};

struct QueryState
{
    TagManager getTagManager() const;

    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    StackAlloc* allocator; // 98
};

// Saves the current tag and restores it on destruction.
struct ScopedTag
{
    ScopedTag() :
        pManager(NULL),
        iSavedTag(-1)
    {
    }

    TagManager* pManager;  // 00
    int iSavedTag;         // 08
};

// Holds the old SSE exception mask bits.
struct FPUStateScope
{
    uint32_t uiSavedState; // 00
};

class QueryContext
{
public:
    enum
    {
        kNumStats = 13
    };

    QueryContext(QueryState* pState, uint32_t uiFlags);

    QueryState* state;           // 00
    StackAlloc allocator;        // 08
    int iUnknown30;              // meaning unknown
    int error;                   // 34
    uint32_t flags;              // 38
    ScopedTag kSavedTag;         // 40
    TagManager kTagManager;      // 50
    FPUStateScope kFPUState;     // 58
    uint64_t uiUnknown60;        // meaning unknown
    int* stats;                  // 68
};
}

// src: reasoned name (constructor of the context torn down at 0x142902c00)
Umbra::QueryContext::QueryContext(QueryState* pState, uint32_t uiFlags) :
    state(pState),
    allocator(pState->allocator),
    iUnknown30(0),
    error(0),
    flags(uiFlags),
    kTagManager(pState->getTagManager()),
    uiUnknown60(0)
{
    // Mask all SSE exceptions for the query; keep the old mask bits.
    uint32_t uiState = _mm_getcsr() & 0x1f80;
    _mm_setcsr(_mm_getcsr() | 0x1f80);
    kFPUState.uiSavedState = uiState;
    // Counter block with a 16-byte header that holds the element count.
    int* pBlock = (int*)allocator.allocate(16 + kNumStats * sizeof(int), NULL);
    pBlock[0] = kNumStats;
    stats = pBlock + 4;
    for (int i = 0; i < kNumStats; i++)
        stats[i] = -1;
}
}   // namespace f4m_142902930

// @f4 0x142902a40
namespace f4m_142902a40 {
struct Buffer_142902a40
{
    uint8_t* unk00;                
    uint8_t* unk08;                
    uint8_t* unk10;                
    uint8_t* unk18;                
    uint64_t unk20;                
};

struct Object_142902a40
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    uint64_t unk20;                
    uint64_t unk28;                
    uint64_t unk30;                
    uint32_t unk38;                
    uint64_t unk40;                
    Buffer_142902a40 unk48;        
    uint64_t unk70;                
    uint64_t unk78;                
    uint64_t unk80;                
    uint64_t unk88;                
    uint64_t unk90;                
    Buffer_142902a40* unk98;       
    uint32_t unkA0;                
    uint32_t unkA4;                
    uint32_t unkA8;                
    uint32_t unkAC;                
    uint32_t unkB0;                
    uint64_t unkB8;                
    uint64_t unkC0;                
    uint64_t unkC8;                
};

Object_142902a40* FUN_142902a40(Object_142902a40* object, uint8_t* buffer, uint64_t size)
{
    uint64_t zero = 0;
    Buffer_142902a40* nested = &object->unk48;
    uint8_t* aligned = reinterpret_cast<uint8_t*>((uintptr_t)(buffer + 15) & ~(uintptr_t)15);
    object->unk00 = zero;
    uint8_t* end = buffer + size;
    object->unk08 = zero;
    object->unk10 = zero;
    object->unk18 = zero;
    object->unk20 = zero;
    object->unk30 = zero;
    object->unk38 = (uint32_t)zero;
    object->unk40 = zero;

    nested->unk10 = end;
    nested->unk00 = reinterpret_cast<uint8_t*>(zero);

    nested->unk08 = aligned;
    nested->unk18 = aligned;
    nested->unk20 = static_cast<uint64_t>(end - aligned);

    object->unk78 = zero;
    object->unk80 = zero;
    object->unk70 = zero;
    object->unk88 = zero;
    object->unk90 = zero;

    object->unk98 = nested;
    object->unkA0 = 1;
    object->unkA4 = 1;
    object->unkA8 = 1;

    Object_142902a40* result = object;
    (&object->unkB0)[0] = 0xffffffff;
    (&object->unkB8)[0] = zero;
    (&object->unkC0)[0] = zero;
    (&object->unkC8)[0] = zero;

    return result;
}
}   // namespace f4m_142902a40

// @f4 0x142902af0
namespace f4m_142902af0 {
// FUN_142902af0: a sub-arena that takes all of the parent arena's free space (unnamed in every source).

struct LinearArena
{
    char* Allocate(size_t size)
    {
        char* p = cur;
        if (p + ((size + 15) & ~(size_t)15) > end)
            return 0;
        cur = p + ((size + 15) & ~(size_t)15);
        return p;
    }

    void* unk00;    // 00
    void* unk08;    // 08
    char* end;      // 10
    char* cur;      // 18
};

struct SubArena
{
    SubArena* FUN_142902af0(LinearArena* parent);   // constructor body; unnamed in every source

    LinearArena* pParent;   // 00
    char* begin;            // 08
    char* end;              // 10
    char* cur;              // 18
    size_t capacity;        // 20
};

SubArena* SubArena::FUN_142902af0(LinearArena* parent)
{
    pParent = parent;
    size_t size = (parent->end - parent->cur - 16) & ~(size_t)15;
    char* p = parent->Allocate(size);
    begin = p;
    cur = p;
    end = p + size;
    capacity = end - p;
    return this;
}
}   // namespace f4m_142902af0

// @f4 0x142902b40
namespace f4m_142902b40 {
struct Range
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
};

Range* FUN_142902b40(Range* range, uint64_t start, uint64_t length)
{
    uint64_t alignedStart = (start + 0xf) & 0xfffffffffffffff0ULL;
    uint64_t end = start + length;
    range->unknown000 = 0;
    range->unknown010 = end;
    range->unknown008 = alignedStart;
    range->unknown018 = alignedStart;
    range->unknown020 = end - alignedStart;
    return range;
}
}   // namespace f4m_142902b40

// @f4 0x142902b70
namespace f4m_142902b70 {
struct Object
{
	volatile unsigned __int64 u0;
	volatile unsigned int u8;
	volatile unsigned int uc;
	volatile unsigned __int64 u10;
	volatile unsigned int u18;
};


Object* FUN_142902b70(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->uc = 0xffffffff;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_142902b70

// @f4 0x142902b90
namespace f4m_142902b90 {
struct Object
{
	volatile unsigned __int64 u0;
	volatile unsigned int u8;
	volatile unsigned int uc;
	volatile unsigned __int64 u10;
	volatile unsigned int u18;
};


Object* FUN_142902b90(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->uc = 0xffffffff;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_142902b90

// @f4 0x142902bb0
namespace f4m_142902bb0 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword4To0And4To4(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[1];
    dest[1] = src[1];
    return dest;
}
}   // namespace f4m_142902bb0

// @f4 0x142902bc0
namespace f4m_142902bc0 {
// A pair of 32-bit values at +0x0 and +0x4.
struct IntPair_142902bc0
{
	int m_first;   // 00
	int m_second;  // 04

	IntPair_142902bc0* FUN_142902bc0(int a_value);
};

// Sets both values to a_value and returns the pair.
IntPair_142902bc0* IntPair_142902bc0::FUN_142902bc0(int a_value)
{
	m_first = a_value;
	m_second = a_value;
	return this;
}
}   // namespace f4m_142902bc0

// @f4 0x142902bd0
namespace f4m_142902bd0 {
namespace Umbra {

// The array an ArrayMapper fills (only the field it writes).
struct MappedArray {
    uint32_t capacity;
    uint32_t count;
};

// ArrayMapper: maps the elements of an array while they are built.
class ArrayMapper {
public:
    ~ArrayMapper();  // src: modding community (Buffout 4 PDB)

private:
    void* base;
    void* elements;
    size_t elementSize;
    MappedArray* target;  // 0x18
    uint32_t count;       // 0x20
};

// Writes the final element count back to the target array.
ArrayMapper::~ArrayMapper()
{
    if (target) {
        target->count = count;
    }
}

}  // namespace Umbra
}   // namespace f4m_142902bd0

// @f4 0x142902bf0
namespace f4m_142902bf0 {
// Does nothing (an empty override or callback).
void FUN_142902bf0()
{
}
}   // namespace f4m_142902bf0

// @f4 0x142902c00
namespace f4m_142902c00 {
extern const char DAT_1430a0e98[];
extern const char DAT_1430a0ea8[];
extern const char DAT_1430a0ec0[];
extern const char DAT_1430a0ed8[];
extern const char DAT_1430a0ee8[];
extern const char DAT_1430a0ef8[];
extern const char DAT_1430a0f10[];

namespace Umbra
{

// Receiver of the per-query counters; the game's class has more slots before the reporting one.
class QueryStats
{
public:
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void unused20();
    virtual void report(const char* name, int value);
};

struct QueryState
{
    void* unused00;
    void* unused08;
    void* unused10;
    void* unused18;
    void* unused20;
    void* unused28;
    void* unused30;
    void* unused38;
    QueryStats* stats;
};

// A sub-allocator carved out of another StackAlloc: allocations bump m_current towards m_end,
// and releasing rewinds m_current to the block's start. Blocks that can be released while the
// context is alive carry a 16-byte header in front of the returned pointer (the element count).
struct StackAlloc
{
    StackAlloc* m_parent;
    void* m_base;
    void* m_end;
    void* m_current;
    size_t m_size;

    ~StackAlloc()
    {
        if (m_parent)
            m_parent->deallocate(m_base);
    }

    void deallocate(void* ptr)
    {
        if (ptr)
            m_current = ptr;
    }
};

// Destroys the elements of an array allocated with a header and releases the block it lives in.
template <typename T>
inline void deleteArray(StackAlloc& alloc, T* ptr)
{
    if (ptr)
    {
        int* header = (int*)((char*)ptr - 16);
        int count = *header;
        for (int i = 0; i < count; ++i)
            ptr[i].~T();
        alloc.deallocate(header);
    }
}

struct TagManager
{
    int m_baseTag;
    int m_currentTag;
};

struct TagScope
{
    TagManager* m_manager;
    int m_savedTag;

    ~TagScope()
    {
        if (m_manager)
            m_manager->m_currentTag = m_savedTag;
    }
};

class QueryContext
{
public:
    ~QueryContext();

    QueryState* m_state;           // 0x00
    StackAlloc m_allocator;        // 0x08 .. 0x30
    void* m_unk30;                 // 0x30
    unsigned int m_flags;          // 0x38
    unsigned int m_pad3c;          // 0x3c
    TagScope m_tagScope;           // 0x40 .. 0x50
    TagManager m_tagManager;       // 0x50 .. 0x58
    unsigned int m_mxcsr;          // 0x58
    unsigned int m_pad5c;          // 0x5c
    void* m_unk60;                 // 0x60
    int* m_stats;                  // 0x68: the query's counters, the block starts 16 bytes earlier
};

// src: PC_PDB_2019 0x142902c00, paired with ??0QueryContext@Umbra@@QEAA@PEAUQueryState@1@I@Z
QueryContext::~QueryContext()
{
    if (m_state->stats != NULL && (m_flags & 0x400) != 0)
    {
        if (m_stats[0] >= 0)
            m_state->stats->report(DAT_1430a0e98, m_stats[0]);
        if (m_stats[1] >= 0)
            m_state->stats->report(DAT_1430a0ea8, m_stats[1]);
        if (m_stats[2] >= 0)
            m_state->stats->report(DAT_1430a0ec0, m_stats[2]);
        if (m_stats[3] >= 0)
            m_state->stats->report(DAT_1430a0ed8, m_stats[3]);
        if (m_stats[6] >= 0)
            m_state->stats->report(DAT_1430a0ee8, m_stats[6]);
        if (m_stats[4] >= 0)
            m_state->stats->report(DAT_1430a0ef8, m_stats[4]);
        if (m_stats[11] >= 0)
            m_state->stats->report(DAT_1430a0f10, m_stats[11]);
    }

    deleteArray(m_allocator, m_stats);

    _mm_setcsr((_mm_getcsr() & 0xFFFFE07F) | m_mxcsr);
}

}
}   // namespace f4m_142902c00

// @f4 0x142902d70
namespace f4m_142902d70 {
struct FUN_142902d70_Target
{
    void* ptr_rdx;
    void* ptr_rax;
};

extern "C" void FUN_142902d70(FUN_142902d70_Target* self)
{
    void* rdx_val = self->ptr_rdx;
    if (rdx_val != nullptr)
    {
        void* rax_val = self->ptr_rax;
        if (rax_val != nullptr)
        {
            uint64_t* target = (uint64_t*)rdx_val;
            target[0x18 / 8] = (uint64_t)rax_val;
        }
    }
}
}   // namespace f4m_142902d70

// @f4 0x142902d90
namespace f4m_142902d90 {
// Does nothing (an empty override or callback).
void FUN_142902d90()
{
}
}   // namespace f4m_142902d90
