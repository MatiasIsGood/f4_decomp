// src/f4staging/f4blk_141dd0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141dda810
namespace f4m_141dda810 {
// Havok cloth setup: allocates a 0x110-byte buffer set from the thread block allocator,
// points its buffers at the source data and resets its two transforms to identity.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

class BlockAllocator {
public:
    virtual ~BlockAllocator();
    virtual void* BlockAlloc(int size);
    virtual void BlockFree(void* p, int size);
};

struct ThreadMemory {
    uint8_t unk00[0x58];
    BlockAllocator* allocator;  // +0x58
};

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern __m128 DAT_143828650;

struct Matrix4 {
    __m128 col0;
    __m128 col1;
    __m128 col2;
    __m128 col3;
};

struct ClothSetup {
    uint8_t unk00[0x58];
    void* triangles;        // +0x58
    int32_t indexCount;     // +0x60
    uint8_t unk64[0xe8];
    bool hasNormals;        // +0x14c
};

struct ClothSource {
    uint8_t unk00[0x10];
    ClothSetup* setup;      // +0x10
    void* positions;        // +0x18
    int32_t stride;         // +0x20
    uint8_t unk24[0x14];
    void* normals;          // +0x38
};

struct ClothBuffers {
    uint8_t unk00[0x10];
    void* positions;        // +0x10
    int32_t positionStride; // +0x18
    uint8_t positionType;   // +0x1c
    int32_t positionFlag;   // +0x20
    void* triangles;        // +0x28
    int32_t triangleCount;  // +0x30
    uint8_t triangleType;   // +0x34
    uint8_t triangleFlags;  // +0x35
    void* normals;          // +0x38
    int32_t normalStride;   // +0x40
    uint8_t normalType;     // +0x44
    int32_t normalFlag;     // +0x48
    uint8_t unk4c[0x34];
    Matrix4 transform0;     // +0x80
    Matrix4 transform1;     // +0xc0
};

ClothBuffers* FUN_141e18a80(void* mem);

ClothBuffers* FUN_141dda810(ClothSource* src)
{
    ThreadMemory* tm = (ThreadMemory*)TlsGetValue(DAT_145b02960);
    void* mem = tm->allocator->BlockAlloc(0x110);
    ClothBuffers* b = mem ? FUN_141e18a80(mem) : 0;
    b->positions = src->positions;
    b->positionStride = src->stride;
    b->positionType = 0x10;
    b->positionFlag = 1;
    if (src->setup->hasNormals) {
        b->normals = src->normals;
        b->normalStride = src->stride;
        b->normalType = 0x10;
        b->normalFlag = 1;
    } else {
        b->normals = 0;
        b->normalStride = 0;
        b->normalType = 0;
    }
    if (src->setup->indexCount > 0) {
        b->triangles = src->setup->triangles;
        b->triangleCount = src->setup->indexCount / 3;
        b->triangleType = 6;
        b->triangleFlags = 1;
    } else {
        b->triangles = 0;
        b->triangleCount = 0;
        b->triangleType = 0;
        b->triangleFlags = 0;
    }
    b->transform0.col0 = DAT_143828620;
    b->transform0.col1 = DAT_143828630;
    b->transform0.col2 = DAT_143828640;
    b->transform0.col3 = DAT_143828650;
    b->transform1.col0 = DAT_143828620;
    b->transform1.col1 = DAT_143828630;
    b->transform1.col2 = DAT_143828640;
    b->transform1.col3 = DAT_143828650;
    return b;
}
}   // namespace f4m_141dda810

// @f4 0x141dda970
namespace f4m_141dda970 {
char* FUN_141dda810(void* object);

// Creates the object's entry with FUN_141dda810 and initialises it: the owner pointer (from +0x28) and cleared state;
// returns the entry.
char* FUN_141dda970(char* object)
{
    char* entry = FUN_141dda810(object);
    *reinterpret_cast<void**>(entry + 0x10) = *reinterpret_cast<void**>(object + 0x28);
    *reinterpret_cast<void**>(entry + 0x38) = 0;
    *reinterpret_cast<uint32_t*>(entry + 0x40) = 0;
    entry[0x44] = 0;
    return entry;
}
}   // namespace f4m_141dda970

