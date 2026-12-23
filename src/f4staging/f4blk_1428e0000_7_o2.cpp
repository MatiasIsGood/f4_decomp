// src/f4staging/f4blk_1428e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <cstddef>
#include <emmintrin.h>
#include <stdint.h>
#include <float.h>
#include <limits.h>

// @f4 0x1428e7440
namespace f4m_1428e7440 {
namespace Umbra
{

struct BuilderAllocator // src: reasoned
{
    virtual ~BuilderAllocator();
    virtual void* allocate(unsigned int size, const char* info);
    virtual void deallocate(void* memory);
};

class OutOfMemoryException // src: PDB 1.10.155
{
};

struct MemEntry // src: reasoned
{
    void* object;          // 0x00
    unsigned char pad[0x10];
}; // 0x18 bytes

struct RuntimeStructBuilder // src: PDB 1.10.155
{
    BuilderAllocator* allocator0;     // 0x00
    unsigned char pad00[0x85];
    bool ownsData;                    // 0x8d
    unsigned char pad8e[2];
    BuilderAllocator* allocator;      // 0x90
    MemEntry* entries;                // 0x98
    int capacity;                     // 0xa0
    int count;                        // 0xa4
};

} // namespace Umbra

void FUN_1428e7440(Umbra::RuntimeStructBuilder* builder)
{
    if (!builder->ownsData)
    {
        int index = 0;
        if (builder->count > 0)
        {
            size_t byteOffset = 0;
            do
            {
                Umbra::MemEntry* entry = (Umbra::MemEntry*)((unsigned char*)builder->entries + byteOffset);
                void* object = entry->object;
                Umbra::BuilderAllocator* allocator = builder->allocator0;
                if (object)
                {
                    unsigned int headerSize = *(unsigned int*)((unsigned char*)object - 4);
                    allocator->deallocate((unsigned char*)object - headerSize);
                }
                ++index;
                byteOffset += 0x18;
            } while (index < builder->count);
        }
    }

    if (builder->capacity < 0)
    {
        void* memory = builder->allocator->allocate(16, 0);
        if (!memory)
            throw Umbra::OutOfMemoryException();

        Umbra::MemEntry* newEntries = (Umbra::MemEntry*)((unsigned char*)memory + 16);
        *(unsigned int*)memory = 0;
        builder->capacity = 0;

        if (newEntries)
        {
            if (builder->entries)
                builder->allocator->deallocate((unsigned char*)builder->entries - 16);
            builder->entries = newEntries;
        }
    }

    builder->count = 0;
}
}   // namespace f4m_1428e7440

// @f4 0x1428e7580
namespace f4m_1428e7580 {
// src: reasoned (the object a handle part belongs to; the part sits at 0x10)
struct HandleHead_1428e7580
{
    uint8_t unk00[0x10];
};

struct HandlePart_1428e7580
{
    uint8_t unk00[8];
};

struct Handle_1428e7580 : HandleHead_1428e7580, HandlePart_1428e7580
{
};

// src: reasoned (the manager that releases handles, slot 2)
class Manager_1428e7580
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Release(Handle_1428e7580* handle); // slot 2
};

// src: reasoned
struct HandlePair_1428e7580
{
    void FUN_1428e7580();

    Manager_1428e7580*    manager; // 0x00
    HandlePart_1428e7580* first;   // 0x08
    HandlePart_1428e7580* second;  // 0x10
    int32_t               index;   // 0x18
    uint32_t              unk1C;   // 0x1C
    uint32_t              unk20;   // 0x20
};

// Releases both handles and resets the pair.
void HandlePair_1428e7580::FUN_1428e7580()
{
    if (first)
        manager->Release(static_cast<Handle_1428e7580*>(first));
    if (second)
        manager->Release(static_cast<Handle_1428e7580*>(second));
    index = -1;
    first = NULL;
    second = NULL;
    unk1C = 0;
    unk20 = 0;
}
}   // namespace f4m_1428e7580

// @f4 0x1428e75d0
namespace f4m_1428e75d0 {
struct FUN_1428e6200_Struct
{
    void* allocator;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

extern "C" void FUN_1428e75d0(FUN_1428e6200_Struct* self)
{
    uint64_t p1 = self->unk08;
    if (p1 != 0)
    {
        void* alloc = self->allocator;
        void** vtable = *reinterpret_cast<void***>(alloc);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(vtable[2]);
        freeFunc(alloc, reinterpret_cast<void*>(p1 - 0x10));
    }

    uint64_t p2 = self->unk10;
    if (p2 != 0)
    {
        void* alloc = self->allocator;
        void** vtable = *reinterpret_cast<void***>(alloc);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(vtable[2]);
        freeFunc(alloc, reinterpret_cast<void*>(p2 - 0x10));
    }

    self->unk18 = 0xFFFFFFFF;
    self->unk08 = 0;
    self->unk10 = 0;
    *reinterpret_cast<uint64_t*>(&self->unk1c) = 0;
}
}   // namespace f4m_1428e75d0

// @f4 0x1428e7620
namespace f4m_1428e7620 {
// A block allocator whose third vtable slot releases a block.
class BlockAllocator
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Free(void* block);
};

void FUN_1428f2f40(void* container, int mode);

// Releases the two owned blocks, clears the entry fields and resets the two
// inline containers of the owning object.
void FUN_1428e7620(unsigned char* self)
{
    void* first = *(void**)(self + 0x10);
    if (first)
        (*(BlockAllocator**)(self + 0x08))->Free((unsigned char*)first - 0x10);

    void* second = *(void**)(self + 0x18);
    if (second)
        (*(BlockAllocator**)(self + 0x08))->Free((unsigned char*)second - 0x10);

    *(void**)(self + 0x10) = 0;
    *(void**)(self + 0x18) = 0;
    *(int*)(self + 0x20) = -1;
    *(long long*)(self + 0x24) = 0;
    FUN_1428f2f40(self + 0x30, 0);
    FUN_1428f2f40(self + 0x48, 0);
}
}   // namespace f4m_1428e7620

