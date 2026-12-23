// src/f4staging/f4blk_142900000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x142904120
namespace f4m_142904120 {
// src: reasoned layouts from the point locator constructor and traversal initializer.
namespace Umbra
{
class Vector3
{
public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3& operator=(const Vector3& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class AABB
{
public:
    AABB() {}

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

    static int getLUTSize(int numNodes) throw(); // Q14: the query does not unwind through the lookup-size calculation.

    int m_numNodes;
    const uint32_t* m_treeData;
    const uint32_t* m_lut;
};

class DataArray
{
public:
    DataArray() : m_base(0), m_layout(0, 0, 0) {}
    DataArray(const void* base, uint32_t offset, uint32_t elemSize, int count)
        : m_base(base), m_layout(offset, elemSize, count)
    {
    }

    const void* getPtr() const
    {
        const void* p = 0;
        if (m_layout.element.offset)
            p = (const uint8_t*)m_base + m_layout.element.offset;
        return p;
    }

    const void* m_base;
    struct Layout
    {
        Layout(uint32_t offset, uint32_t elemSize, int count)
            : element(offset, elemSize), count(count)
        {
        }

        // Q14: The offset and stride are initialized together.
        struct Element
        {
            Element(uint32_t offset, uint32_t elemSize) : offset(offset), elemSize(elemSize) {}
            uint32_t offset;
            uint32_t elemSize;
        } element;
        int count;
    } m_layout;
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
    uint8_t reserved;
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
    TreeData data;
    int32_t top;
    TraversalEntry entries[40];
};

// The point locator of the tome's tile tree (layout from its kept constructor 0x1429028d0 and find 0x1428e2450).
namespace Umbra
{
class ImpTome
{
public:
    int getNumNodes() const { return m_treeHeader >> 5; }
    AABB getAABB() const
    {
        AABB bounds;
        bounds.m_min = m_aabb.m_min;
        // Q14: Transfer the upper corner's scalar lanes.
        const Vector3& maximum = m_aabb.m_max;
        const __m128 x = _mm_load_ss(&maximum.x);
        _mm_store_ss(&bounds.m_max.x, x);
        const __m128 y = _mm_load_ss(&maximum.y);
        _mm_store_ss(&bounds.m_max.y, y);
        bounds.m_max.z = maximum.z;
        return bounds;
    }
    DataArray getTreeData() const
    {
        const int numNodes = getNumNodes();
        return DataArray(this, m_treeDataOffset, 4, ((numNodes * 2 + 31) >> 5) + (KDTree::getLUTSize(numNodes) >> 2));
    }
    DataArray getSplitValues() const { return DataArray(this, m_splitValueOffset, 4, getNumNodes()); }

    uint32_t headerMagic;
    uint32_t dataSize;
    uint32_t headerChecksum;
    uint32_t version;
    uint32_t tileCount;
    AABB m_aabb;
    uint32_t m_treeHeader;
    uint32_t m_treeDataOffset;
    uint32_t auxiliaryDataOffset;
    uint32_t auxiliaryDataCount;
    uint32_t m_splitValueOffset;
};

class StackAlloc
{
public:
    void* allocate(size_t size, const char* info)
    {
        uint8_t* p = m_cur;
        uint8_t* next = p + ((size + 15) & ~(size_t)15);
        if (next > m_end)
            return 0;
        m_cur = next;
        return p;
    }
    void deallocate(void* p)
    {
        if (p)
            m_cur = (uint8_t*)p;
    }

    void* m_allocationBase;
    void* m_allocationOwner;
    uint8_t* m_end;
    uint8_t* m_cur;
};

// src: reasoned name for the stack allocator's scoped rewind.
class ScopedStackRewind
{
public:
    ScopedStackRewind(StackAlloc& allocator, void* allocation)
        : m_allocator(allocator), m_allocation(allocation)
    {
    }
    ~ScopedStackRewind() { m_allocator.deallocate(m_allocation); }

private:
    StackAlloc& m_allocator;
    void* m_allocation;
};

class KDTreePointLocator
{
public:
    KDTreePointLocator();

    bool FUN_1428e2450(const TreeData& data, const AABB& bounds, const Vector3& point, TraversalBox& node) throw(); // Q14: the query does not unwind through traversal.

    Vector3 m_point;
    TraversalStack m_stack;
    bool m_first;
};

inline KDTreePointLocator::KDTreePointLocator()
{
}

struct QueryState
{
    const ImpTome* m_tome;
};

class QueryContext
{
public:
    int FUN_142904120(const Vector3& point);

    QueryState* m_state;
    StackAlloc m_stackAlloc;
};

// src: reasoned name (unknown; finds the index of the tome tree leaf that holds a point, with a point locator taken
// from the query's stack allocator)
int QueryContext::FUN_142904120(const Vector3& point)
{
    int result = -1;
    KDTreePointLocator* locator = new (m_stackAlloc.allocate(sizeof(KDTreePointLocator), 0)) KDTreePointLocator();
    if (!locator)
        return result;
    {
        const DataArray treeData = m_state->m_tome->getTreeData();
        const uint32_t* nodes = (const uint32_t*)treeData.getPtr();
        ScopedStackRewind rewind(m_stackAlloc, locator);
        if (!nodes)
            return result;
        const DataArray splits = m_state->m_tome->getSplitValues();
        TreeData data = {KDTree(m_state->m_tome->getNumNodes(), nodes), splits};
        TraversalBox node;
        if (locator->FUN_1428e2450(data, m_state->m_tome->getAABB(), point, node))
            result = node.nodeIndex;
    }
    return result;
}
}
}   // namespace f4m_142904120

// @f4 0x1429042f0
namespace f4m_1429042f0 {
// A self-relative offset to data stored after the table (0 = none).
struct RelOffset_1429042f0
{
    uint32_t value;
};

// Table header: entry count at +0x7c, offset of the sorted start table at +0xb4.
struct RangeTable_1429042f0
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    uint32_t unk78;
    int count;              // +0x7c
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8;
    uint32_t unkB0;
    RelOffset_1429042f0 startsOffset; // +0xb4
};

struct RangeList_1429042f0
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    int count;              // +0x50
};

struct UseCounter_1429042f0
{
    int unk00;
    int depth;
};

// Bumps the depth for the length of a scope.
struct DepthGuard_1429042f0
{
    UseCounter_1429042f0* counter;
    int saved;
    DepthGuard_1429042f0(UseCounter_1429042f0* c) : counter(c)
    {
        saved = c->depth;
        c->depth = saved + 1;
    }
    ~DepthGuard_1429042f0()
    {
        if (counter)
            counter->depth = saved;
    }
};

struct RangeLookup_1429042f0
{
    RangeTable_1429042f0* table;      // +0
    RangeList_1429042f0* list;        // +8
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    UseCounter_1429042f0 counter;     // +0xa0
    uint64_t unkA8;
    int extraResult;        // +0xb0
    uint32_t unkB4;
    uint64_t unkB8;
    RangeTable_1429042f0* extraTable; // +0xc0
    uint64_t unkC8;
    int extraBase;          // +0xd0
};

// Returns the index of the range that holds the given position, -1 when out of bounds.
int FUN_1429042f0(RangeLookup_1429042f0* self, int pos)
{
    RangeTable_1429042f0* table;
    if (pos < 0 || pos >= (table = self->table)->count)
        return -1;
    if (!self->list || self->list->count == 0)
        return 0;
    if (pos >= self->extraBase && pos - self->extraBase < self->extraTable->count)
        return self->extraResult;

    RelOffset_1429042f0 off = table->startsOffset;
    DepthGuard_1429042f0 guard(&self->counter);
    int lo = 0;
    const int* starts = 0;
    if (off.value)
        starts = (const int*)((const char*)table + off.value);
    int hi = (self->list ? self->list->count : 0) - 1;
    while (hi - lo > 0)
    {
        int mid = (lo + 1 + hi) / 2;
        if (pos >= starts[mid])
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}
}   // namespace f4m_1429042f0

// @f4 0x1429043f0
namespace f4m_1429043f0 {
class Block1428a4310 {
public:
    unsigned int GetEnd() const;

