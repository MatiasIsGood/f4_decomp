// src/f4staging/f4blk_1428e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <new>

// @f4 0x1428e3140
namespace f4m_1428e3140 {
struct Arg3;
struct Object;

struct Arg3
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Member10_Object
{
	char data[0x678];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	unsigned char u688;
};

unsigned __int64 FUN_1428e3180(void*);

void FUN_1428e3140(Object* apThis, void*, void*, Arg3* apArg3)
{
	apThis->u0 = apArg3->u0;
	apThis->u4 = apArg3->u4;
	apThis->u8 = apArg3->u8;
	unsigned int v0 = apArg3->u8;
	unsigned __int64 r0 = FUN_1428e3180(&apThis->k10);
	unsigned __int64 v1 = r0;
	apThis->u688 = 1;
}
}   // namespace f4m_1428e3140

// @f4 0x1428e3180
namespace f4m_1428e3180 {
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
void InitializeTreeTraversal(TreeTraversal* traversal, const TreeData& tree, const TreeBounds& bounds)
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
}   // namespace f4m_1428e3180

// @f4 0x1428e32d0
namespace f4m_1428e32d0 {
struct RankTable
{
    const uint32_t* entries;
    uint32_t layout;

    int32_t FUN_1428e32d0(int32_t index) const;
};

int32_t RankTable::FUN_1428e32d0(int32_t index) const
{
    int32_t result = 0;
    if (index & 0xffff0000)
        result = entries[(index >> 16) - 1];
    if (index & 0xff00)
    {
        int32_t offset = (index >> 8) - (index >> 16) - 1;
        uint32_t shift = (offset & 1) << 4;
        uint32_t value = entries[static_cast<int32_t>((layout >> 16) + (offset >> 1))];
        result += (static_cast<uint8_t>(value >> (shift + 8)) << 8) | static_cast<uint8_t>(value >> shift);
    }
    if (index & 0xf0)
    {
        int32_t offset = (index >> 4) - (index >> 8) - 1;
        uint32_t start = layout >> 16;
        int32_t base = start + (((layout >> 8) - start + 1) >> 1);
        uint32_t value = entries[(offset >> 2) + base];
        uint32_t shift = (offset & 3) << 3;
        result += static_cast<uint8_t>(value >> shift);
    }
    return result;
}
}   // namespace f4m_1428e32d0

// @f4 0x1428e33c0
namespace f4m_1428e33c0 {
namespace Umbra
{
    struct NoUserData
    {
    };

    class Vector3
    {
    public:
        float x;
        float y;
        float z;

        float operator[](int i) const { return (&x)[i]; }
    };

    class AABB
    {
    public:
        Vector3 minCorner;
        Vector3 maxCorner;

        AABB(const Vector3& mn, const Vector3& mx) : minCorner(mn), maxCorner(mx) {}

        bool contains(const float* p) const
        {
            return p[0] >= minCorner.x && maxCorner.x >= p[0] &&
                   p[1] >= minCorner.y && maxCorner.y >= p[1] &&
                   p[2] >= minCorner.z && maxCorner.z >= p[2];
        }
    };

    class KDTreeNode
    {
    public:
        Vector3 minCorner;
        int nodeIndex;
        Vector3 maxCorner;
        uint8_t unk1C;
        uint8_t axis;
        uint16_t faceMask;

        AABB getBounds() const { return AABB(minCorner, maxCorner); }
    };

    class KDTraverseStackEntry : public KDTreeNode
    {
    public:
        int side;
        NoUserData userData;
    };

    class DataArray
    {
    public:
        const void* base;
        uint32_t offset;
        int32_t stride;
        int32_t count;

        template<typename T>
        const T& get(int index) const
        {
            return reinterpret_cast<const T*>(reinterpret_cast<const uint8_t*>(base) + offset)[index];
        }

        int getCount() const { return count; }
    };

    class KDTree
    {
    public:
        int32_t nodeCount;
        const uint32_t* nodes;
        const uint32_t* lut;
        DataArray splits;

