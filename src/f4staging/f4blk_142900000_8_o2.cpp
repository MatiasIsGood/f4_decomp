// src/f4staging/f4blk_142900000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x142908100
namespace f4m_142908100 {
struct RayPoint {
    float x, y, z;

    RayPoint() {}
    RayPoint(float a, float b, float c) : x(a), y(b), z(c) {}
    RayPoint operator-(const RayPoint &p) const { return RayPoint(x - p.x, y - p.y, z - p.z); }
    RayPoint operator*(const RayPoint &p) const {
        RayPoint v(x, y, z);
        v.z *= p.z;
        v.y *= p.y;
        v.x *= p.x;
        return v;
    }
    RayPoint operator*(float f) const {
        RayPoint v;
        v.y = y * f;
        v.x = x * f;
        v.z = z * f;
        return v;
    }
    float dot(const RayPoint &p) const { return x * p.x + y * p.y + z * p.z; }
    void operator-=(const RayPoint &p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
    }
    void operator+=(const RayPoint &p) {
        x += p.x;
        y += p.y;
        z += p.z;
    }
};
struct RayView {
    unsigned char cameraState[0x4a0];
    RayPoint origin;
};
struct RayQuery {
    unsigned char queryState[0x18];
    const RayView *view;
    unsigned char traversalState[0xb0];
    RayPoint expansion;
    unsigned char projectionState[0x10];
    RayPoint inverseDirection;
    float expansionScale;
};
static const float &lesser(const float &a, const float &b) { return a <= b ? a : b; }
static const float &greater(const float &a, const float &b) { return a >= b ? a : b; }

bool FUN_142908100(const RayQuery *query, RayPoint &lower, RayPoint &upper, float &entry,
                   float &exitDistance, const RayPoint &direction) {
    RayPoint corner;
    corner.x = direction.x < 0 ? lower.x : upper.x;
    corner.y = direction.y < 0 ? lower.y : upper.y;
    corner.z = direction.z < 0 ? lower.z : upper.z;
    RayPoint origin = query->view->origin;
    float distance = direction.dot(corner - origin) * query->expansionScale;
    RayPoint padding = query->expansion * greater(distance, 0.0f);
    lower -= padding;
    upper += padding;
    const RayPoint inv = query->inverseDirection;
    RayPoint t0 = lower - origin;
    t0.x *= inv.x;
    t0.y *= inv.y;
    t0.z *= inv.z;
    RayPoint t1 = (upper - origin) * inv;
    RayPoint nearBound(lesser(t0.x, t1.x), lesser(t0.y, t1.y), lesser(t0.z, t1.z));
    RayPoint farBound(greater(t0.x, t1.x), greater(t0.y, t1.y), greater(t0.z, t1.z));
    float first = entry;
    float last = FLT_MAX;
    first = greater(first, nearBound.x);
    last = lesser(last, farBound.x);
    first = greater(first, nearBound.y);
    last = lesser(last, farBound.y);
    first = greater(first, nearBound.z);
    last = lesser(last, farBound.z);
    entry = first;
    exitDistance = last;
    return first <= last;
}
}   // namespace f4m_142908100

// @f4 0x1429084b0
namespace f4m_1429084b0 {
struct Elem { char data[16]; };

struct __declspec(align(8)) RelPtr {
    unsigned int off;
    unsigned int pad;
};

struct __declspec(align(8)) Count {
    int n;
};

struct Block {
    char* base;
    RelPtr rel;
    Count cnt;
    Block() : base(0) { rel.off = 0; rel.pad = 0; cnt.n = 0; }
    char* get() const { if (rel.off == 0) return 0; return base + rel.off; }
};

struct Iter {
    void* vt;
    Elem* cur;
    int remaining;
    Block next;
    bool started;

    Elem* Next();
};

// src: reasoned name (pops next 16-byte element from a chunked block iterator)
Elem* Iter::Next()
{
    if (remaining == 0) {
        started = true;
        char* p = next.get();
        remaining = 0;
        remaining = p ? next.cnt.n : 0;
        cur = (Elem*)p;
        _mm_prefetch((const char*)p, _MM_HINT_T0);
        next = Block();
    }
    Elem* r = cur;
    --remaining;
    cur = r + 1;
    _mm_prefetch((const char*)cur, _MM_HINT_T0);
    return r;
}
}   // namespace f4m_1429084b0