    uint64_t m_b00, m_b08, m_b10, m_b18, m_b20, m_b28, m_b30, m_b38;
    uint64_t m_b40, m_b48, m_b50, m_b58, m_b60, m_b68, m_b70, m_b78;
    uint64_t m_b80, m_b88, m_b90, m_b98, m_ba0, m_ba8, m_bb0;
    uint32_t m_keyOffset;
};

struct ClusterTome {
    uint64_t m_t00, m_t08, m_t10, m_t18, m_t20, m_t28, m_t30, m_t38;
    uint64_t m_t40, m_t48;
    int m_portalCount;
};

struct QueryCounters {
    int m_queries;
    int m_active;
};

struct ActiveGuard {
    QueryCounters* m_p;
    int m_old;

    ActiveGuard(QueryCounters* p) : m_p(p), m_old(p->m_active) { p->m_active = m_old + 1; }
    ~ActiveGuard() { if (m_p) m_p->m_active = m_old; }
};

struct KeyOff {
    uint32_t v;
};

static inline KeyOff loadKey(const Block1428a4310* b) {
    KeyOff k;
    k.v = b->m_keyOffset;
    return k;
}

namespace Umbra {

class QueryState {
public:
    int findTomeByClusterPortal(int a1);

private:
    Block1428a4310* m_block;
    ClusterTome* m_tome;
    uint64_t m_s10, m_s18, m_s20, m_s28, m_s30, m_s38, m_s40, m_s48;
    uint64_t m_s50, m_s58, m_s60, m_s68, m_s70, m_s78, m_s80, m_s88;
    uint64_t m_s90, m_s98;
    QueryCounters m_counters;
    uint64_t m_sa8;
    int m_cachedTome;
    uint32_t m_sb4, m_sb8, m_sbc, m_sc0, m_sc4, m_sc8, m_scc, m_sd0;
    int m_cacheFirst;
    int m_cacheCount;
};

// src: PDB 1.10.155
int QueryState::findTomeByClusterPortal(int a1) {
    KeyOff key;
    if (a1 < 0)
        goto invalid;

    Block1428a4310* block = m_block;
    if (a1 >= (int)block->GetEnd())
        goto invalid;

    if (!m_tome || !m_tome->m_portalCount)
        return 0;

    if (a1 >= m_cacheFirst && a1 - m_cacheFirst < m_cacheCount)
        return m_cachedTome;

    key = loadKey(block);
    int result;
    {
        int low = 0;
        ActiveGuard guard(&m_counters);
        const int* keys = 0;
        if (key.v)
            keys = (const int*)((const char*)block + key.v);
        int high = (m_tome ? m_tome->m_portalCount : 0) - 1;
        while (high - low > 0) {
            int mid = (low + 1 + high) / 2;
            if (a1 >= keys[mid])
                low = mid;
            else
                high = mid - 1;
        }
        result = low;
    }
    return result;

invalid:
    return -1;
}

} // namespace Umbra
}   // namespace f4m_1429043f0

// @f4 0x142904540
namespace f4m_142904540 {
struct Record_142904540 {
    int values[9];
};

struct Table_142904540 {
    char pad34[0x34];
    uint32_t flags;
    uint32_t recordOffset;