        float getSplit(const KDTreeNode& node) const
        {
            if (node.nodeIndex < splits.getCount())
                return splits.get<float>(node.nodeIndex);
            // Q14: widening axis to int before indexing keeps the node pointer in rdx at the second split site.
            int splitAxis = node.axis;
            return (node.maxCorner[splitAxis] + node.minCorner[splitAxis]) * 0.5f;
        }
    };

    class KDTraverseStack
    {
    public:
        KDTree tree;
        int top;
        KDTraverseStackEntry entries[40];

        void FUN_1428e1da0(int sides, float split, bool flag, NoUserData first, NoUserData second);

        inline bool descend(int sides)
        {
            if (entries[top].axis == 3)
                return false;
            FUN_1428e1da0(sides, tree.getSplit(entries[top]), true, entries[top].userData, entries[top].userData);
            return true;
        }
    };

    class KDTreePointLocator
    {
    public:
        float point[3];
        KDTraverseStack stack;
        bool testRoot;

        bool next(KDTreeNode& outNode, NoUserData& outUserData); // src: reasoned (next-leaf point traversal on Umbra::KDTreePointLocator 0x1429028d0, entered from 0x1428e2450 and 0x1428e33b0)
    };

    // Advance the point traversal stack until the next leaf node containing the query point is yielded.
    bool KDTreePointLocator::next(KDTreeNode& outNode, NoUserData& outUserData)
    {
        while (stack.top != -1)
        {
            KDTraverseStack& traverse = stack;
            bool inside;
            if (testRoot)
            {
                inside = traverse.entries[traverse.top].getBounds().contains(point);
                testRoot = false;
            }
            else
            {
                inside = true;
            }

            bool found = false;
            if (inside)
            {
                // Q14: 64-bit top index shares movsxd r8 across the leaf test and post-split descend without an extra copy.
                ptrdiff_t topIndex = traverse.top;
                if (traverse.entries[topIndex].axis == 3)
                {
                    outNode = traverse.entries[topIndex];
                    outUserData = traverse.entries[topIndex].userData;
                    found = true;
                }
                else
                {
                    int side = point[traverse.entries[topIndex].axis] < traverse.tree.getSplit(traverse.entries[topIndex]) ? 1 : 2;
                    if (traverse.descend(side))
                        continue;
                }
            }
            traverse.top--;
            if (found)
                return true;
        }
        return false;
    }
}
}   // namespace f4m_1428e33c0

// @f4 0x1428e3630
namespace f4m_1428e3630 {
struct Descriptor_1428e3630
{
    uint32_t count;                 
    uint32_t unk04;                 
    uint32_t* words;                
    void* aux;                      
};

struct Local_1428e3630
{
    void* aux;                      
    uint32_t count;                 
    uint32_t unk0c;                 
};

uint32_t FUN_1428e32d0(Local_1428e3630* local, int32_t index);

uint32_t FUN_1428e3630(Descriptor_1428e3630* descriptor, int32_t arg)
{
    Local_1428e3630 local;
    local.aux = descriptor->aux;
    int32_t index = arg + 1;
    uint32_t* words = descriptor->words;
    local.count = descriptor->count;
    int32_t bitPos = index & 0xf;

    uint32_t x = words[((int64_t)(2 * index)) >> 5] & ((1u << (2 * bitPos)) - 1u);
    x &= (x >> 1) & 0x55555555u;
    x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u);
    x = (x + (x >> 4)) & 0x0f0f0f0fu;
    x += x >> 8;
    uint32_t base = FUN_1428e32d0(&local, index);
    uint32_t setBits = (x + (x >> 16)) & 0xffu;
    return base + ((uint32_t)bitPos - setBits);
}
}   // namespace f4m_1428e3630

// @f4 0x1428e3810
namespace f4m_1428e3810 {
struct Segment {
    float from[3];
    int position;
    float to[3];
    char mode;
    unsigned char axis;
    unsigned char unk1e;
    unsigned char unk1f;
    int unk20;
    unsigned char value;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
};

struct SampleBuffer {
    char* data;
    unsigned baseOffset;
    int unk0c;
    int count;

