// src/f4staging/f4blk_142910000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142911560
namespace f4m_142911560 {
namespace Umbra
{
// src: Inferred from the packed node count and relative array offsets.
struct TileData
{
    int nodeCount() const { return packedCount >> 5; }
    int biasedNodeCount() const { return nodeCount() + 31; }

    char header[0x2c];
    unsigned int packedCount;
    int treeOffset;
    int unk34[2];
    int nodeOffset;
};

struct TileHolder
{
    TileData* data;
};

struct StackAlloc
{
    void* allocate(unsigned long long size, const char* tag);
};

struct QueryContext
{
    TileData* tile() const { return holder->data; }

    TileHolder* holder;
    StackAlloc allocator;
};

struct KDTree
{
    static int getLUTSize(int n);
};

struct BufferDesc
{
    BufferDesc() {}
    BufferDesc(TileData* data, int offset, int stride, int count)
        : data(data), offset(offset), stride(stride), count(count) {}

    TileData* data;
    int offset;
    int stride;
    int count;
};

inline BufferDesc nodeData(TileData* tile)
{
    return BufferDesc(tile, tile->nodeOffset, 4, tile->nodeCount());
}

struct TileLayout
{
    TileLayout() : nodeCount(0), base(0), nodes(0, 0, 0, 0) {}

    TileLayout(int count, void* mem, const BufferDesc& desc)
    {
        nodeCount = count;
        base = static_cast<unsigned int*>(mem);
        lut = base + static_cast<unsigned int>((count * 2 + 31) >> 5);
        nodes = desc;
    }

    int nodeCount;
    unsigned int* base;
    unsigned int* lut;
    BufferDesc nodes;
};

// src: The 40 traversal entries begin at offset 0x94 and are 40 bytes apart.
#pragma pack(push, 4)
struct TraverseState
{
    TraverseState() : index(-1), data(0), count(0) {}

    int index;
    void* data;
    int count;
};

struct TraverseEntry
{
    TraverseEntry() : data(0), count(0) {}

    void* data;
    int count;
    TraverseState state;
    int unk1C[3];
};
#pragma pack(pop)

struct TileTraverseTree
{
    QueryContext* ctx;
    void* unk08;
    int unk10;
    unsigned int* visited;
    TileLayout layout;
    unsigned short* order;
    int capacity;
    int unk5C;
    int unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    int unk88;
    int unk8C[2];
    TraverseEntry entries[40];

    TileTraverseTree(QueryContext* context, int cap);
};
}

extern "C" void* FUN_142904e20(Umbra::StackAlloc* alloc, Umbra::BufferDesc* desc, int first, int count);

// src: 1.10.155 PDB name reported in prior attempts for 0x142911560.
Umbra::TileTraverseTree::TileTraverseTree(QueryContext* context, int cap)
    : ctx(context), unk08(0), unk10(0), capacity(cap), unk60(0), unk68(0), unk78(0), unk80(0), unk88(0)
{
    void* mem;
    {
        TileData* tile = context->tile();
        int count = tile->nodeCount();
        BufferDesc tree(tile, tile->treeOffset, 4,
                        ((count * 2 + 31) >> 5) + (KDTree::getLUTSize(count) >> 2));
        mem = FUN_142904e20(&context->allocator, &tree, 0, -1);
    }

    TileData* source = context->tile();
    int count = context->tile()->nodeCount();
    layout = TileLayout(count, mem, nodeData(source));

    // The allocator's array header stores the element count before the 16-byte boundary.
    TileData* tile = context->tile();
    int words = tile->biasedNodeCount() >> 5;
    unsigned int* header = static_cast<unsigned int*>(
        context->allocator.allocate(sizeof(unsigned int) * (tile->biasedNodeCount() >> 5) + 16, 0));
    *header = words;
    visited = header + 4;
    if (visited)
        memset(visited, 0, sizeof(unsigned int) * (context->tile()->biasedNodeCount() >> 5));

    order = static_cast<unsigned short*>(context->allocator.allocate(sizeof(unsigned short) * capacity, 0));
    *order = 0;
}
}   // namespace f4m_142911560