    int FUN_142904540(int index);
};

// src: PC_PDB_2019 0x142904540
int Table_142904540::FUN_142904540(int index)
{
    if ((flags & 0xffff0000) == 0)
        return -1;

    Record_142904540* records = (Record_142904540*)((uint8_t*)this + recordOffset);
    Record_142904540 record = records[index];
    return record.values[4];
}
}   // namespace f4m_142904540

// @f4 0x1429045d0
namespace f4m_1429045d0 {
namespace Umbra
{
    // Private stand-ins; layouts as in QueryState::mapTome (0x142905060). Names: src: reasoned.
    struct ImpTile
    {
        uint8_t unknown000[0x78];
        unsigned int gateIndexOffset;
    };

    struct TileEntry
    {
        uint8_t unknown000[0x10];
        unsigned int gateRemapOffset;
    };

    // src: reasoned
    template <class T> struct DataArray
    {
        const void* m_base;
        unsigned int m_ofs;
        DataArray(const void* b, unsigned int o) : m_base(b), m_ofs(o) {}
        const T& operator[](int i) const { return ((const T*)((const char*)m_base + m_ofs))[i]; }
    };


    // src: PDB 1.10.155 (class name)
    class MappedTile
    {
    public:
        int index;
        int unknown004;
        const TileEntry* entry;
        const ImpTile* tile;
        const char* base;
        int start;
        int nextStart;
        int length;
        int unknown02c;
        // src: reasoned (portal gate index, remapped through the tile entry when there is one)
        int getGate(int idx) const
        {
            const ImpTile* t = tile;
            int gate = DataArray<int>(t, t->gateIndexOffset)[idx];
            return entry ? DataArray<int>(base, entry->gateRemapOffset)[gate] : gate;
        }
    };

    // src: PDB 1.10.155 (class name)
    class Portal
    {
    public:
        uint64_t unknown000;
        unsigned int gates;
    };

    struct QueryState
    {
        uint64_t unknown000[4];
        const float* gateCosts;
        
        uint8_t unknown028[0x88];
        MappedTile mappedTile;
    };

    // src: PDB 1.10.155 (class and method names)
    class QueryContext
    {
    public:
        float getGateCost(const MappedTile& mapped, const Portal& portal);
        float getGateCost(const Portal& portal);

    private:
        QueryState* m_state;
    };