    float Get(int i) const { return *(float*)(data + baseOffset + i * 4); }
};

struct Walker {
    void FUN_1428e1da0(unsigned arg, float f, bool flag, unsigned char v1, unsigned char v2);

    void* unk00;
    void* unk08;
    void* unk10;
    SampleBuffer samples;
    int current;
    Segment segments[4];

    float Sample() const {
        const Segment& s = segments[current];
        int pos = s.position;
        if (pos < samples.count)
            return samples.Get(pos);
        unsigned a = s.axis;
        return (s.to[a] + s.from[a]) * 0.5f;
    }
    void FUN_1428e3810(unsigned arg);
};

void Walker::FUN_1428e3810(unsigned arg) {
    if (arg == 0 || segments[current].axis == 3) {
        current--;
        return;
    }
    float f = Sample();
    unsigned char v = segments[current].value;
    FUN_1428e1da0(arg, f, true, v, v);
}
}   // namespace f4m_1428e3810

// @f4 0x1428e38d0
namespace f4m_1428e38d0 {

uint32_t FUN_14291c620();

struct Lock
{
    Lock() {}
    virtual ~Lock();
};

struct Object_1428e38d0 : Lock
{
    __forceinline Object_1428e38d0() { value = FUN_14291c620(); }
    virtual ~Object_1428e38d0();

    uint32_t value;
};

// addr: 0x1428e38d0
// src: reasoned
Object_1428e38d0* FUN_1428e38d0(Object_1428e38d0* object)
{
    object->Object_1428e38d0::Object_1428e38d0();
    return object;
}

}   // namespace f4m_1428e38d0

// @f4 0x1428e3910
namespace f4m_1428e3910 {
namespace Umbra
{
class Thread
{
 public:
    static void freeTls(int index);
};

class Allocator
{
 public:
    virtual ~Allocator() {}
    virtual void* allocate(size_t size, const char* info) = 0;
    virtual void deallocate(void* memory) = 0;
};

class SystemAllocator : public Allocator
{
 public:
    virtual ~SystemAllocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);

 private:
    int m_tlsIndex;
};

// src: PDB 1.10.155 0x1428e3910 (Umbra::SystemAllocator::~SystemAllocator)
SystemAllocator::~SystemAllocator()
{
    Thread::freeTls(m_tlsIndex);
}
}
}   // namespace f4m_1428e3910

// @f4 0x1428e3950
namespace f4m_1428e3950 {
// src: PC_PDB_2019 0x1428e3950

void FreeDefaultAlignedAllocation(void* p);

namespace Umbra {

class Thread {
public:
    static void freeTls(int slot);
};

class Allocator {
public:
    virtual ~Allocator() {}

    static void operator delete(void* p)
    {
        FreeDefaultAlignedAllocation(p);
    }
};

class SystemAllocator : public Allocator {
public:
    int tlsSlot;

    virtual ~SystemAllocator()
    {
        Thread::freeTls(tlsSlot);
    }
};

}  // namespace Umbra

void* FUN_1428e3950(Umbra::SystemAllocator* object, unsigned int flags)
{
    object->Umbra::SystemAllocator::~SystemAllocator();
    if (flags & 1)
    {
        FreeDefaultAlignedAllocation(object);
    }
    return object;
}
}   // namespace f4m_1428e3950

// @f4 0x1428e39b0
namespace f4m_1428e39b0 {
// src: reasoned - allocates the requested number of bytes through malloc.
void* AllocateBytes(const void*, size_t size)
{
    return malloc(size);
}
}   // namespace f4m_1428e39b0

// @f4 0x1428e39c0
namespace f4m_1428e39c0 {
// src: reasoned - releases the supplied allocation through free.
void FreeAllocation(const void*, void* allocation)
{
    free(allocation);
}
}   // namespace f4m_1428e39c0