// @f4 0x142908530
namespace f4m_142908530 {
// Umbra bit-stream reader (stand-in for the library's reader object; the unit's neighbours are
// Umbra::Iter and the Tome decoders): 197 bytes at 0x142908530, an out-of-line copy of an inline
// member (nothing references it). Layout: +0x00 the 32-bit words, +0x08 bits left, +0x0c bit position.
class UmbraBitStreamReader_142908530
{
public:
    const unsigned int* mWords;        // +0x00
    int mBitsRemaining;                // +0x08
    int mBitPosition;                  // +0x0c

    unsigned int FUN_142908530(int count);
};

// Reads `count` bits at the current bit position (little endian inside the word stream) and
// advances the position by `count`.
unsigned int UmbraBitStreamReader_142908530::FUN_142908530(int count)
{
    // Q14: the words pointer is a local assigned in each arm (one load before the branch), and the
    // arms declare word index and bit offset in opposite orders, which keeps index and offset in
    // the arms as two hoisted copies of the bit position.
    const unsigned int* data;
    unsigned int value;

    if (count < 32) {
        data = mWords;
        unsigned int index = mBitPosition >> 5;
        unsigned int offset = mBitPosition & 31;
        unsigned int high = data[index + 1] << (32 - offset) & ~((1 << (31 - offset)) - 1);
        unsigned int low = data[index] >> offset;
        value = (high | low) & ((1 << count) - 1);
    } else {
        data = mWords;
        int offset = mBitPosition & 31;
        unsigned int index = mBitPosition >> 5;
        // Q14: the `-(offset) >> 31` term is all ones for a non-zero bit offset and zero for a
        // word-aligned position, where the `<< 32` leaves the next word unchanged.
        unsigned int high = data[index + 1] << (32 - offset) & ~((1 << (32 - offset)) - 1) & (unsigned int)(-offset >> 31);
        unsigned int low = data[index] >> offset;
        value = high | low;
    }

    mBitsRemaining -= count;
    mBitPosition += count;
    return value;
}
}   // namespace f4m_142908530

// @f4 0x142908600
namespace f4m_142908600 {
// src: reasoned names from the word buffer and bit cursor.
struct PackedWordReader
{
    const uint32_t* words;
    int bitsRemaining;
    int bitPosition;

    static inline uint32_t ShortField(const uint32_t* data, int position, int width)
    {
        const uint32_t index = static_cast<uint32_t>(position >> 5);
        const int offset = position & 31;
        const uint32_t lower = data[index] >> offset;
        const uint32_t upper = data[index + 1] << (32 - offset);
        return (lower | (upper & ~((1 << (31 - offset)) - 1))) & ((1 << width) - 1);
    }

    static inline uint32_t FullWord(const uint32_t* data, int position)
    {
        const uint32_t index = static_cast<uint32_t>(position >> 5);
        const int offset = position & 31;
        const uint32_t lower = data[index] >> offset;
        const uint32_t upper = data[index + 1] << (32 - offset);
        return lower | ((upper & ~((1 << (32 - offset)) - 1))
                        & static_cast<uint32_t>(-offset >> 31));
    }

    __forceinline uint32_t ReadShortField(int width)
    {
        const int position = bitPosition;
        const uint32_t* data = words;
        const int offset = position & 31;
        const uint32_t index = static_cast<uint32_t>(position >> 5);
        const uint32_t lower = data[index];
        const uint32_t upper = data[index + 1];
        const uint32_t lowerBits = lower >> offset;
        const uint32_t upperMask = ~((1u << (31 - offset)) - 1);
        const uint32_t upperBits = (upper << (32 - offset)) & upperMask;

        // Q14: Preserve the cursor updates before applying the field width.
        bitsRemaining -= width;
        bitPosition += width;
        uint32_t field = upperBits | lowerBits;
        field &= (1u << width) - 1;
        return field;
    }