    float QueryContext::getGateCost(const MappedTile& mapped, const Portal& portal)
    {
        if (m_state->gateCosts == 0)
            return 0.0f;
        float cost = 0.0f;
        int count = portal.gates & 0xfff;
        for (int i = 0; i < count; i++)
        {
            int start = portal.gates >> 12;
            int gate = mapped.getGate(start + i);
            cost += m_state->gateCosts[gate];
        }
        return cost;
    }
}
}   // namespace f4m_1429045d0

// @f4 0x142904770
namespace f4m_142904770 {
namespace Umbra
{
    // Private stand-ins; layouts as in QueryState::mapTome (0x142905060). Names: src: reasoned.
    struct ImpTile
    {
        uint8_t unknown000[0x78];
        unsigned int gateIndexOffset;
    };

    struct TileEntry
    {
        uint8_t unknown000[0x10];
        unsigned int gateRemapOffset;
    };

    // src: reasoned
    template <class T> struct DataArray
    {
        const void* m_base;
        unsigned int m_ofs;
        DataArray(const void* b, unsigned int o) : m_base(b), m_ofs(o) {}
        const T& operator[](int i) const { return ((const T*)((const char*)m_base + m_ofs))[i]; }
    };


    // src: PDB 1.10.155 (class name)
    class MappedTile
    {
    public:
        int index;
        int unknown004;
        const TileEntry* entry;
        const ImpTile* tile;
        const char* base;
        int start;
        int nextStart;
        int length;
        int unknown02c;
        // src: reasoned (portal gate index, remapped through the tile entry when there is one)
        int getGate(int idx) const
        {
            const ImpTile* t = tile;
            int gate = DataArray<int>(t, t->gateIndexOffset)[idx];
            return entry ? DataArray<int>(base, entry->gateRemapOffset)[gate] : gate;
        }
    };

    // src: PDB 1.10.155 (class name)
    class Portal
    {
    public:
        uint64_t unknown000;
        unsigned int gates;
    };

    struct QueryState
    {
        uint64_t unknown000[4];
        const float* gateCosts;
        uint8_t unknown028[0x88];
        MappedTile mappedTile;
    };

    // src: PDB 1.10.155 (class and method names)
    class QueryContext
    {
    public:
        float getGateCost(const MappedTile& mapped, const Portal& portal);
        float getGateCost(const Portal& portal);

    private:
        QueryState* m_state;
    };

    float QueryContext::getGateCost(const Portal& portal)
    {
        if (m_state->gateCosts == 0)
            return 0.0f;
        float cost = 0.0f;
        int count = portal.gates & 0xfff;
        for (int i = 0; i < count; i++)
        {
            int start = portal.gates >> 12;
            int gate = m_state->mappedTile.getGate(start + i);
            cost += m_state->gateCosts[gate];
        }
        return cost;
    }
}
}   // namespace f4m_142904770

// @f4 0x1429049c0
namespace f4m_1429049c0 {
namespace Umbra {

// TagManager: hands out tags for one query; returned by value.
class TagManager {
public:
    explicit TagManager(uint32_t tag) : current(tag), first(tag) {}

private:
    uint32_t current;
    uint32_t first;
};

// QueryState: the working state of a visibility query (only the field this function reads).
class QueryState {
public:
    TagManager getTagManager() const;  // src: modding community (Buffout 4 PDB)

private:
    uint8_t state[0xA4];
    uint32_t tag;  // 0xA4
};

// A tag manager that starts at this query's tag.
TagManager QueryState::getTagManager() const
{
    return TagManager(tag);
}

}  // namespace Umbra
}   // namespace f4m_1429049c0

// @f4 0x1429049d0
namespace f4m_1429049d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_1429049d0(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_1429049d0

// @f4 0x1429049e0
namespace f4m_1429049e0 {
// The object this accessor reads from; it hands back the pointer kept at 0x10.
struct Rec1429049e0 {
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    void* unk10;      // 0x10
};

void* FUN_1429049e0(Rec1429049e0* self)
{
    return self->unk10;
}
}   // namespace f4m_1429049e0

// @f4 0x1429049f0
namespace f4m_1429049f0 {
// Returns the pointer it is given (identity).
void* FUN_1429049f0(void* object)
{
    return object;
}
}   // namespace f4m_1429049f0

// @f4 0x142904a00
namespace f4m_142904a00 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x90];
	unsigned int u90;
	unsigned int u94;
	unsigned int u98;
};

struct Arg1
{
	Object* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};



Arg1* FUN_142904a00(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->u98;
	apArg1->p0 = apThis;
	apArg1->uc = 4;
	apArg1->u8 = v0;
	apArg1->u10 = (int)((apThis->u94 * apThis->u90) + 0x1f) >> 5;
	return apArg1;
}
}   // namespace f4m_142904a00