// @f4 0x141dda9a0
namespace f4m_141dda9a0 {
struct ArrayAllocator;
struct ReferencedObject;

struct ReferencedObject
{
    void* vtable;

    union ReferenceState
    {
        long word;
        struct
        {
            uint32_t references : 16;
            uint32_t ownership : 16;
        };
    } state;

    void AddReference()
    {
        if (state.ownership == 0)
            return;

        long expected;
        long desired;
        do
        {
            expected = state.word;
            desired = (expected & ~0xffff) | ((expected + 1) & 0xffff);
        } while (_InterlockedCompareExchange(&state.word, desired, expected) != expected);
    }
};
struct ObjectArray;
extern ArrayAllocator DAT_14382a4d0;
void FUN_1414d7200(ArrayAllocator* allocator, ObjectArray* array, int32_t elementSize);

struct ObjectArray
{
    ReferencedObject** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Append(ReferencedObject* object)
    {
        if (count == (capacityAndFlags & 0x3fffffff))
        {
            FUN_1414d7200(&DAT_14382a4d0, this, sizeof(ReferencedObject*));
        }
        entries[count] = object;
        ++count;
    }
};

struct Container
{
    uint8_t reserved[0x110];
    ObjectArray objects;

    void FUN_141dda9a0(ReferencedObject* object);
};

// Takes a reference to the object and appends it to the container's object array.
void Container::FUN_141dda9a0(ReferencedObject* object)
{
    object->AddReference();
    objects.Append(object);
}
}   // namespace f4m_141dda9a0

// @f4 0x141ddaad0
namespace f4m_141ddaad0 {
// One timer mark in a thread's monitor stream.
struct hkMonitorTimerCommand
{
    const char* m_commandAndMonitor;
    hkUint32 m_time0;

    void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
};

// The per-thread stream the profiling marks are written to.
struct hkMonitorStreamData
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    char* getEnd() const { return m_end; }
    void setEnd(char* apEnd) { m_end = apEnd; }

    void mark(const char* apCommandAndMonitor)
    {
        if (memoryAvailable())
        {
            hkMonitorTimerCommand* pCommand = reinterpret_cast<hkMonitorTimerCommand*>(getEnd());
            pCommand->m_commandAndMonitor = apCommandAndMonitor;
            pCommand->setTime();
            setEnd(reinterpret_cast<char*>(pCommand + 1));
        }
    }
};

extern hkThreadLocalData<hkMonitorStreamData*> DAT_145b02f18; // the calling thread's monitor stream
extern const char DAT_142c630d0[];                             // the timer end command

class hclSimClothData;

class hclSimClothInstance : public hkReferencedObject
{
public:
    void updateParticlesAabb();

    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
    hkArray<hkVector4f> m_particleNormals;
    hkAabb m_particlesAabb;
    hkAabb m_collisionParticlesAabb;
    hkAabb m_landscapeCollisionParticlesAabb;
};

// src: PC_PDB_2019 0x141ddaad0
void hclSimClothInstance::updateParticlesAabb()
{
    hkMonitorStreamData& rStream = *DAT_145b02f18.getData();
    rStream.mark("TtUpdate Particles AABB");

    hkAabb aabb;
    aabb.setEmpty();
    const int numParticles = m_particlePositions.getSize();
    const hkVector4f* position = m_particlePositions.begin();
    for (int i = 0; i < numParticles; ++i, ++position)
    {
        aabb.includePoint(*position);
    }
    m_particlesAabb = aabb;

    rStream.mark(DAT_142c630d0);
}
}   // namespace f4m_141ddaad0

// @f4 0x141ddaf30
namespace f4m_141ddaf30 {
// Returns the object's override at +0x1D8, or else the part at +0x10 of the object its +0x10 points to.
char* FUN_141ddaf30(const char* object)
{
    char* found = *reinterpret_cast<char* const*>(object + 0x1D8);
    if (!found) {
        found = *reinterpret_cast<char* const*>(object + 0x10) + 0x10;
    }
    return found;
}
}   // namespace f4m_141ddaf30