// @f4 0x1428e7690
namespace f4m_1428e7690 {
// A block allocator with a virtual free.  src: reasoned name
struct BlockAllocator {
    void** vtable;  // +0x00
};

// The owning block.  src: reasoned name
struct Block {
    BlockAllocator* alloc;  // +0x00
    void* data;             // +0x08
    uint32_t count;         // +0x10
    uint32_t field14;       // +0x14
    uint32_t field18;       // +0x18
};

typedef void (*FreeBlock)(BlockAllocator* alloc, void* base);

// Releases the block's memory and clears the block.  src: reasoned name
void FUN_1428e7690(Block* self, bool release)
{
    if (release) {
        void* data = self->data;
        BlockAllocator* alloc = self->alloc;
        if (data != NULL) {
            uint32_t header = ((uint32_t*)data)[-1];
            ((FreeBlock)alloc->vtable[2])(alloc, (char*)data - header);
        }
    }
    self->field14 = 0;
    self->field18 = 0;
    self->data = 0;
    self->count = 0;
    self->alloc = 0;
}
}   // namespace f4m_1428e7690

// @f4 0x1428e76d0
namespace f4m_1428e76d0 {
namespace Umbra {

class Allocator
{
public:
    virtual ~Allocator() {}
    virtual void* allocate(size_t size, const char* info) = 0;
    virtual void deallocate(void* ptr) = 0;
};

class OutOfMemoryException
{
};

Allocator* FUN_1428e39d0(); // Umbra::getAllocator (src: PDB 1.10.155)

template <typename T>
class Array
{
public:
    bool reset(int count);
    bool pushBack(const T& value);
    bool resize(int count) { return update(count, true, false, false); }
    int getSize() const { return size; }
    T& operator[](int index) { return data[index]; }
    void setAllocator(Allocator* newAllocator)
    {
        allocator = newAllocator;
        if (!allocator)
            allocator = FUN_1428e39d0();
    }

    Allocator* allocator;
    T* data;
    int capacity;
    int size;

private:
    bool update(int count, bool keepData, bool zeroNew, bool shrink);
};

struct ImpTome
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038,
    unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078,
    unk080, unk088; // +0x00
    int entryCount;
    int unk094; // +0x94
    uint64_t unk098; // +0x98
    uint32_t entriesOffset;

    const char* dataAt(size_t offset) const {
        return reinterpret_cast<const char*>(this) + offset;
    }
};

class RuntimeTomeGenerator
{
public:
    struct TileLocation
    {
        int tome;
        int index;
        int minLevel;
        int maxLevel;
        int lodLevel;
    };

    struct GeneratorTile
    {
        const void* source;
        TileLocation location;
        uint64_t unknown020;
        uint64_t unknown028;
    };

    struct EmptyTile
    {
        uint64_t unk000, unk008, unk010, unk018, unk020, unk028;
    };

    struct Estimate
    {
        uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038,
        unk040;
    };

private:
    char collectTiles();