// @f4 0x142904a30
namespace f4m_142904a30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142904a30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142904a30

// @f4 0x142904a40
namespace f4m_142904a40 {
namespace Umbra
{
int FUN_1428e28f0(int numNodes);

class DataPtr
{
 public:
    unsigned int m_offset;
};

class DataArray
{
 public:
    DataArray(const void* base, DataPtr ptr, int elemSize, int count)
        : m_base(base), m_ptr(ptr), m_elemSize(elemSize), m_count(count)
    {
    }

    const void* m_base;
    DataPtr m_ptr;
    int m_elemSize;
    int m_count;
};

class SerializedTreeData
{
 public:
    DataArray getTreeData(const void* base) const
    {
        return DataArray(base, m_data, 4, getTreeDataDwords());
    }

    int getTreeDataDwords() const
    {
        int numNodes = m_numNodes;
        return ((numNodes * 2 + 31) >> 5) + (FUN_1428e28f0(numNodes) >> 2);
    }

    unsigned int m_nodeWidth : 5;
    unsigned int m_numNodes : 27;
    DataPtr m_data;
};

class ImpTile
{
 public:
    DataArray getTreeData() const;

 private:
    unsigned char m_header[0x18];
    SerializedTreeData m_viewTree;
};

// src: PDB 1.10.155 0x142904a40 (Umbra::ImpTile::getTreeData)
DataArray ImpTile::getTreeData() const
{
    return m_viewTree.getTreeData(this);
}
}
}   // namespace f4m_142904a40

// @f4 0x142904af0
namespace f4m_142904af0 {
struct Object;

Object* FUN_142904af0(Object* self, Object* other)
{
    return other;
}
}   // namespace f4m_142904af0

// @f4 0x142904b00
namespace f4m_142904b00 {
struct Object_142904b00 {
    char pad00[8];
    char member[0x678];  // 008
    bool ready;          // 680
};
void FUN_1428e3180(void* member);

// Runs FUN_1428e3180 on the member at +8 and marks the object ready.
void FUN_142904b00(Object_142904b00* object)
{
    FUN_1428e3180(object->member);
    object->ready = true;
}
}   // namespace f4m_142904b00

// @f4 0x142904b20
namespace f4m_142904b20 {
uint64_t FUN_142904b50(uint64_t);

uint64_t FUN_142904b20(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg4);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x8) = value3;
    const uint64_t callResult1 = FUN_142904b50((arg1 + 16));
    *reinterpret_cast<uint8_t*>(arg1 + 0x688) = 1;
    return callResult1;
}
}   // namespace f4m_142904b20

// @f4 0x142904b50
namespace f4m_142904b50 {
// src: reasoned names from the tree data, bounds, and initialization state
struct TreeData
{
    int count;
    const uint8_t* nodes;
    const void* splits;
    const void* leaves;
    const void* lookup;
    const void* auxiliary;
};

struct TreeBounds
{
    float minX;
    float minY;
    float minZ;
    float maxX;
    float maxY;
    float maxZ;
};

union BoundMetadata
{
    float component;
    uint32_t bits;
    struct
    {
        uint8_t level;
        uint8_t axis;
        uint8_t mask;
        uint8_t depth;
    } fields;
};

struct TraversalBound
{
    float x;
    float y;
    float z;
    BoundMetadata metadata;

    void CopyFrom(const TraversalBound& bound)
    {
        x = bound.x;
        y = bound.y;
        z = bound.z;

    }
};

struct TraversalBounds
{
    TraversalBound minimum;
    TraversalBound maximum;
};

struct TreeTraversal
{
    TreeData tree;
    int index;
    TraversalBound minimum;
    TraversalBound maximum;
};

// src: reasoned name for initialization of a tree traversal
void FUN_142904b50(TreeTraversal* traversal, const TreeData& tree, const TreeBounds& bounds)
{
    traversal->index = -1;
    traversal->tree = tree;

    if (tree.count != 0)
    {
        TraversalBounds root;
        const uint8_t axis = *tree.nodes & 3;
        root.minimum.metadata.bits = 0;
        root.maximum.metadata.fields.level = 0;
        root.maximum.metadata.fields.mask = 0x3f;
        root.maximum.metadata.fields.depth = 0;
        root.maximum.metadata.fields.axis = axis;
        root.minimum.x = bounds.minX;
        root.minimum.y = bounds.minY;
        root.minimum.z = bounds.minZ;
        root.maximum.x = bounds.maxX;
        root.maximum.y = bounds.maxY;
        root.maximum.z = bounds.maxZ;
        traversal->minimum.CopyFrom(root.minimum);
        traversal->minimum.metadata.component = root.minimum.metadata.component;
        traversal->maximum.CopyFrom(root.maximum);
        traversal->maximum.metadata.component = root.maximum.metadata.component;
        traversal->index = 0;
    }
}
}   // namespace f4m_142904b50