    __forceinline uint32_t ReadField(int width)
    {
        uint32_t field;
        if (width < 32) {
            field = ShortField(words, bitPosition, width);
        } else {
            field = FullWord(words, bitPosition);
        }
        bitsRemaining -= width;
        bitPosition += width;
        return field;
    }
};

// src: reasoned names from the packed run layout and iterator state.
struct PackedRunIterator
{
    PackedWordReader reader;
    int valueBitCount;
    int runBitCount;
    int valuesRemaining;
    uint32_t nextValue;
    uint32_t runRemaining;
    bool separateFields;
};

// src: reasoned name for advancing to the next value in a packed run.
uint32_t NextPackedRunValue(PackedRunIterator* runs)
{
    if (runs->runRemaining == 0) {
        if (!runs->separateFields) {
            const uint32_t fields = runs->reader.ReadShortField(runs->runBitCount + runs->valueBitCount);
            runs->nextValue = fields & ((1 << runs->valueBitCount) - 1);
            runs->runRemaining = fields >> runs->valueBitCount;
        } else {
            runs->nextValue = runs->reader.ReadField(runs->valueBitCount);
            runs->runRemaining = runs->reader.ReadField(runs->runBitCount);
        }
    }

    --runs->valuesRemaining;
    --runs->runRemaining;
    return runs->nextValue++;
}
}   // namespace f4m_142908600

// @f4 0x1429087f0
namespace f4m_1429087f0 {
struct BitStream
{
    uint32_t* words;
    uint32_t remainingBits;
    int32_t bitPos;

    uint32_t FUN_1429087f0(int32_t bitCount);
};

uint32_t BitStream::FUN_1429087f0(int32_t bitCount)
{
    int32_t pos = bitPos;
    const uint32_t* w = words;
    uint32_t wordIdx = static_cast<uint32_t>(pos >> 5);
    int32_t bitOffset = pos & 31;
    uint32_t lo = w[wordIdx] >> bitOffset;
    uint32_t hi = (w[wordIdx + 1] << (32 - bitOffset)) & ~((1u << (31 - bitOffset)) - 1u);
    remainingBits -= bitCount;
    bitPos = pos + bitCount;
    return (lo | hi) & ((1u << bitCount) - 1u);
}
}   // namespace f4m_1429087f0

// @f4 0x1429088a0
namespace f4m_1429088a0 {

namespace Umbra {

class Vector3 {
public:
    float x, y, z;
};

class Vector4 {
public:
    Vector4(const Vector3& v) : x(v.x), y(v.y), z(v.z), w(1.f) {}
    float x, y, z, w;
};

inline __m128 loadPoint(const Vector3& v)
{
    __declspec(align(16)) Vector4 point(v);
    return _mm_load_ps(&point.x);
}

class AABB {
public:
    Vector3 min, max;
};

class Vector4i {
public:
    int x, y, z, w;
};

struct PortalNode {
    int tileIndex;
    int cellIndex;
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