    Allocator* allocator;
    uint64_t unk008;
    Estimate estimate;
    ImpTome** impTomes;
    int impTomeCount;
    int unk064;
    Array<GeneratorTile> generatorTiles;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8;
    Array<int> tileIndexes;
    Array<int> tileStarts;
    Array<EmptyTile> emptyTiles;
    uint64_t unk0F8, unk100, unk108, unk110, unk118, unk120, unk128, unk130,
    unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170,
    unk178, unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0,
    unk1B8, unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0,
    unk1F8, unk200, unk208, unk210, unk218, unk220, unk228, unk230,
    unk238, unk240, unk248, unk250, unk258, unk260;
    // The failure codes distinguish a bad input from the special status returned as 2.
    enum Failure { ALLOCATION_FAILED = 1, INVALID_TOME = 2, TOME_STATUS_2 = 4 };
    int status;
};

int FUN_1428a3670(const ImpTome* tome, bool flag); // Umbra::checkStatus (src: PDB 1.10.155)
void FUN_1428e9a80(ImpTome* const* tomes, int tomeCount, const Array<RuntimeTomeGenerator::GeneratorTile>& tiles, RuntimeTomeGenerator::Estimate& estimateOut); // RuntimeTomeGenerator::estimateTome (src: PDB 1.10.155)

// src: Reasoned name from the generator tile array, tome status checks and size estimate.
char RuntimeTomeGenerator::collectTiles()
{
    static_assert(sizeof(GeneratorTile) == 0x30, "tile stride");
    static_assert(offsetof(ImpTome, entryCount) == 0x90, "entry count");
    static_assert(offsetof(ImpTome, entriesOffset) == 0xa0, "relative offsets");
    static_assert(offsetof(RuntimeTomeGenerator, impTomes) == 0x58, "sources");
    static_assert(offsetof(RuntimeTomeGenerator, generatorTiles) == 0x68, "output tiles");
    static_assert(offsetof(RuntimeTomeGenerator, tileIndexes) == 0xb0, "first tile per tome");
    static_assert(offsetof(RuntimeTomeGenerator, tileStarts) == 0xc8, "tile starts");
    static_assert(offsetof(RuntimeTomeGenerator, emptyTiles) == 0xe0, "empty tiles");
    static_assert(offsetof(RuntimeTomeGenerator, status) == 0x268, "failure status");

    Array<GeneratorTile>& tiles = generatorTiles;
    ImpTome** const& sources = impTomes;
    tileIndexes.setAllocator(allocator);
    tileIndexes.reset(0);

    generatorTiles.setAllocator(allocator);
    if (!generatorTiles.reset(impTomeCount))
    {
        status = ALLOCATION_FAILED;
        return false;
    }
    generatorTiles.reset(0);

    for (int i = 0; i < impTomeCount; ++i)
    {
        Array<GeneratorTile>& tilesPush = generatorTiles;
        if (!sources[i])
        {
            status = INVALID_TOME;
            return false;
        }
        int result = FUN_1428a3670(sources[i], false);
        if (result == 2)
        {
            status = TOME_STATUS_2;
            return false;
        }
        if (result != 0)
        {
            status = INVALID_TOME;
            return false;
        }

        const ImpTome* source = sources[i];
        const int entryCount = source->entryCount;
        struct { uint32_t rz_v; } entriesOffset = { source->entriesOffset };
        if (!tileIndexes.pushBack(tilesPush.getSize()))
        {
            status = ALLOCATION_FAILED;
            return false;
        }
        int entryIndex = 0;
        if (entryCount > 0)
        {
        const uint32_t* entries = reinterpret_cast<const uint32_t*>(source->dataAt(entriesOffset.rz_v));
            while (entryCount > entryIndex)
            {
            struct { uint32_t rz_v; } offset = { *entries };
            GeneratorTile tile;
            // Q14: Test the stored 32-bit offset.rz_v before adding it to the current base.
            tile.source = static_cast<uint32_t>(offset.rz_v) == 0 ? nullptr : sources[i]->dataAt(offset.rz_v);
            tile.location.tome = 0;
            tile.location.minLevel = -1;
            tile.location.maxLevel = 63;
            tile.location.lodLevel = 63;
            tile.location.index = entryIndex;
            tile.unknown020 = 0;
            tile.unknown028 = 0;
            const int tileIndex = tiles.size;
            tiles.resize(tileIndex + 1);
            tiles.data[tileIndex] = tile;
            ++entries;
            ++entryIndex;
            }
        }
    }

    FUN_1428e9a80(impTomes, impTomeCount, tiles, estimate);

    Array<int>& starts = tileStarts;
    starts.setAllocator(allocator);
    // Reserve for the collected tiles, then empty the array without discarding capacity.
    starts.reset(tiles.getSize());
    if (starts.capacity < 0)
    {
        int* block = static_cast<int*>(starts.allocator->allocate(16, 0));
        if (!block)
            throw OutOfMemoryException();
        block[0] = 0;
        starts.capacity = 0;
        int* data = block + 4;
        if (data)
        {
            if (starts.data)
                starts.allocator->deallocate(starts.data - 4);
            starts.data = data;
        }
    }
    starts.size = 0;

    emptyTiles.setAllocator(allocator);
    emptyTiles.reset(0);
    return true;
}

} // namespace Umbra
}   // namespace f4m_1428e76d0