// @f4 0x1428e39d0
namespace f4m_1428e39d0 {
// src: REASONED -- lazy one-time setup of Umbra's system-allocator TLS slot.
extern const void* DAT_1467336e0;
extern uint32_t DAT_1467336e8;
extern uint32_t DAT_1467336f0;
extern const void* const DAT_1430a08e8[];   // ??_7SystemAllocator@Umbra@@6B@
uint32_t FUN_14291c620();

struct AllocatorState
{
    AllocatorState() {}
    ~AllocatorState();
};
struct AllocatorInit : AllocatorState
{
    int reserved;
    AllocatorInit()
    {
        DAT_1467336e0 = DAT_1430a08e8;
        DAT_1467336e8 = FUN_14291c620();
    }
};

const void* FUN_1428e39d0()
{
    const void* state = &DAT_1467336e0;
    if (DAT_1467336f0 == 0)
    {
        new ((void*)state) AllocatorInit;
        DAT_1467336f0 = 1;
    }
    return state;
}
}   // namespace f4m_1428e39d0

// @f4 0x1428e3bd0
namespace f4m_1428e3bd0 {
// The part at 0x08: a block whose first word is its size including an 8-byte header.
struct FUN_1428e3bd0_Block
{
    void FUN_14291ce50(uint64_t payloadSize);
    uint32_t size; // 0x00
};

// Reasoned: hands the block its payload size.
struct FUN_1428e3bd0_Owner
{
    void FUN_1428e3bd0();

    uint64_t            unk00;
    FUN_1428e3bd0_Block block; // 0x08
};

void FUN_1428e3bd0_Owner::FUN_1428e3bd0()
{
    block.FUN_14291ce50((uint64_t)block.size - 8);
}
}   // namespace f4m_1428e3bd0

// @f4 0x1428e3be0
namespace f4m_1428e3be0 {
extern float DAT_142c48d60;
extern float DAT_142c92198;

float FUN_1428e3be0(int value, float scale, float factor)
{
    float result = DAT_142c48d60;
    float converted = (float)value * DAT_142c92198;
    result = (result - converted) * scale + converted * factor;
    return result;
}
}   // namespace f4m_1428e3be0

// @f4 0x1428e3c10
namespace f4m_1428e3c10 {
struct Object_1428e3c10 {
    char pad00[0x44];
    uint32_t count;   // 44
    char pad48[4];
    uint32_t pairs;   // 4C
};

// Size in bytes of count + 2*pairs 8-byte entries.
size_t FUN_1428e3c10(Object_1428e3c10* object)
{
    return (object->count + object->pairs * static_cast<size_t>(2)) * 8;
}
}   // namespace f4m_1428e3c10

// @f4 0x1428e3c20
namespace f4m_1428e3c20 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x40];
	unsigned int u40;
};

struct Arg1
{
	Object* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};



Arg1* FUN_1428e3c20(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->u40;
	apArg1->p0 = apThis;
	apArg1->uc = 8;
	apArg1->u8 = v0;
	apArg1->u10 = 0xffffffff;
	return apArg1;
}
}   // namespace f4m_1428e3c20

// @f4 0x1428e3c40
namespace f4m_1428e3c40 {
struct C {
    unsigned char pad00;
    unsigned char pad01;
    unsigned char pad02;
    unsigned char pad03;
    unsigned short unk04;
};

unsigned short FUN_1428e3c40(C* self)
{
    return self->unk04;
}
}   // namespace f4m_1428e3c40

// @f4 0x1428e3c50
namespace f4m_1428e3c50 {
void* FUN_1428e3c50(void* self) {
    return self;
}
}   // namespace f4m_1428e3c50

// @f4 0x1428e3c60
namespace f4m_1428e3c60 {
namespace Umbra
{
class Vector3
{
public:
    float x;
    float y;
    float z;
};

class Vector4
{
public:
    float x;
    float y;
    float z;
    float w;
};

// Packed 64-bit view-tree node stored in the tile payload:
// bits  0..29: splitting plane index
// bit      30: near child is a cell (otherwise a child node)
// bit      31: far child is a cell (otherwise a child node)
// bits 32..47: near child index (0xffff = invalid / no cell)
// bits 48..63: far child index (0xffff = invalid / no cell)
struct ViewTreeNode
{
    uint64_t data;