    void prefetch(int index) const
    {
        const uintptr_t address = reinterpret_cast<uintptr_t>(data) + index * elementSize;
        _mm_prefetch(reinterpret_cast<const char*>(address), _MM_HINT_T0);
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

class ImpTome;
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

class QueryContext {
public:
    void mapTile(MappedTile& tile, int index);
};

class Portal;
class PackedRunIterator {
public:
    const unsigned int* data;
    int remainingBits;
    int firstBit;
    int indexBits;
    int runBits;
    int remaining;
    int currentIndex;
    int currentRun;
    bool wide;
};

class CellGraphTraversal {
public:
    void prefetchNode(const PortalNode& node);

private:
    QueryContext* context;
    Vector3 position;
    AABB bounds;
    __m128 minPoint, maxPoint;
    __declspec(align(16)) float origin[3][4];
    __declspec(align(16)) float scaleFactors[3][4];
    ArrayMapper cellStarts;
    ArrayMapper cells;
    ArrayMapper externalCells;
    PortalNode currentCell;
    const Portal* portals;
    int portalCount;
    DataArray externalPortals;
    bool readingExternalPortals;
    PackedRunIterator objects;
    unsigned int* visited;
    int currentTile;
    MappedTile mapped;
    Vector4i localPosition;
    float portalExpansion;
};

// src: reasoned from QueryContext::mapTile and the two node array prefetches
void CellGraphTraversal::prefetchNode(const PortalNode& node)
{
    if (currentTile != node.tileIndex) {
        context->mapTile(mapped, node.tileIndex);
        currentTile = node.tileIndex;
        cells.setData(mapped.tile->getCells());
        externalCells.setData(mapped.getExternalCells());

        bounds = mapped.tile->bounds;
        // Broadcast the per-axis scale and origin for decoding 16-bit cell bounds.
        __m128 lo = loadPoint(bounds.min);
        __m128 hi = loadPoint(bounds.max);
        __m128 scale = _mm_mul_ps(_mm_sub_ps(hi, lo), _mm_set1_ps(1.f / 65535.f));

        _mm_store_ps(scaleFactors[0], _mm_shuffle_ps(scale, scale, _MM_SHUFFLE(0, 0, 0, 0)));
        _mm_store_ps(scaleFactors[1], _mm_shuffle_ps(scale, scale, _MM_SHUFFLE(1, 1, 1, 1)));
        _mm_store_ps(scaleFactors[2], _mm_shuffle_ps(scale, scale, _MM_SHUFFLE(2, 2, 2, 2)));
        _mm_store_ps(origin[0], _mm_shuffle_ps(lo, lo, _MM_SHUFFLE(0, 0, 0, 0)));
        _mm_store_ps(origin[1], _mm_shuffle_ps(lo, lo, _MM_SHUFFLE(1, 1, 1, 1)));
        _mm_store_ps(origin[2], _mm_shuffle_ps(lo, lo, _MM_SHUFFLE(2, 2, 2, 2)));

        // Express the query position in the same local coordinate system.
        localPosition.x = int((65535.f / (bounds.max.x - bounds.min.x)) * (position.x - bounds.min.x));
        localPosition.y = int((65535.f / (bounds.max.y - bounds.min.y)) * (position.y - bounds.min.y));
        localPosition.z = int((65535.f / (bounds.max.z - bounds.min.z)) * (position.z - bounds.min.z));

        __declspec(align(16)) Vector4 minVector(bounds.min);
        __declspec(align(16)) Vector4 maxVector(bounds.max);
        minPoint = _mm_load_ps(&minVector.x);
        maxPoint = _mm_load_ps(&maxVector.x);
        portalExpansion = mapped.tile->portalExpansion;
    }

    cells.prefetch(node.cellIndex);
    externalCells.prefetch(node.cellIndex);
}
}
}   // namespace f4m_1429088a0

// @f4 0x142908bd0
namespace f4m_142908bd0 {
struct Src_142908bd0
{
    uint8_t* data;      // 0x00
    uint32_t offset;    // 0x08
    uint32_t pad;       // 0x0c
    uint32_t words;     // 0x10
};

struct Dst_142908bd0
{
    uint8_t* ptr;       // 0x00
    uint32_t bitsLeft;  // 0x08
    uint32_t bitsUsed;  // 0x0c
    uint32_t a;         // 0x10
    uint32_t b;         // 0x14
    uint32_t d;         // 0x18
    uint32_t pad;       // 0x1c
    uint32_t zero;      // 0x20
    bool wide;          // 0x24

    void FUN_142908bd0(const Src_142908bd0* src, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
};

void Dst_142908bd0::FUN_142908bd0(const Src_142908bd0* src, uint32_t a_, uint32_t b_, uint32_t c, uint32_t d_)
{
    int n = a_ + b_;
    uint32_t used = n * c;
    uint32_t left = (src->words << 5) - used;
    if (left != 0)
    {
        ptr = src->data + src->offset;
        bitsLeft = left;
        bitsUsed = used;
    }
    a = a_;
    b = b_;
    zero = 0;
    wide = n > 31;
    d = d_;
}
}   // namespace f4m_142908bd0