// @f4 0x1428e79f0
#pragma push_macro("BUILD_PORTAL_LINK")
#pragma push_macro("SIMDCompareGT32")
#pragma push_macro("SIMDFloatToInt")
#pragma push_macro("SIMDIntToFloat")
#pragma push_macro("SIMDMax32")
#pragma push_macro("SIMDMin32")
#pragma push_macro("SIMDMultiply")
#pragma push_macro("SIMDMultiplyAdd")
#pragma push_macro("SIMDSelect32")
#pragma push_macro("SIMDStoreAligned32")
#pragma push_macro("SIMDSub")
#pragma push_macro("UMBRA_ALIGNED")
#pragma push_macro("UMBRA_ASSERT")
#pragma push_macro("UMBRA_ATTRIBUTE_ALIGNED")
#pragma push_macro("UMBRA_ATTRIBUTE_ALIGNED16")
#pragma push_macro("UMBRA_FORCE_INLINE")
#pragma push_macro("UMBRA_INLINE")
#pragma push_macro("getFaceAxis")
namespace f4m_1428e79f0 {
extern const __m128 DAT_146733710;

namespace Umbra
{

typedef uint8_t  UINT8;
typedef uint16_t UINT16;
typedef uint32_t UINT32;
typedef int32_t  INT32;

#define UMBRA_FORCE_INLINE __forceinline
#define UMBRA_INLINE __inline
#define UMBRA_ASSERT(x) ((void)0)
#define UMBRA_ALIGNED(X) __declspec(align(X))
#define UMBRA_ATTRIBUTE_ALIGNED(X, T) UMBRA_ALIGNED(X) T
#define UMBRA_ATTRIBUTE_ALIGNED16(T) UMBRA_ALIGNED(16) T

template <class T> static inline const T& min2(const T& a, const T& b) { return a <= b ? a : b; }
template <class T> static inline const T& max2(const T& a, const T& b) { return a >= b ? a : b; }

enum Axis
{
    AXIS_X = 0,
    AXIS_Y = 1,
    AXIS_Z = 2
};

enum Face
{
    FACE_NEGATIVE_X = 0,
    FACE_POSITIVE_X = 1,
    FACE_NEGATIVE_Y = 2,
    FACE_POSITIVE_Y = 3,
    FACE_NEGATIVE_Z = 4,
    FACE_POSITIVE_Z = 5
};

#define BUILD_PORTAL_LINK(face, outside, user, hierarchy, slot) ((face) << 29 | (outside) << 28 | (user) << 27 | (hierarchy) << 26 | (slot))
#define getFaceAxis(face) ((Umbra::Axis)(((face) >> 1) & 3))

typedef __m128  SIMDRegister;
typedef __m128i SIMDRegister32;

#define SIMDSub(a, b) _mm_sub_ps(a, b)
#define SIMDMultiply(a, b) _mm_mul_ps(a, b)
#define SIMDMultiplyAdd(a, b, c) _mm_add_ps(_mm_mul_ps(a, b), c)
#define SIMDCompareGT32(a, b) _mm_cmpgt_epi32(a, b)
#define SIMDSelect32(a, b, c) _mm_or_si128(_mm_andnot_si128(c, a), _mm_and_si128(b, c))
#define SIMDMin32(a, b) SIMDSelect32(a, b, SIMDCompareGT32(a, b))
#define SIMDMax32(a, b) SIMDSelect32(b, a, SIMDCompareGT32(a, b))
#define SIMDStoreAligned32(a, dst) _mm_store_si128((__m128i*)(dst), (a))
#define SIMDIntToFloat(v) _mm_cvtepi32_ps(v)
#define SIMDFloatToInt(v) _mm_cvttps_epi32(v)

UMBRA_FORCE_INLINE SIMDRegister32 SIMDLoad32(int a, int b, int c, int d)
{
    return _mm_set_epi32(d, c, b, a);
}

UMBRA_FORCE_INLINE int SIMDCompareGTTestAny32(const SIMDRegister32& a, const SIMDRegister32& b)
{
    return _mm_movemask_epi8(SIMDCompareGT32(a, b));
}

class Allocator;
class TomeContext;

class Base
{
public:
    Base(Allocator* heap = 0) : m_heap(heap) {}
protected:
    Allocator* m_heap;
};

template <class T>
class Array : public Base
{
public:
    UMBRA_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    UMBRA_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    UMBRA_FORCE_INLINE int getSize(void) const { return m_size; }
    bool pushBack(const T& element);

private:
    T*  m_data;
    int m_allocated;
    int m_size;
};

class Vector2i
{
public:
    enum Empty { NO_INIT };
    int32_t i, j;

    UMBRA_FORCE_INLINE Vector2i(Empty) {}
    UMBRA_FORCE_INLINE Vector2i(void) : i(0), j(0) {}
    UMBRA_FORCE_INLINE Vector2i(const Vector2i& s) : i(s.i), j(s.j) {}
    UMBRA_FORCE_INLINE Vector2i(int ci, int cj) : i(ci), j(cj) {}
    UMBRA_FORCE_INLINE const int32_t& operator[](int n) const { return (&i)[n]; }
    UMBRA_FORCE_INLINE int32_t& operator[](int n) { return (&i)[n]; }
};

class Vector3
{
public:
    enum Empty { NO_INIT };
    float x, y, z;