// @f4 0x142904c20
namespace f4m_142904c20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int unk28;
};

void FUN_142904c20(UnkObject* self, int value) {
    self->unk28 = value;
}
}   // namespace f4m_142904c20

// @f4 0x142904c30
namespace f4m_142904c30 {
// Always true (a trivial override).
bool FUN_142904c30()
{
    return true;
}
}   // namespace f4m_142904c30

// @f4 0x142904c40
namespace f4m_142904c40 {
// An object with a 32-bit value at +0xC.
struct Holder_142904c40
{
	void* unk00;
	int unk08;
	int m_value;  // 0C

	void FUN_142904c40(void* a_argument);
};

void FUN_1429038b0(Holder_142904c40* a_holder, void* a_argument, int a_value);

// Forwarder: the object, the argument and the value at +0xC to FUN_1429038b0.
void Holder_142904c40::FUN_142904c40(void* a_argument)
{
	FUN_1429038b0(this, a_argument, m_value);
}
}   // namespace f4m_142904c40

// @f4 0x142904c50
namespace f4m_142904c50 {
bool FUN_142904c50(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x30) == 0xffffffffu;
}
}   // namespace f4m_142904c50

// @f4 0x142904c60
namespace f4m_142904c60 {
namespace Umbra
{
    // Private stand-ins; layouts as in QueryState::mapTome (0x142905060). Names: src: reasoned.
    struct ImpTile
    {
        uint8_t unknown000[0x78];
        unsigned int gateIndexOffset;
    };

    struct TileEntry
    {
        uint8_t unknown000[0x10];
        unsigned int gateRemapOffset;
    };

    // src: reasoned
    template <class T> struct DataArray
    {
        const void* m_base;
        unsigned int m_ofs;
        DataArray(const void* b, unsigned int o) : m_base(b), m_ofs(o) {}
        const T& operator[](int i) const { return ((const T*)((const char*)m_base + m_ofs))[i]; }
    };


    // src: PDB 1.10.155 (class name)
    class MappedTile
    {
    public:
        int index;
        int unknown004;
        const TileEntry* entry;
        const ImpTile* tile;
        const char* base;
        int start;
        int nextStart;
        int length;
        int unknown02c;
        // src: reasoned (portal gate index, remapped through the tile entry when there is one)
        int getGate(int idx) const
        {
            const ImpTile* t = tile;
            int gate = DataArray<int>(t, t->gateIndexOffset)[idx];
            return entry ? DataArray<int>(base, entry->gateRemapOffset)[gate] : gate;
        }
    };

    // src: PDB 1.10.155 (class name)
    class Portal
    {
    public:
        uint64_t unknown000;
        unsigned int gates;
    };

    struct QueryState
    {
        uint64_t unknown000[3];
        const uint32_t* gateBits;
        const float* gateCosts;
        // src: reasoned (inline gate-bit test; the bool result is kept for the bytes)
        bool isGateOpen(int gate) const
        {
            bool open = true;
            if (gateBits && gate >= 0)
                open = (gateBits[gate >> 5] & (1u << (gate & 31))) != 0;
            return open;
        }
        uint8_t unknown028[0x88];
        MappedTile mappedTile;
    };

    // src: PDB 1.10.155 (class and method names)
    class QueryContext
    {
    public:
        bool isGateOpen(const MappedTile& mapped, const Portal& portal); // src: PDB 1.10.155

    private:
        QueryState* m_state;
    };

    bool QueryContext::isGateOpen(const MappedTile& mapped, const Portal& portal)
    {
        int count = portal.gates & 0xfff;
        for (int i = 0; i < count; i++)
        {
            int start = portal.gates >> 12;
            int gate = mapped.getGate(start + i);
            if (!m_state->isGateOpen(gate))
                return false;
        }
        return true;
    }
}
}   // namespace f4m_142904c60

// @f4 0x142904d20
namespace f4m_142904d20 {
// Class and method names: src: PDB 1.10.155. Members are private stand-ins by offset
// (layouts as in QueryState::mapTome 0x142905060 and getGateCost 0x1429045d0); src: reasoned.
namespace Umbra
{
	struct ImpTile
	{
		uint8_t unknown000[0x78];
		unsigned int gateIndexOffset;
	};