    int getPlaneIndex() const
    {
        return static_cast<int>(static_cast<uint32_t>(data) & 0x3fffffffu);
    }

    // Q14: returning the low flags word while shifting the high child pair in place
    // keeps the node word in rax, flags in ecx, and the sign-extended node index in rcx.
    uint32_t popFlags()
    {
        uint32_t flags = static_cast<uint32_t>(data);
        data >>= 32;
        return flags;
    }

    int getNearChild() const
    {
        return static_cast<int>(static_cast<uint32_t>(data) & 0xffffu);
    }

    int getFarChild() const
    {
        return static_cast<int>(static_cast<uint32_t>(data) >> 16);
    }
};

static inline bool isNearCell(uint32_t flags)
{
    return (flags & (1u << 30)) != 0;
}

static inline bool isFarCell(uint32_t flags)
{
    return (flags & (1u << 31)) != 0;
}

// Q14: explicit accumulation order evaluates the x term first into xmm2.
static inline float dot3(const Vector3& a, const Vector4& b)
{
    float d = a.x * b.x;
    d += a.y * b.y;
    d += a.z * b.z;
    return d;
}

class ImpTile
{
public:
    uint8_t unk00[0x40];
    uint32_t m_viewTreeNodesOffset;  // +0x40: byte offset from tile base to ViewTreeNode array
    uint32_t m_viewTreeNodeCount;    // +0x44
    uint32_t m_viewTreePlanesOffset; // +0x48: byte offset from tile base to Vector4 plane array
    uint32_t m_viewTreePlaneCount;   // +0x4c

    uint32_t FUN_1428e3e70(int lutIndex) const;
    int findCell(int lutIndex, const Vector3& pos) const; // src: reasoned
};

// Look up the cell for a cell-map LUT entry; when the entry's high bit is set,
// traverse the tile's view tree from that root node using the query position.
int ImpTile::findCell(int lutIndex, const Vector3& pos) const
{
    uint32_t cell = FUN_1428e3e70(lutIndex);
    if (static_cast<int>(cell) >= 0)
        return static_cast<int>(cell);
    if (cell == 0xffffffffu)
        return -1;

    int node = static_cast<int>(cell & 0x7fffffffu);
    const uint8_t* bytes = reinterpret_cast<const uint8_t*>(this);
    const Vector4* planes = reinterpret_cast<const Vector4*>(bytes + m_viewTreePlanesOffset);

    for (;;)
    {
        // Q14: right-associated byte offset keeps the nodes offset in r9 and adds this on load.
        ViewTreeNode nd = *reinterpret_cast<const ViewTreeNode*>(
            bytes + (m_viewTreeNodesOffset + static_cast<int64_t>(node) * 8));
        int planeIdx = nd.getPlaneIndex();
        float dist = dot3(pos, planes[planeIdx]) + planes[planeIdx].w;
        uint32_t flags = nd.popFlags();

        if (dist < 0.0f)
        {
            if (isNearCell(flags))
                return nd.getNearChild() == 0xffff ? -1 : nd.getNearChild();
            node = nd.getNearChild();
        }
        else
        {
            if (isFarCell(flags))
                return nd.getFarChild() == 0xffff ? -1 : nd.getFarChild();
            node = nd.getFarChild();
        }
    }
}
}
}   // namespace f4m_1428e3c60

// @f4 0x1428e3d50
namespace f4m_1428e3d50 {
namespace Umbra
{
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

class BitDataArray : public DataArray
{
 public:
    BitDataArray(const DataArray& array, int bitOffset, int width) : DataArray(array), m_bitOffset(bitOffset), m_width(width)
    {
    }

    int m_bitOffset;
    int m_width;
};

class ImpTile
{
 private:
    BitDataArray getCellMap() const;