// @f4 0x142911770
#pragma push_macro("UMBRA_ASSERT")
namespace f4m_142911770 {
namespace Umbra { class StackAlloc; }
void FUN_1429058e0(Umbra::StackAlloc* alloc, const void* ptr);

void UmbraAssertFailed(const char* apExpression);
#define UMBRA_ASSERT(e) do { if (!(e)) UmbraAssertFailed(#e); } while (0)

// src: PDB 1.10.155 Umbra::PortalCuller::~PortalCuller (0x142911770)
namespace Umbra
{
    class StackAlloc
    {
    public:
        void* allocate(size_t size, const char* name);
        void deallocate(void* ptr);

        uint8_t unknown000[0x20];
    };

    struct AllocOwner
    {
        uint8_t unknown000[8];
        StackAlloc unknown008;
    };

    class ArrayMapper
    {
    public:
        ~ArrayMapper();

        void* unknown000;
        uint8_t unknown008[0x10];
        void* unknown018;
        int unknown020;
        uint8_t unknown024[4];
        unsigned int unknown028;
        uint8_t unknown02c[0xc];
    };

    namespace FUN_1428fea10
    {
        struct Element
        {
            ~Element();
            uint8_t unknown000[0x18];
        };
    }

    struct ElementPair
    {
        ~ElementPair()
        {
            UMBRA_ASSERT(GetCount() <= Capacity);
        }

        enum { Capacity = 2 };
        int GetCount() const { return Capacity; }

        uint8_t unknown000[0x18];
        FUN_1428fea10::Element elements[2];
    };

    struct MappedGroup
    {
        ~MappedGroup();

        AllocOwner* unknown000;
        uint8_t unknown008[0x10];
        char* unknown018;
        uint8_t unknown020[8];
        char* unknown028;
        uint8_t unknown030[0x20];
        char* unknown050;
    };

    inline MappedGroup::~MappedGroup()
    {
        unknown000->unknown008.deallocate(unknown050);
        if (unknown018)
        {
            unknown000->unknown008.deallocate(unknown018 - 0x10);
        }
        FUN_1429058e0(&unknown000->unknown008, unknown028);
    }

    class PortalCuller
    {
    public:
        ~PortalCuller();

        AllocOwner* unknown000;
        uint8_t unknown008[0x138];
        char* unknown140;
        uint8_t unknown148[0x40];
        char* unknown188;
        ElementPair unknown190;
        ElementPair unknown1d8;
        MappedGroup unknown220;
        uint8_t unknown278[0x730];
        char* unknown9a8;
        uint8_t unknown9b0[0x230];
        ArrayMapper unknownbe0;
        ArrayMapper unknownc18;
    };

    PortalCuller::~PortalCuller()
    {
        if (unknown140)
        {
            unknown000->unknown008.deallocate(unknown140);
        }
        unknown000->unknown008.deallocate(unknown188);
        if (unknown9a8)
        {
            unknown000->unknown008.deallocate(unknown9a8 - 0x10);
        }
    }
}
}   // namespace f4m_142911770
#pragma pop_macro("UMBRA_ASSERT")

// @f4 0x142911880
namespace f4m_142911880 {
extern "C" void FUN_1429036e0(void* self, void* ptr);
extern "C" void FUN_1429058e0(void* self, void* ptr);

struct StackAlloc_142911880 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

extern "C" void FUN_142911880(StackAlloc_142911880* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self->unk00);
    FUN_1429036e0(base + 8, reinterpret_cast<void*>(self->unk50));

    uint64_t v = self->unk18;
    if (v != 0) {
        uint8_t* b = reinterpret_cast<uint8_t*>(self->unk00);
        FUN_1429036e0(b + 8, reinterpret_cast<void*>(v - 0x10));
    }

    uint8_t* b2 = reinterpret_cast<uint8_t*>(self->unk00);
    FUN_1429058e0(b2 + 8, reinterpret_cast<void*>(self->unk28));
}
}   // namespace f4m_142911880