	struct TileEntry
	{
		uint8_t unknown000[0x10];
		unsigned int gateRemapOffset;
	};

	class MappedTile
	{
	public:
		int index;
		int unknown004;
		const TileEntry* entry;
		const ImpTile* tile;
		const char* base;
		int start;
		int nextStart;
		int length;
		int unknown02c;
	};

	class Portal
	{
	public:
		uint64_t unknown000;
		unsigned int gates;
	};

	struct QueryState
	{
		uint64_t unknown000[3];
		const uint32_t* gateBits;
		const float* gateCosts;
		// src: reasoned (inline gate-bit test; the bool result is kept for the bytes)
		bool isGateOpen(int gate) const
		{
			bool open = true;
			if (gateBits && gate >= 0)
				open = (gateBits[gate >> 5] & (1u << (gate & 31))) != 0;
			return open;
		}
		uint8_t unknown028[0x88];
		MappedTile mappedTile;
	};

	// src: reasoned (Umbra-style "base + byte offset, then index" accessor)
	template <class T> struct DataArray
	{
		const void* m_base;
		unsigned int m_ofs;
		DataArray(const void* b, unsigned int o) : m_base(b), m_ofs(o) {}
		const T& operator[](int i) const { return ((const T*)((const char*)m_base + m_ofs))[i]; }
	};

	class QueryContext
	{
	public:
		bool isGateOpen(const MappedTile& mapped, const Portal& portal);
		bool isGateOpen(const Portal& portal); // src: PDB 1.10.155

	private:
		QueryState* m_state;
	};

	bool QueryContext::isGateOpen(const Portal& portal)
	{
		int count = portal.gates & 0xfff;
		for (int i = 0; i < count; i++)
		{
			int start = portal.gates >> 12;
			const QueryState* state = m_state;
			const MappedTile& mapped = state->mappedTile;
			int gate = DataArray<int>(mapped.tile, mapped.tile->gateIndexOffset)[start + i];
			if (mapped.entry != 0)
				gate = DataArray<int>(mapped.base, mapped.entry->gateRemapOffset)[gate];
			if (!m_state->isGateOpen(gate))
				return false;
		}
		return true;
	}
}
}   // namespace f4m_142904d20

// @f4 0x142904e20
namespace f4m_142904e20 {
struct Table
{
    uint8_t* base;
    uint32_t offset;
    int32_t stride;
};

uint8_t* FUN_142904e20(void* object, const Table* table, int32_t index)
{
    uint8_t* start = (table->offset == 0) ? 0 : (table->base + table->offset);
    return start + table->stride * index;
}
}   // namespace f4m_142904e20

// @f4 0x142904e50
namespace f4m_142904e50 {
namespace Umbra
{
class ImpTome;
class ImpTile;

class DataPtr
{
 public:
    template <class T> const T* getPtr(const void* base) const
    {
        return !m_offset ? 0 : (const T*)((const char*)base + m_offset);
    }

    unsigned int m_offset;
};

class ArrayMapper
{
 public:
    template <class T> T get(int index) const
    {
        return *(const T*)((const char*)m_data + (size_t)index * m_elemSize);
    }

 private:
    void* m_allocator;
    void* m_data;
    unsigned char m_pad10[0x18];
    int m_elemSize;
};

class MappedTome
{
 public:
    unsigned char m_pad[0x30];
    bool m_mapped;
};

class QueryState
{
 public:
    const ImpTome* m_tome;
    const MappedTome* m_mappedTome;
    const ArrayMapper* m_tiles;
};

class QueryContext
{
 private:
    const ImpTile* mapTile(int index);

    QueryState* m_state;
};

// src: PDB 1.10.155 0x142904e50 (Umbra::QueryContext::mapTile(int))
const ImpTile* QueryContext::mapTile(int index)
{
    QueryState* state = m_state;
    return (state->m_mappedTome && state->m_mappedTome->m_mapped) ? state->m_tiles->get<const ImpTile*>(index) : state->m_tiles->get<DataPtr>(index).getPtr<ImpTile>(state->m_tome);
}
}
}   // namespace f4m_142904e50

// @f4 0x142904ea0
namespace f4m_142904ea0 {
namespace Umbra
{
    // Private stand-ins until the shared headers have the Umbra types; layouts as in the matched
    // QueryState::mapTome (0x142905060). Names: src: reasoned.
    struct ImpTome
    {
        uint8_t unknown000[0xb4];
        unsigned int unknown0b4;
        unsigned int unknown0b8;
    };