    UMBRA_FORCE_INLINE explicit Vector3(Empty) {}
    UMBRA_FORCE_INLINE Vector3(void) : x(0.0f), y(0.0f), z(0.0f) {}
    UMBRA_FORCE_INLINE Vector3(const Vector3& s) { x = s.x; y = s.y; z = s.z; }
    UMBRA_FORCE_INLINE Vector3(float cx, float cy, float cz) : x(cx), y(cy), z(cz) {}
    UMBRA_FORCE_INLINE const float& operator[](int i) const { return (&x)[i]; }
    UMBRA_FORCE_INLINE float& operator[](int i) { return (&x)[i]; }
};

UMBRA_FORCE_INLINE Vector3 operator-(const Vector3& v1, const Vector3& v2)
{
    return Vector3(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
}

class Vector4
{
public:
    float x, y, z, w;

    UMBRA_FORCE_INLINE Vector4(void) : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    UMBRA_FORCE_INLINE Vector4(float cx, float cy, float cz, float cw) : x(cx), y(cy), z(cz), w(cw) {}
    UMBRA_FORCE_INLINE Vector4(const Vector4& s) : x(s.x), y(s.y), z(s.z), w(s.w) {}
};

class Vector4i
{
public:
    int32_t i, j, k, l;

    UMBRA_FORCE_INLINE Vector4i(void) : i(0), j(0), k(0), l(0) {}
    UMBRA_FORCE_INLINE Vector4i(const Vector4i& s) : i(s.i), j(s.j), k(s.k), l(s.l) {}
    UMBRA_FORCE_INLINE Vector4i(int ci, int cj, int ck, int cl) : i(ci), j(cj), k(ck), l(cl) {}
};

template <typename VectorT, typename Elem>
class RectBase
{
private:
    VectorT m_min;
    VectorT m_max;

public:
    enum Empty { NO_INIT };

    UMBRA_FORCE_INLINE RectBase(Empty) : m_min(VectorT::NO_INIT), m_max(VectorT::NO_INIT) {}
    UMBRA_FORCE_INLINE RectBase(void) : m_min(INT_MAX, INT_MAX), m_max(-INT_MAX, -INT_MAX) {}
    UMBRA_FORCE_INLINE RectBase(const RectBase& s) : m_min(s.m_min), m_max(s.m_max) {}
    UMBRA_FORCE_INLINE RectBase(const VectorT& mn, const VectorT& mx) { set(mn, mx); }
    UMBRA_FORCE_INLINE void set(const VectorT& mn, const VectorT& mx) { m_min = mn; m_max = mx; }
    UMBRA_FORCE_INLINE void setMin(int i, Elem f) { m_min[i] = f; }
    UMBRA_FORCE_INLINE void setMax(int i, Elem f) { m_max[i] = f; }
    UMBRA_FORCE_INLINE const VectorT& getMin(void) const { return m_min; }
    UMBRA_FORCE_INLINE const VectorT& getMax(void) const { return m_max; }
};

typedef RectBase<Vector2i, int> Recti;

class AABB
{
private:
    Vector3 m_min;
    Vector3 m_max;

public:
    enum Empty { NO_INIT };

    UMBRA_FORCE_INLINE AABB(Empty) : m_min(Vector3::NO_INIT), m_max(Vector3::NO_INIT) {}
    UMBRA_FORCE_INLINE AABB(void) : m_min(FLT_MAX, FLT_MAX, FLT_MAX), m_max(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    UMBRA_FORCE_INLINE AABB(const AABB& s) : m_min(s.m_min), m_max(s.m_max) {}
    UMBRA_FORCE_INLINE AABB(const Vector3& mn, const Vector3& mx) { set(mn, mx); }
    UMBRA_FORCE_INLINE void set(const Vector3& mn, const Vector3& mx) { m_min = mn; m_max = mx; }
    UMBRA_FORCE_INLINE const Vector3& getMin(void) const { return m_min; }
    UMBRA_FORCE_INLINE const Vector3& getMax(void) const { return m_max; }
    UMBRA_FORCE_INLINE Vector3 getDimensions(void) const { return m_max - m_min; }

    UMBRA_FORCE_INLINE Vector4 getFaceRect(int face) const
    {
        int axis = face >> 1;
        Vector4 r;
        r.x = m_min[(axis + 1) % 3];
        r.y = m_min[(axis + 2) % 3];
        r.z = m_max[(axis + 1) % 3];
        r.w = m_max[(axis + 2) % 3];
        return r;
    }
};

class DataPtr
{
public:
    DataPtr(void) : m_offset(0) {}
    DataPtr(UINT32 ofs) : m_offset(ofs) {}
    const void* getAddrNoCheck(const void* base) const { return (const UINT8*)base + m_offset; }

private:
    UINT32 m_offset;
};

class DataArray
{
public:
    DataArray(void) : m_base(0), m_ofs(), m_elemSize(0), m_count(0) {}
    DataArray(const void* base, DataPtr ofs, int elemSize, int count)
        : m_base(base), m_ofs(ofs), m_elemSize(elemSize), m_count(count) {}

    template <class T>
    void getElem(T& elem, int idx) const
    {
        const void* addr = m_ofs.getAddrNoCheck(m_base);
        elem = *((const T*)addr + idx);
    }

    const void* m_base;
    DataPtr     m_ofs;
    int         m_elemSize;
    int         m_count;
};

struct SerializedTreeData
{
    UINT32  m_nodeCount_mapWidth;
    DataPtr m_treeData;
    DataPtr m_map;
    UINT32  m_numSplitValues;
    DataPtr m_splitValues;
};

struct PackedAABB
{
    UINT32 mnx_mny;
    UINT32 mnz_mxx;
    UINT32 mxy_mxz;
};

class CellNode
{
public:
    int getClusterIndex(void) const { return clusterIndex; }
    int getClusterCount(void) const { return clusterCount; }

private:
    UINT32     portalIdx;
    UINT32     portalCount;
    UINT32     objIdx;
    UINT32     objCount;
    UINT32     clusterIndex;
    UINT32     clusterCount;
    PackedAABB bounds;
};

class ExtCellNode
{
public:
    int getPortalIndex(void) const { return portalIdx; }
    int getPortalCount(void) const { return portalCount; }

private:
    UINT32 portalIdx;
    UINT32 portalCount;
};

class Portal
{
public:
    Face getFace(void) const { return (Face)(link >> 29); }
    bool isOutside(void) const { return ((link >> 28) & 0x1) ? true : false; }
    bool isHierarchy(void) const { return ((link >> 26) & 0x1) ? true : false; }
    int  getTargetTileIdx(void) const { return link & 0x3FFFFFF; }
    int  getTargetIndex(void) const { return idx_z >> 16; }

    UINT32 link;
    UINT32 idx_z;
    UINT32 xmn_xmx;
    UINT32 ymn_ymx;
};

class ExtTile
{
public:
    int     m_tomeIdx;
    UINT32  m_exitPortalMask;
    DataPtr m_extCells;
    DataPtr m_extPortals;
    int     m_localSlot;
    int     m_pad[3];
};

class ImpTome
{
public:
    AABB getAABB(void) const { return AABB(m_treeMin, m_treeMax); }

private:
    UINT32             m_versionMagic;
    UINT32             m_crc32;
    UINT32             m_size;
    float              m_lodBaseDistance;
    UINT32             m_flags;
    Vector3            m_treeMin;
    Vector3            m_treeMax;
    SerializedTreeData m_tileTree;
};

class ImpTile
{
public:
    enum Flags
    {
        TILEFLAG_ISLEAF  = (1 << 0),
        TILEFLAG_ISEMPTY = (1 << 1)
    };

    UINT32         getFlags(void) const { return ((UINT32)m_sizeAndFlags) & 0xFF; }
    bool           isLeaf(void) const { return (getFlags() & TILEFLAG_ISLEAF) != 0; }
    const Vector3& getTreeMin(void) const { return m_treeMin; }
    const Vector3& getTreeMax(void) const { return m_treeMax; }
    int            getNumCells(void) const { return ((UINT32)m_numCellsAndClusters) & 0xFFFF; }
    DataArray      getCellNodes(void) const { return DataArray(this, m_cells, sizeof(CellNode), getNumCells()); }

private:
    Vector3            m_treeMin;
    Vector3            m_treeMax;
    SerializedTreeData m_viewTree;
    int                m_sizeAndFlags;
    float              m_portalExpand;
    int                m_numCellsAndClusters;
    DataPtr            m_cells;
    DataPtr            m_portals;
    DataPtr            m_bsp;
    int                m_numBspNodes;
    DataPtr            m_planes;
    int                m_numPlanes;
};

class KDTree
{
private:
    UINT32        m_numNodes;
    const UINT32* m_data;
    const UINT32* m_lut;
    DataArray     m_splitValues;
};

class RuntimeStructBuilder
{
private:
    struct HeapBlock;
    struct MemEntry
    {
        UINT32 base;
        UINT32 cur;
    };

    Allocator*       m_allocator;
    MemEntry         m_stack[16];
    int              m_stackPos;
    bool             m_inHeap;
    bool             m_reservedOutput;
    Array<HeapBlock> m_blocks;
};

class RuntimeTomeGenerator
{
public:
    struct ExternalPortal
    {
        UINT32 link;
        UINT32 idx_z;
        Recti  rect;
        int    next;
    };

private:
    struct Estimate
    {
        int numTargets;
        int numMaxCells;
        int numGates;
        int numMaxClusters;
    };

    struct GeneratorTile
    {
        const ImpTile* m_tile;
        int            m_slot;
        int            m_local;
        int            m_parentTile;
        int            m_borderMask;
        int            m_exitPortalMask;
        ExtCellNode*   m_extCells;
        Portal*        m_extPortals;
    };

    struct EmptyTile;
    typedef Array<GeneratorTile> TileArray;

    void       combineClusterPortals(int input, int leafIndex);
    bool       isEmpty(int inputIndex) { return inputIndex >= m_tiles.getSize(); }
    inline int getCluster(int index, int cell);

    Allocator*            m_mainAllocator;
    Allocator*            m_resultAllocator;
    Estimate              m_estimate;
    KDTree                m_topLevelTree;
    UINT32                m_flags;
    const ImpTome**       m_tomes;
    int                   m_numTomes;
    TileArray             m_tiles;
    AABB                  m_minBounds;
    AABB                  m_bounds;
    Array<int>            m_leafStarts;
    Array<int>            m_slotToIndex;
    Array<EmptyTile>      m_emptyTiles;
    Array<DataPtr>        m_emptySlotOfs;
    int                   m_numSlots;
    bool                  m_missingMatchingData;
    KDTree                m_defaultTree;
    Array<int>            m_oldNewTileMap;
    Array<int>            m_newOldTileMap;
    int                   m_connectedFaces;
    int                   m_prematchedFaces;
    Array<ExternalPortal> m_extPortals;
    Array<int>            m_cellPortalHeads;
    RuntimeStructBuilder  m_builder;
    TomeContext*          m_tomeContexts;
    ExtTile*              m_extTiles;
    int                   m_errorCode;
};

static inline Recti fixedPoint(const Vector4& rect, const AABB& bounds, int axisX, int axisY)
{
    Vector3 dim = bounds.getDimensions();
    float xmn = (rect.x - bounds.getMin()[axisX]) / dim[axisX];
    float xmx = (rect.z - bounds.getMin()[axisX]) / dim[axisX];
    float ymn = (rect.y - bounds.getMin()[axisY]) / dim[axisY];
    float ymx = (rect.w - bounds.getMin()[axisY]) / dim[axisY];

    return Recti(Vector2i((int)(xmn * 65535.f), (int)(ymn * 65535.f)),
                 Vector2i((int)(xmx * 65535.f), (int)(ymx * 65535.f)));
}

static inline Recti fixedPoint(const Vector4& rect, const AABB& bounds, int face)
{
    int axis = getFaceAxis(face);
    int axisX = (axis + 1) % 3;
    int axisY = (axis + 2) % 3;

    return fixedPoint(rect, bounds, axisX, axisY);
}

inline static void loadSIMDRect(const Recti& rect, SIMDRegister32& mn, SIMDRegister32& mx)
{
    mn = SIMDLoad32(rect.getMin().i, rect.getMin().j, 0, 0);
    mx = SIMDLoad32(rect.getMax().i, rect.getMax().j, 0, 0);
}

inline static void storeSIMDRect(Recti& rect, const SIMDRegister32& mn, const SIMDRegister32& mx)
{
    Vector4i UMBRA_ATTRIBUTE_ALIGNED(16, mn4);
    Vector4i UMBRA_ATTRIBUTE_ALIGNED(16, mx4);
    SIMDStoreAligned32(mn, (int*)&mn4);
    SIMDStoreAligned32(mx, (int*)&mx4);
    rect.set(Vector2i(mn4.i, mn4.j), Vector2i(mx4.i, mx4.j));
}

inline static bool isSIMDRectValid(const SIMDRegister32& mn, const SIMDRegister32& mx)
{
    return !SIMDCompareGTTestAny32(mn, mx);
}

inline static bool testSIMDRectIntersection(const SIMDRegister32& mna, const SIMDRegister32& mxa, const SIMDRegister32& mnb, const SIMDRegister32& mxb)
{
    SIMDRegister32 mn = SIMDMax32(mna, mnb);
    SIMDRegister32 mx = SIMDMin32(mxa, mxb);
    return isSIMDRectValid(mn, mx);
}

static inline void unscaleRect(const Recti& subrect, const Recti& rect, SIMDRegister32& resultMn, SIMDRegister32& resultMx)
{
    SIMDRegister32 subrectMn32, subrectMx32;
    loadSIMDRect(rect, resultMn, resultMx);
    loadSIMDRect(subrect, subrectMn32, subrectMx32);

    SIMDRegister subrectMn = SIMDIntToFloat(subrectMn32);
    SIMDRegister scale = SIMDSub(SIMDIntToFloat(subrectMx32), subrectMn);
    scale = SIMDMultiply(scale, DAT_146733710);
    resultMn = SIMDFloatToInt(SIMDMultiplyAdd(SIMDIntToFloat(resultMn), scale, subrectMn));
    resultMx = SIMDFloatToInt(SIMDMultiplyAdd(SIMDIntToFloat(resultMx), scale, subrectMn));
}

int RuntimeTomeGenerator::getCluster(int index, int cell)
{
    CellNode node;
    m_tiles[index].m_tile->getCellNodes().getElem(node, cell);
    UMBRA_ASSERT(node.getClusterCount() == 0);
    return node.getClusterIndex();
}

} // namespace Umbra

inline static void FUN_1428efb40(
    Umbra::Array<Umbra::RuntimeTomeGenerator::ExternalPortal>& portals,
    int& firstHead,
    int lastHead,
    Umbra::UINT32 plink,
    Umbra::UINT32 idx_z,
    Umbra::SIMDRegister32& rectMn,
    Umbra::SIMDRegister32& rectMx)
{
    using namespace Umbra;
    typedef RuntimeTomeGenerator::ExternalPortal ExternalPortal;

    int idx = firstHead;
    while (idx != lastHead)
    {
        if (portals[idx - 1].link == plink &&
            portals[idx - 1].idx_z == idx_z)
        {
            SIMDRegister32 rectMnB, rectMxB;
            loadSIMDRect(portals[idx - 1].rect, rectMnB, rectMxB);

            if (testSIMDRectIntersection(rectMn, rectMx, rectMnB, rectMxB))
            {
                rectMn = SIMDMin32(rectMn, rectMnB);
                rectMx = SIMDMax32(rectMx, rectMxB);
                break;
            }
        }
        idx = portals[idx - 1].next;
    }

    if (idx != lastHead)
    {
        storeSIMDRect(portals[idx - 1].rect, rectMn, rectMx);

        const int cur = idx;

        bool done;
        do
        {
            done = true;

            int* node = &firstHead;

            while (*node != lastHead)
            {
                int idx = *node;

                if (cur != idx &&
                    portals[idx - 1].link == plink &&
                    portals[idx - 1].idx_z == idx_z)
                {
                    SIMDRegister32 rectMnB, rectMxB;
                    loadSIMDRect(portals[idx - 1].rect, rectMnB, rectMxB);

                    if (testSIMDRectIntersection(rectMn, rectMx, rectMnB, rectMxB))
                    {
                        rectMn = SIMDMin32(rectMn, rectMnB);
                        rectMx = SIMDMax32(rectMx, rectMxB);

                        storeSIMDRect(portals[cur - 1].rect, rectMn, rectMx);

                        *node = portals[idx - 1].next;

                        done = false;
                        break;
                    }
                }

                node = &portals[idx - 1].next;
            }
        } while (!done);
    }
    else
    {
        ExternalPortal extPortal;
        extPortal.link  = plink;
        extPortal.idx_z = idx_z;
        storeSIMDRect(extPortal.rect, rectMn, rectMx);
        extPortal.next  = firstHead;
        portals.pushBack(extPortal);

        firstHead = portals.getSize();
    }
}

namespace Umbra
{

// src: reasoned from Umbra::RuntimeTomeGenerator symbol layout
void RuntimeTomeGenerator::combineClusterPortals(int input, int leafIndex)
{
    if (!m_tiles[leafIndex].m_tile || !m_tiles[leafIndex].m_tile->isLeaf() || !m_tiles[leafIndex].m_borderMask)
        return;

    const ImpTile* leafInput = m_tiles[leafIndex].m_tile;

    ExtCellNode* cells = m_tiles[leafIndex].m_extCells;
    if (!cells)
        return;

    Recti UMBRA_ATTRIBUTE_ALIGNED16(rect);
    AABB aabbA = m_tomes[input]->getAABB();
    AABB aabbB = AABB(leafInput->getTreeMin(), leafInput->getTreeMax());

    for (int c = 0; c < leafInput->getNumCells(); c++)
    {
        int currentCluster = getCluster(leafIndex, c);
        Portal* portals = m_tiles[leafIndex].m_extPortals + cells[c].getPortalIndex();

        for (int p = 0; p < cells[c].getPortalCount(); p++)
        {
            if (portals[p].isHierarchy() || portals[p].isOutside())
                continue;

            rect.setMin(0, portals[p].xmn_xmx >> 16);
            rect.setMin(1, portals[p].ymn_ymx >> 16);
            rect.setMax(0, portals[p].xmn_xmx & 0xffff);
            rect.setMax(1, portals[p].ymn_ymx & 0xffff);

            Vector4 rectB  = aabbB.getFaceRect(portals[p].getFace());
            Recti   common = fixedPoint(rectB, aabbA, portals[p].getFace());
            SIMDRegister32 rectMn, rectMx;
            unscaleRect(common, rect, rectMn, rectMx);

            int targetSlot  = portals[p].getTargetTileIdx();
            int targetIndex = m_slotToIndex[targetSlot];

            if (isEmpty(targetIndex))
                continue;

            int targetCluster = getCluster(targetIndex, portals[p].getTargetIndex());
            UINT32 link  = BUILD_PORTAL_LINK(portals[p].getFace(), 0, 0, 0, targetCluster);
            UINT32 idx_z = (m_extTiles[targetSlot].m_tomeIdx << 16) | (portals[p].idx_z & 0xffff);

            FUN_1428efb40(m_extPortals, m_cellPortalHeads[currentCluster], 0,
                          link, idx_z, rectMn, rectMx);
        }
    }
}

} // namespace Umbra
}   // namespace f4m_1428e79f0
#pragma pop_macro("BUILD_PORTAL_LINK")
#pragma pop_macro("SIMDCompareGT32")
#pragma pop_macro("SIMDFloatToInt")
#pragma pop_macro("SIMDIntToFloat")
#pragma pop_macro("SIMDMax32")
#pragma pop_macro("SIMDMin32")
#pragma pop_macro("SIMDMultiply")
#pragma pop_macro("SIMDMultiplyAdd")
#pragma pop_macro("SIMDSelect32")
#pragma pop_macro("SIMDStoreAligned32")
#pragma pop_macro("SIMDSub")
#pragma pop_macro("UMBRA_ALIGNED")
#pragma pop_macro("UMBRA_ASSERT")
#pragma pop_macro("UMBRA_ATTRIBUTE_ALIGNED")
#pragma pop_macro("UMBRA_ATTRIBUTE_ALIGNED16")
#pragma pop_macro("UMBRA_FORCE_INLINE")
#pragma pop_macro("UMBRA_INLINE")
#pragma pop_macro("getFaceAxis")