// @f4 0x142911900
namespace f4m_142911900 {
// Reference: saved FNV empty deleting-destructor structure; target free helper independently verified. Pointer-only interface, storage extent unknown.
void FreeDefaultAlignedAllocation(void*);struct Object {Object* FUN_142911900(unsigned);};
Object* Object::FUN_142911900(unsigned flags){if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_142911900

// @f4 0x142911980
namespace f4m_142911980 {
// Umbra (occlusion middleware) helper: stores an SSE vector into a 3-float vector. Name unknown (no PDB record).

void FUN_142911980(const __m128& src, float* dst)
{
    float raw[3] = { 0.0f, 0.0f, 0.0f };
    _mm_storeu_ps(raw, src);
    dst[0] = raw[0];
    dst[1] = raw[1];
    dst[2] = raw[2];
}
}   // namespace f4m_142911980

// @f4 0x142911a10
namespace f4m_142911a10 {
namespace Umbra
{
	class BlockRasterBuffer
	{
	public:
		uint32_t bounds;
		void* pixels;
	};

	template <class T, class Index>
	class SinglyLinkedList
	{
	public:
		T* items;
		Index& head;

		SinglyLinkedList(T* items_, Index& head_) : items(items_), head(head_) {}

		void push(Index idx)
		{
			items[idx].next = head;
			head = idx;
		}
	};

	class PortalCuller
	{
	public:
		class CellData
		{
		public:
			uint16_t next;
			uint16_t prev;
			uint16_t handle;
			uint16_t flags;
			BlockRasterBuffer buffer;
		};

		// src: reasoned (Umbra::PortalCuller from 0x142914b90 freeCellBuffer, CellData from 0x142915f70;
		// seeds a starting cell with the root raster buffer and pushes it onto the bucket list)
		void addStartCell(const int& bucket, int cellHandle);

		uint16_t FUN_1429153b0(int cellHandle);

		uint8_t unk000[0x180];
		BlockRasterBuffer m_rootBuffer;
		uint8_t unk190[0xE0];
		uint16_t* m_bucketHeads;
		uint8_t unk278[0x730];
		CellData* m_cells;
		uint8_t unk9B0[0x2D0];
		uint16_t m_cellMap[0x7FF];
	};

	// src: reasoned (Umbra::PortalCuller::addStartCell)
	void PortalCuller::addStartCell(const int& bucket, int cellHandle)
	{
		if (m_cellMap[cellHandle] & 0xC000)
			return;

		uint16_t index = FUN_1429153b0(cellHandle);
		if (index == 0)
			return;

		m_cells[index].buffer = m_rootBuffer;
		SinglyLinkedList<CellData, uint16_t>(m_cells, m_bucketHeads[bucket]).push(index);
		m_cellMap[m_cells[index].handle] = index | 0x8000;
	}
}
}   // namespace f4m_142911a10

// @f4 0x142911b00
namespace f4m_142911b00 {
// Umbra float vector and axis-aligned box.
struct UmbraVec3
{
    float x, y, z;
};

struct UmbraAABB
{
    UmbraVec3 mn, mx;
};

// A shape to test: data points at a box (type 0), four points (type 1) or one point (type 2).
struct UmbraShape
{
    const float* data;
    int type;
};

static inline bool PointInBox(const UmbraAABB& box, const UmbraVec3& p)
{
    return box.mn.x <= p.x && p.x <= box.mx.x && box.mn.y <= p.y && p.y <= box.mx.y &&
           box.mn.z <= p.z && p.z <= box.mx.z;
}

static inline int BoxInBoxI(const UmbraAABB& box, const UmbraAABB& inner)
{
    if (box.mn.x <= inner.mn.x && inner.mx.x <= box.mx.x && box.mn.y <= inner.mn.y &&
        inner.mx.y <= box.mx.y && box.mn.z <= inner.mn.z && inner.mx.z <= box.mx.z)
        return 1;
    return 0;
}

static inline int PointInBoxI(const UmbraAABB& box, const UmbraVec3& p)
{
    if (box.mn.x <= p.x && p.x <= box.mx.x && box.mn.y <= p.y && p.y <= box.mx.y &&
        box.mn.z <= p.z && p.z <= box.mx.z)
        return 1;
    return 0;
}

static inline bool QuadInBox(const UmbraAABB& box, const UmbraVec3* points)
{
    for (int i = 0; i < 4; i++)
        if (!PointInBox(box, points[i]))
            return false;
    return true;
}

// src: reasoned name (Umbra visibility library): is the shape entirely inside the box.
unsigned char UmbraShapeInsideAABB(const UmbraShape* shape, const UmbraAABB* box)
{
    switch (shape->type)
    {
    case 0:
        return BoxInBoxI(*box, *(const UmbraAABB*)shape->data);
    case 1:
        return QuadInBox(*box, (const UmbraVec3*)shape->data);
    case 2:
        return PointInBoxI(*box, *(const UmbraVec3*)shape->data);
    }
    return true;
}
}   // namespace f4m_142911b00

// @f4 0x142911c20
namespace f4m_142911c20 {
struct TileRect {
    int minX;
    int minY;
    int maxX;
    int maxY;
};

// FUN_142911c20: 44 bytes. Shifts the minimum edges right by 3 (x) and 2 (y), and the maximum edges up to a multiple of 8 (x) or 4 (y) before shifting.
TileRect FUN_142911c20(TileRect source)
{
    TileRect result;
    result.minX = source.minX >> 3;
    result.minY = source.minY >> 2;
    result.maxX = (source.maxX + 7) >> 3;
    result.maxY = (source.maxY + 3) >> 2;
    return result;
}
}   // namespace f4m_142911c20

// @f4 0x142911c50
namespace f4m_142911c50 {
// Does nothing (an empty override or callback).
void FUN_142911c50()
{
}
}   // namespace f4m_142911c50

// @f4 0x142911c60
namespace f4m_142911c60 {
// Pair of 16-bit counters.
struct CounterPair
{
    uint16_t first;
    uint16_t second;  // 0x02
};

struct CounterOwner
{
    void* unk00;
    CounterPair* counters;  // 0x08

    void FUN_142911c60();
};

// Resets both counters.
void CounterOwner::FUN_142911c60()
{
    counters->second = 0;
    counters->first = 0;
}
}   // namespace f4m_142911c60

// @f4 0x142911c80
namespace f4m_142911c80 {
// An object with a pointer to a 16-bit value at +0x8.
struct ShortPointer_142911c80
{
	void* unk00;              // 00
	unsigned short* m_value;  // 08

	void FUN_142911c80();
};

// Clears the 16-bit value the pointer at +0x8 points to.
void ShortPointer_142911c80::FUN_142911c80()
{
	*m_value = 0;
}
}   // namespace f4m_142911c80

// @f4 0x142911c90
namespace f4m_142911c90 {
struct S142911c90 { unsigned short v00; };
void FUN_142911c90(S142911c90* self) { self->v00 = 0; }
}   // namespace f4m_142911c90

// @f4 0x142911ca0
namespace f4m_142911ca0 {
void FUN_142911ca0(uint32_t* bits, int index)
{
    bits[index >> 5] &= ~(1u << (index & 31));
}
}   // namespace f4m_142911ca0

// @f4 0x142911cc0
namespace f4m_142911cc0 {
// The maximum of the x and y components of two vectors, in the low lane.
__m128 FUN_142911cc0(const __m128* a, const __m128* b)
{
    __m128 v = _mm_max_ps(_mm_unpacklo_ps(*a, *b), _mm_unpackhi_ps(*a, *b));
    return _mm_max_ps(v, _mm_movehl_ps(v, v));
}
}   // namespace f4m_142911cc0

// @f4 0x142911ce0
namespace f4m_142911ce0 {
// Lowers each component of the first quadruple block to the matching component
// of the second block.  // src: reasoned name from the componentwise float min
void FUN_142911ce0(__m128** destOwner, __m128** sourceOwner)
{
    __m128* dest = *destOwner;
    __m128* source = *sourceOwner;

    dest[0] = _mm_min_ps(dest[0], source[0]);
    dest[1] = _mm_min_ps(dest[1], source[1]);
    dest[2] = _mm_min_ps(dest[2], source[2]);
    dest[3] = _mm_min_ps(dest[3], source[3]);
    dest[4] = _mm_min_ps(dest[4], source[4]);
    dest[5] = _mm_min_ps(dest[5], source[5]);
    dest[6] = _mm_min_ps(dest[6], source[6]);
    dest[7] = _mm_min_ps(dest[7], source[7]);
}
}   // namespace f4m_142911ce0

// @f4 0x142911d60
namespace f4m_142911d60 {
// The minimum of the x and y components of two vectors, in the low lane.
__m128 FUN_142911d60(const __m128* a, const __m128* b)
{
    __m128 v = _mm_min_ps(_mm_unpacklo_ps(*a, *b), _mm_unpackhi_ps(*a, *b));
    return _mm_min_ps(v, _mm_movehl_ps(v, v));
}
}   // namespace f4m_142911d60

// @f4 0x142911d80
namespace f4m_142911d80 {
// Reduces four 16-byte vectors to one value per input pair: the smallest and the
// largest lane of (a, b) and of (c, d). The result is packed as
// (min a,b - min c,d - max a,b - max c,d).
__m128 CalcPairMinMax(const __m128* a, const __m128* b, const __m128* c, const __m128* d)  // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_142911d80

// @f4 0x142911ef0
namespace f4m_142911ef0 {
extern const __m128 DAT_1430a0900; // Quantization scale

namespace Umbra
{

class Vector3 {
public:
    float x, y, z;
};

class AABB {
public:
    Vector3 min, max;
};

// Offsets are relative to their owning tile or tome. Zero denotes an absent array.
class Offset {
public:
    Offset(unsigned int value = 0) : offset(value) {}
    operator unsigned int() const { return offset; }
    unsigned int offset;
};

class DataArray {
public:
    DataArray() : base(0), offset(0), elementSize(0), count(0) {}
    DataArray(const void* address, Offset byteOffset, int stride, int length)
        : base(address), offset(byteOffset), elementSize(stride), count(length) {}

    const unsigned char* getPtr() const
    {
        if (!offset)
            return 0;
        return static_cast<const unsigned char*>(base) + offset;
    }

    const void* base;
    Offset offset;
    int elementSize;
    int count;
};

class ArrayMapper {
public:
    void setData(const DataArray& array)
    {
        // Q14: Resolve the offset before updating the mapper.
        const unsigned char* start = array.getPtr();
        count = array.count;
        data = start;
    }

    void* allocator;
    const unsigned char* data;
    void* buffer;
    void* tagManager;
    int tag;
    int currentBlock;
    int elementSize;
    int elementsPerBlock;
    int firstIndex;
    int count;
};

class ImpTile {
public:
    DataArray getCells() const
    {
        return DataArray(this, cellOffset, 36, cellCount);
    }

    AABB bounds;
    unsigned int nodeCountAndBits;
    unsigned int treeOffset;
    unsigned int cellMapOffset;
    int splitCount;
    unsigned int splitOffset;
    unsigned int flags;
    float portalExpansion;
    unsigned short cellCount;
    unsigned short portalCount;
    Offset cellOffset;
    Offset portalOffset;
};

class ExternalTile {
public:
    int tomeIndex;
    int tileIndex;
    Offset cellOffset;
    Offset portalOffset;
};

class ImpTome {
public:
    uint8_t pad_0000[16];
    unsigned char flags;
};
class MappedTome {
public:
    int index;
    const void* context;
    const ImpTome* tome;
    const void* collectionBase;
    const void* objectMap;
    int objectOffset;
};

class MappedTile : public MappedTome {
public:
    const ImpTile* tile;
    const ExternalTile* external;
    int localIndex;

    DataArray getExternalCells() const
    {
        if (external && external->cellOffset)
            return DataArray(collectionBase, external->cellOffset, 8, tile->cellCount);
        return DataArray();
    }
};

class QueryContext
{
public:
    uint8_t pad_0000[0x68];
    int* generation;
    void mapTile(MappedTile& mappedTile, int mapIndex);
};



struct Transformer
{
    uint8_t pad_0000[0x4A0];
    Vector3 camera;
    uint8_t pad_04ac[0x14];
    __m128 expansion;
};

struct ActivePlaneSet
{
    uint8_t pad_0000[8];
};

struct Plane;

struct Tile
{
    int headIndex;
    int mapIndex;
};

struct FloatVector
{
    Vector3 position;
    float w;
};

struct CellData
{
    uint16_t next;
    uint16_t previous;
    uint16_t cellIndex;
    uint8_t pad_0006[18];
};

class PortalCuller
{
private:
    static uint16_t Pop(uint16_t& head, CellData* nodes)
    {
        uint16_t node = head;
        if (node) head = nodes[node].next;
        return node;
    }
    void enterTile(const Tile& tile);

    QueryContext* context;
    Transformer* transformer;
    uint8_t pad_0010[0x260];
    uint16_t* heads;
    uint8_t pad_0278[0x730];
    CellData* cellNodes;
    uint8_t pad_09b0[0x10];
    __m128 tileMinimum;
    __m128 cellScale;
    __m128 tileExpansion;
    uint8_t pad_09f0[0x120];
    int cameraGridPosition[4];
    int gridExpansion[4];
    uint8_t pad_0b30[8];
    MappedTile mappedTile;
    ActivePlaneSet activePlaneSet;
    uint8_t pad_0b88[0x58];
    ArrayMapper cells;
    ArrayMapper externalCells;
    uint8_t pad_0c50[0x30];
    uint16_t activeFlags[2048];
    int activeCount;
    uint8_t pad_1c84[4];
    uint8_t useObjectFlags;
    uint8_t objectFlagsEnabled;
    uint8_t pad_1c8a[6];
    int cellBudget;
};

static_assert(sizeof(MappedTile) == 0x48, "Mapped tile size");
static_assert(sizeof(ArrayMapper) == 0x38, "Mapper size");

} // namespace Umbra

bool FUN_1428fbe00(Umbra::Transformer* transformer, Umbra::ActivePlaneSet& activePlaneSet, const Umbra::Plane* planes, __m128& vec1, __m128& vec2);

// Loads an aligned point and sets its W component to 1.
// Q14: each loader spells its masks separately so they stay separate loads.
static __forceinline __m128 LoadW1(const float* p)
{
    static const __m128i wMask = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, -1 };
    return _mm_or_ps(_mm_andnot_ps(_mm_castsi128_ps(_mm_set_epi32(-1, 0, 0, 0)), _mm_load_ps(p)), _mm_and_ps(_mm_set1_ps(1.0f), _mm_castsi128_ps(wMask)));
}

static __forceinline __m128 Select(__m128 mask, __m128 a, __m128 b)
{
    return _mm_or_ps(_mm_and_ps(mask, a), _mm_andnot_ps(mask, b));
}

// Fast reciprocal with one Newton-Raphson step; zero lanes use 1.
static __forceinline __m128 FastReciprocal(__m128 value)
{
    __m128 zeroLanes = _mm_cmpeq_ps(value, _mm_setzero_ps());
    __m128 estimate = _mm_rcp_ps(Select(zeroLanes, _mm_set1_ps(1.0f), value));
    return _mm_sub_ps(_mm_add_ps(estimate, estimate), _mm_mul_ps(_mm_mul_ps(value, estimate), estimate));
}
static __forceinline __m128 ReciprocalEstimate(__m128 value)
{
    __m128 zeroLanes = _mm_cmpeq_ps(value, _mm_setzero_ps());
    __m128 inverse = _mm_andnot_ps(zeroLanes, value);
    __m128 oneMasked = _mm_and_ps(_mm_set1_ps(1.0f), zeroLanes);
    return _mm_rcp_ps(_mm_or_ps(inverse, oneMasked));
}


// Loads an unaligned point and sets its W component to 1.
static __forceinline __m128 LoadW1Unaligned(const float* p)
{
    static const __m128i wMask = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, -1 };
    return _mm_or_ps(_mm_andnot_ps(_mm_castsi128_ps(_mm_setr_epi32(0, 0, 0, -1)), _mm_loadu_ps(p)), _mm_and_ps(_mm_set1_ps(1.0f), _mm_castsi128_ps(wMask)));
}

// src: reasoned from QueryContext::mapTile, cell activation and tile bounds
void Umbra::PortalCuller::enterTile(const Tile& tile)
{
    int zeroGeneration = 0;
    int* generation = context->generation;
    int* baseGeneration = (*generation >= 0) ? generation : &zeroGeneration;
    *generation = *baseGeneration + 1;

    context->mapTile(mappedTile, tile.mapIndex);

    const ImpTile* currentTile = mappedTile.tile;
    const unsigned short flag = 0x8000;
    objectFlagsEnabled = (useObjectFlags != 0 && (mappedTile.tome->flags & 1) != 0) ? 1 : 0;

    cells.setData(currentTile->getCells());
    externalCells.setData(mappedTile.getExternalCells());

    // Convert the two box corners to homogeneous points.
    __m128 boxMin = LoadW1((const float*)currentTile);
    __m128 boxMax = LoadW1Unaligned((const float*)currentTile + 3);
    tileMinimum = boxMin;
    cellScale = _mm_mul_ps(_mm_sub_ps(boxMax, boxMin), _mm_load_ps((const float*)&DAT_1430a0900));

    __m128 expansion = _mm_add_ps(_mm_set_ps(0.0f, currentTile->portalExpansion, currentTile->portalExpansion, currentTile->portalExpansion), transformer->expansion);
    // Q14: the refined reciprocal outlives the camera point's scope.
    __m128 refined;
    {
        __declspec(align(16)) FloatVector camera;
        camera.w = 0.0f;
        camera.position.x = transformer->camera.x;
        camera.position.y = transformer->camera.y;
        camera.position.z = transformer->camera.z;
        // Reciprocal of the cell scale with one Newton step; zero axes use 1.
        __m128 reciprocal = ReciprocalEstimate(cellScale);
        refined = _mm_sub_ps(_mm_add_ps(reciprocal, reciprocal), _mm_mul_ps(_mm_mul_ps(cellScale, reciprocal), reciprocal));
        _mm_store_si128((__m128i*)&cameraGridPosition, _mm_cvttps_epi32(_mm_mul_ps(_mm_sub_ps(_mm_load_ps((const float*)&camera), boxMin), refined)));
        _mm_store_si128((__m128i*)&gridExpansion, _mm_cvttps_epi32(_mm_add_ps(_mm_mul_ps(refined, expansion), _mm_set1_ps(1.0f))));
        tileExpansion = expansion;
        FUN_1428fbe00(transformer, activePlaneSet, nullptr, _mm_sub_ps(boxMin, expansion), _mm_add_ps(expansion, boxMax));
    }

    // Transfer the tile queue to the active cell list.
    long long headIndex = tile.headIndex;
    CellData* nodes = cellNodes;
    uint16_t* tileHeads = heads;
    activeCount = 0;
    for (;;)
    {
        uint16_t node = Pop(tileHeads[headIndex], nodes);
        if (!node)
            break;
        uint16_t oldHead = nodes[0].previous;
        nodes[node].next = 0;
        nodes[node].previous = oldHead;
        nodes[nodes[0].previous].next = node;
        nodes[0].previous = node;
        activeFlags[cellNodes[node].cellIndex] = node | flag;
        ++activeCount;
    }

    cellBudget = currentTile->cellCount * 2;
}
}   // namespace f4m_142911ef0