    unsigned char m_header[0x20];
    DataPtr m_cellMap;
};

// src: PDB 1.10.155 0x1428e3d50 (Umbra::ImpTile::getCellMap)
BitDataArray ImpTile::getCellMap() const
{
    return BitDataArray(DataArray(this, m_cellMap, 4, -1), 0, -1);
}
}
}   // namespace f4m_1428e3d50

// @f4 0x1428e3dc0
namespace f4m_1428e3dc0 {
namespace Umbra
{
// Extracts a bit field of the given width that may straddle two 32-bit words.
inline unsigned int ExtractBits(const unsigned int* words, int bit, int width)
{
    unsigned int word = bit >> 5;
    int shift = bit & 31;
    unsigned int low = words[word] >> shift;
    unsigned int high = (words[word + 1] << (32 - shift)) & ~((1u << (31 - shift)) - 1);
    return (high | low) & ((1u << width) - 1);
}

class BitDataArray
{
 public:
    unsigned int FUN_1428e3dc0(int bit, int width) const;

 private:
    const char* m_base;      // +0x00
    volatile unsigned int m_offset;   // +0x08
    int m_unk0c;             // +0x0c
    int m_unk10;             // +0x10
    int m_unk14;             // +0x14
    volatile int m_bitOffset;         // +0x18
};

// Reads an element of the given bit width at a bit position relative to the array start.
unsigned int BitDataArray::FUN_1428e3dc0(int bit, int width) const
{
    int position = m_bitOffset + bit;
    bool wide = position >= 0;
    long long idx = wide ? (long long)(position >> 5) : (long long)(position >> 5);
    const unsigned int* data = (const unsigned int*)(m_base + (m_offset + idx * 4));
    unsigned int words[2];
    *(unsigned long long*)words = *(const unsigned long long*)data;
    return ExtractBits(words, position & 31, width);
}
}
}   // namespace f4m_1428e3dc0

// @f4 0x1428e3e70
namespace f4m_1428e3e70 {
namespace Umbra
{

struct RelativeOffset
{
    uint32_t m_offset;

    inline bool isNull() const { return m_offset == 0; }
};

class ImpTile
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint32_t m_flags;
    uint32_t m_treeDataOffset;
    RelativeOffset m_cellMapOffset;

    uint32_t getNodeData(int index) const; // src: reasoned (Umbra::ImpTile cell-map entry lookup; sibling of ImpTile::getCellMap 0x1428e3d50, called by 0x1428e3c60 and 0x142903700)
};

// Shared Umbra bit-stream helper (kept out-of-line at 0x1428e4610, 116 bytes).
static inline uint32_t readBits(const uint32_t* words, int bitOffset, unsigned int width)
{
    unsigned int wordIndex = static_cast<unsigned int>(bitOffset >> 5);
    int shift = bitOffset & 31;
    uint32_t lo = words[wordIndex] >> shift;
    uint32_t hi = (words[wordIndex + 1] << (32 - shift)) & ~((1u << (31 - shift)) - 1);
    return (lo | hi) & ((1u << width) - 1);
}

uint32_t ImpTile::getNodeData(int index) const
{
    RelativeOffset cellMapOffset = m_cellMapOffset;
    if (cellMapOffset.isNull())
        return 0xffffffffu;

    unsigned int width = m_flags & 31;
    const uint32_t* words = reinterpret_cast<const uint32_t*>(
        reinterpret_cast<const uint8_t*>(this) + cellMapOffset.m_offset);
    int bitPosition = static_cast<int>(width) * index;
    uint64_t window = *reinterpret_cast<const uint64_t*>(words + (static_cast<int64_t>(bitPosition) >> 5));
    uint32_t value = readBits(reinterpret_cast<const uint32_t*>(&window), bitPosition & 31, width);

    uint32_t fieldMask = (1u << width) - 1;
    if (value & (1u << (width - 1)))
    {
        if (value == fieldMask)
            value = 0xffffffffu;
        else
            value = (value & (fieldMask >> 1)) | 0x80000000u;
    }
    return value;
}

}
}   // namespace f4m_1428e3e70