    struct ImpTomeCollection
    {
        uint8_t unknown000[0x30];
        bool absoluteTiles;
        uint8_t unknown031[0xf];
        uint64_t base;
        unsigned int tileTomeOffset;
        unsigned int unknown04c;
    };

    struct TileTable
    {
        void* unknown000;
        char* data;
        uint8_t unknown010[0x18];
        int stride;
    };

    struct TileTomeEntry
    {
        int tomeIndex;
        int unknown004;
        uint64_t unknown008;
        int tileIndex;
    };

    class MappedTome
    {
    public:
        int index;
        int unknown004;
        void* entry;
        uint64_t entryValue;
        ImpTome* tome;
        int start;
        int nextStart;
        int length;
        int unknown02c;

        // src: reasoned
        MappedTome() : index(-1), entry(0), entryValue(0), tome(0) {}
        explicit MappedTome(ImpTome* t) : index(0), entry(0), entryValue((uint64_t)t), tome(t), start(0), nextStart(0), length(0) {}
    };

    class MappedTile
    {
    public:
        MappedTome mappedTome;
        const void* tile;
        const TileTomeEntry* tileTome;
        int tileIndex;
        int unknown044;

        // src: reasoned
        MappedTile() : tile(0), tileTome(0) {}
        MappedTile(const MappedTome& m, const void* t, const TileTomeEntry* tt, int i) : mappedTome(m), tile(t), tileTome(tt), tileIndex(tt ? tt->tileIndex : i) {}
    };

    struct QueryState
    {
        ImpTome* tome;
        ImpTomeCollection* collection;
        TileTable* tiles;
        uint8_t unknown018[0x98];
        MappedTome mappedTome;
    };

    // src: PDB 1.10.155 (Umbra::QueryState::mapTome, matched)
    void FUN_142905060(QueryState* state, MappedTome& mappedTome, int index);

    // src: reasoned (32-bit offset entry of the tile table)
    struct TileOffset
    {
        unsigned int offset;
    };

    // src: reasoned
    inline const void* getTile(QueryState* state, int index)
    {
        const ImpTomeCollection* collection = state->collection;
        if (collection != 0 && collection->absoluteTiles)
            return *(void**)(state->tiles->data + (__int64)state->tiles->stride * index);
        TileOffset entry = *(const TileOffset*)(state->tiles->data + (__int64)state->tiles->stride * index);
        const void* tile;
        if (entry.offset == 0)
            tile = 0;
        else
            tile = (char*)state->tome + entry.offset;
        return tile;
    }

    // src: reasoned
    inline const TileTomeEntry* getTileTome(QueryState* state, int index)
    {
        ImpTomeCollection* &collection = state->collection;
        if (collection == 0)
            return 0;
        if (collection->tileTomeOffset == 0)
            return 0;
        return (const TileTomeEntry*)(collection->base + (collection->tileTomeOffset + index * 32));
    }

    class QueryContext
    {
    public:
        void mapTile(MappedTile& mappedTile, int index);

    private:
        QueryState* m_state;
    };

    // src: PDB 1.10.155 (class and method names)
    void QueryContext::mapTile(MappedTile& mappedTile, int index)
    {
        QueryState* state = m_state;
        const void* tile = getTile(state, index);
        if (tile != 0)
        {
            const TileTomeEntry* tileTome = getTileTome(state, index);
            MappedTome mappedTome;
            {
                MappedTome mapped;
                if (tileTome != 0)
                {
                    FUN_142905060(state, mapped, tileTome->tomeIndex);
                    // Q14: word-wise copy of the mapped tome, shaped to the game's copy order
                    ((__int64*)&mappedTome)[5] = ((const __int64*)&mapped)[5];
                    ((__int64*)&mappedTome)[4] = ((const __int64*)&mapped)[4];
                    ((__int64*)&mappedTome)[3] = ((const __int64*)&mapped)[3];
                    ((__int64*)&mappedTome)[2] = ((const __int64*)&mapped)[2];
                    ((__int64*)&mappedTome)[1] = ((const __int64*)&mapped)[1];
                    ((__int64*)&mappedTome)[0] = ((const __int64*)&mapped)[0];
                    goto mapped_done;
                }
            }
            mappedTome = MappedTome(state->tome);
            state->mappedTome = mappedTome;
        mapped_done:
            mappedTile = MappedTile(mappedTome, tile, tileTome, index);
        }
        else
            mappedTile = MappedTile();
    }
}
}   // namespace f4m_142904ea0
