// src/f4staging/f4blk_1428a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>

// @f4 0x1428a7050
namespace f4m_1428a7050 {
namespace Umbra
{
class ImpCameraTransform;
void FUN_1428a77d0(ImpCameraTransform* imp);

class ImpCameraTransform
{
public:
    ImpCameraTransform()
    {
        FUN_1428a77d0(this);
    }
};

class CameraTransform
{
public:
    CameraTransform();

private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428a7050 (Umbra::CameraTransform::CameraTransform)
CameraTransform::CameraTransform()
{
    void* mem = this ? (void*)(((uintptr_t)this + 3) & ~(uintptr_t)3) : 0;
    new (mem) ImpCameraTransform;
}
}
}   // namespace f4m_1428a7050

// @f4 0x1428a70c0
namespace f4m_1428a70c0 {
// src: PDB 1.10.155
namespace Umbra
{

void FUN_142904c20(void* mapper, unsigned __int64 elementSize, unsigned __int64 capacity); // ArrayMapper::init

// Scratch area the query lends to the mappers.
struct StackAlloc
{
    unsigned __int64 m_reserved00;  // 0x00
    unsigned __int64 m_limit;       // 0x08
    unsigned __int64 m_next;        // 0x10
    unsigned __int64 m_top;         // 0x18

    void* allocate(unsigned __int64 size, const char* name);
};

// Running index handed out to each mapper the query builds.
struct MapperLimits
{
    unsigned int m_reserved;   // 0x00
    unsigned int m_nextIndex;  // 0x04
};

// Region storage of the query; only the region total is read here.
struct RegionStore
{
    unsigned int m_reserved[31];  // 0x00
    int m_regionCount;            // 0x7c
};

struct RegionSet
{
    RegionStore* m_regions;  // 0x00
};

struct QueryContext
{
    RegionSet* m_regionSet;       // 0x00
    StackAlloc m_stackAlloc;      // 0x08
    unsigned int m_pad28;         // 0x28
    unsigned int m_pad2C;         // 0x2c
    unsigned int m_pad30;         // 0x30
    unsigned int m_errorState;    // 0x34
    unsigned __int64 m_pad38;     // 0x38
    unsigned __int64 m_pad40;     // 0x40
    unsigned __int64 m_pad48;     // 0x48
    MapperLimits m_mapperLimits;  // 0x50
};

// A block the mapper borrows from the query's scratch area.
struct MappedBlock
{
    void* m_data;  // 0x00
    void* m_end;   // 0x08

};

// The number a mapper takes from the running counter, given back when the mapper goes.
struct MapperIndex
{
    MapperIndex(MapperLimits* counter) : m_limits(counter)
    {
        unsigned int index = m_limits->m_nextIndex++;
        m_index = index;
    }
    ~MapperIndex();

    MapperLimits* m_limits;
    unsigned int m_index;
};

// Maps a dense index onto an element of a mapped array block.
class ArrayMapper
{
public:
    ArrayMapper(StackAlloc* alloc, MapperLimits* limits, unsigned int elementSize)
        : m_alloc(alloc), m_index(limits)
    {
        FUN_142904c20(this, elementSize, 512);
    }
    ~ArrayMapper();

    StackAlloc* m_alloc;         // 0x00
    MappedBlock m_block;         // 0x08
    MapperIndex m_index;         // 0x18
    unsigned int m_elementSize;  // 0x28
    unsigned int m_pad2C;        // 0x2c
    unsigned __int64 m_pad30;    // 0x30
};

// Walks the region tree in depth first order; the two mappers hold the
// region order and the region indices of the current query.
class DepthFirstRegionFinder
{
public:
    DepthFirstRegionFinder(QueryContext* context, unsigned int regionCount);
    ~DepthFirstRegionFinder();

    QueryContext* m_context;                // 0x00
    unsigned int m_count;                   // 0x08
    unsigned int m_pad0C;                   // 0x0c
    ArrayMapper m_regionMap;                // 0x10
    ArrayMapper m_indexMap;                 // 0x48
    unsigned __int64 m_pad80;               // 0x80
    unsigned __int64 m_pad88;               // 0x88
    unsigned __int64 m_pad90;               // 0x90
    void* m_regionBase;                     // 0x98
    void* m_regionEnd;                      // 0xa0
    unsigned int m_regionCapacity;          // 0xa8
    unsigned char m_regionStack[0x1388c];   // 0xac
    unsigned int* m_visitedWords;           // 0x13938
};

DepthFirstRegionFinder::DepthFirstRegionFinder(QueryContext* context, unsigned int regionCount)
    : m_context(context)
    , m_count(regionCount)
    , m_regionMap(&context->m_stackAlloc, &context->m_mapperLimits, 20)
    , m_indexMap(&context->m_stackAlloc, &context->m_mapperLimits, 8)
{
    m_regionBase = NULL;
    m_regionEnd = NULL;
    m_regionCapacity = 0;
    m_visitedWords = NULL;

    RegionStore* regions = m_context->m_regionSet->m_regions;
    RegionSet* regionSet = m_context->m_regionSet;
    int bitsViaRegions = regions->m_regionCount;
    int bitsViaRegionSet = regionSet->m_regions->m_regionCount;
    StackAlloc* allocPtr = &m_context->m_stackAlloc;
    unsigned int* header = (unsigned int*)allocPtr->allocate(((bitsViaRegionSet + 31) >> 5) * sizeof(unsigned int) + 16, NULL);
    *header = (bitsViaRegions + 31) >> 5;
    m_visitedWords = header + 4;
    if (!m_visitedWords)
        m_context->m_errorState = 2;
}

}  // namespace Umbra
}   // namespace f4m_1428a70c0

// @f4 0x1428a71f0
namespace f4m_1428a71f0 {
namespace Umbra {
struct Vector3 {
    float v[3];
};

struct Coordinates {
    int u, v, face;

    Coordinates() {}
    Coordinates(int x, int y, int side) : u(x), v(y), face(side) {}
    Coordinates(const Coordinates& other) : u(other.u), v(other.v), face(other.face) {}

    // src: 0x1428b2880, dominant-axis projection onto a 16x16 cube face.
    static __forceinline Coordinates project(const Vector3& direction)
    {
        const float z = direction.v[2];
        const float y = direction.v[1];
        const float x = direction.v[0];
        const int magnitude[3] = {
            *reinterpret_cast<const int*>(&x) & 0x7fffffff,
            *reinterpret_cast<const int*>(&y) & 0x7fffffff,
            *reinterpret_cast<const int*>(&z) & 0x7fffffff
        };

        int axis;
        if (magnitude[0] >= magnitude[1])
            axis = magnitude[0] >= magnitude[2] ? 0 : 2;
        else
            axis = magnitude[1] < magnitude[2] ? 2 : 1;

        const int next = (1 << axis) & 3;
        if (magnitude[axis] == 0)
            return Coordinates(0, 0, 0);

        Coordinates result;
        const float scale = 8.0f / fabsf(direction.v[axis]);
        const unsigned sign = *reinterpret_cast<const unsigned*>(&direction.v[axis]) >> 31;
        result.face = (axis << 1) | (~sign & 1);
        result.u = int(scale * direction.v[next] + 8.0f);
        result.v = int(scale * direction.v[(1 << next) & 3] + 8.0f);
        return result;
    }
};

struct DepthmapReaderDirectional {
    uint64_t state[3];
    uint32_t flags;
    __declspec(align(8)) Coordinates coords;
    int reserved;
    uint64_t tail;

    DepthmapReaderDirectional(const Vector3& direction);
};

// src: reasoned from the dominant-axis projection onto a 16x16 cube face.
DepthmapReaderDirectional::DepthmapReaderDirectional(const Vector3& direction)
{
    state[0] = 0;
    state[1] = 0;
    state[2] = 0;
    flags = 0;
    coords.u = 0;
    coords.v = 0;
    coords.face = 0;
    reserved = 0;
    tail = 0;

    const Coordinates result = Coordinates::project(direction);
    coords.u = result.u;
    coords.v = result.v;
    coords.face = result.face;
}
}
}   // namespace f4m_1428a71f0

// @f4 0x1428a7370
namespace f4m_1428a7370 {
struct DepthSurface {
    char surfaceState[0x590];
    float* depth;
    float sample(int x, int y) const {
        // Each tile stores four rows of four contiguous depths.
        return depth[((((__int64)y >> 2) * 16 + ((__int64)x >> 2)) * 4
                      + ((__int64)y & 3)) * 4 + ((__int64)x & 3)];
    }
};

struct TileDepths {
    float maximum[16][16];
};

TileDepths FUN_1428a7370(void*, void*, void*, const DepthSurface* surface)
{
    TileDepths result;

    for (int tileRow = 0; tileRow < 16; ++tileRow) {

        const int startY = tileRow * 4;
        for (int tileColumn = 0; tileColumn < 16; ++tileColumn) {
            float maximum = 0.0f;
            for (int y = startY; y < tileRow * 4 + 4; ++y) {
                for (int x = tileColumn * 4; x < tileColumn * 4 + 4; ++x) {
                    float value = surface->sample(x, y);
                    if (value != 1.0f && value > maximum)
                        maximum = value;
                }
            }
            result.maximum[tileRow][tileColumn] = maximum;
        }
    }
    return result;
}
}   // namespace f4m_1428a7370

// @f4 0x1428a76b0
namespace f4m_1428a76b0 {
namespace Umbra
{
class Frustum
{
 public:
    Frustum(float fovY, float aspect, float zNear, float zFar);

    float left;
    float right;
    float top;
    float bottom;
    float zNear;
    float zFar;
    int type;
};

// src: PDB 1.10.155 0x1428a76b0 (Umbra::Frustum::Frustum(float, float, float, float))
Frustum::Frustum(float fovY, float aspect, float zNear_, float zFar_)
    : left(0.0f), right(0.0f), top(0.0f), bottom(0.0f), zNear(0.0f), zFar(0.0f), type(0)
{
    if (zNear_ > 0.0f && zFar_ > zNear_ && fovY > 0.0f && fovY < 3.1415925f && aspect > 0.0f)
    {
        float h = tanf(fovY * 0.5f) * zNear_;
        zNear = zNear_;
        zFar = zFar_;
        top = h;
        bottom = -h;
        right = h * aspect;
        left = -right;
    }
}
}
}   // namespace f4m_1428a76b0

// @f4 0x1428a7790
namespace f4m_1428a7790 {
struct Holder_1428a7790 {
    void* data;
};

// Holds the buffer, filling it with 0xff first when asked.
Holder_1428a7790* FUN_1428a7790(Holder_1428a7790* holder, void* data, size_t size, bool fill)
{
    holder->data = data;
    if (fill) {
        memset(data, 0xFF, size);
    }
    return holder;
}
}   // namespace f4m_1428a7790

// @f4 0x1428a77d0
namespace f4m_1428a77d0 {
void UmbraMatrix4x4SetIdentity(float* m);

namespace Umbra
{
class Vector3
{
 public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }

    float x;
    float y;
    float z;
};

class Vector4
{
 public:
    Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f)
    {
    }

    float x;
    float y;
    float z;
    float w;
};

class Matrix4x4
{
 public:
    Matrix4x4()
    {
        UmbraMatrix4x4SetIdentity(&m[0][0]);
    }

    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = (float*)m;
        const float* s = (const float*)o.m;
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    float m[4][4];
};

enum MatrixFormat
{
    MF_COLUMN_MAJOR = 0,
    MF_ROW_MAJOR = 1
};

class Frustum
{
 public:
    Frustum() : left(0.0f), right(0.0f), top(0.0f), bottom(0.0f), zNear(0.0f), zFar(0.0f), type(0)
    {
    }

    float left;
    float right;
    float top;
    float bottom;
    float zNear;
    float zFar;
    int type;
};

class ImpCameraTransform
{
 public:
    ImpCameraTransform();

 private:
    Matrix4x4 m_cameraToClip;
    Vector4 m_userPlanes[16];
    Vector3 m_position;
    int m_numUserPlanes;
    int m_depthRange;
    Matrix4x4 m_worldToCamera;
    Frustum m_frustum;
    MatrixFormat m_format;
    bool m_dirty;
};

// src: PDB 1.10.155 0x1428a77d0 (Umbra::ImpCameraTransform::ImpCameraTransform)
ImpCameraTransform::ImpCameraTransform()
    : m_numUserPlanes(0), m_depthRange(0), m_format(MF_COLUMN_MAJOR), m_dirty(false)
{
}
}
}   // namespace f4m_1428a77d0

// @f4 0x1428a78d0
namespace f4m_1428a78d0 {
void UmbraMatrix4x4SetIdentity(float* matrix);
void FUN_1428f98f0(float* matrix);

struct Element_1428a78d0
{
    uint64_t first;              
    uint64_t second;             
};

struct Scene_1428a78d0
{
    float matrixA[16];                  
    float matrixB[16];                  
    Element_1428a78d0 elements[22];     
    uint8_t unk1e0[0x2c0];              
    uint64_t field4a0;                  
    uint32_t field4a8;                  
    uint8_t unk4ac[0xc4];               
    uint64_t field570;                  
    uint64_t field578;                  
    uint8_t unk580[0x10];               
    uint64_t field590;                  
    uint8_t field598;                   
    uint32_t field59c;                  
};

Scene_1428a78d0* FUN_1428a78d0(Scene_1428a78d0* scene)
{
    UmbraMatrix4x4SetIdentity(scene->matrixA);
    FUN_1428f98f0(scene->matrixB);

    uint64_t* cursor;
    int count = 21;
    cursor = &scene->elements[0].second;
    for (; count >= 0; --count)
    {
        cursor[-1] = 0;
        cursor[0] = 0;
        cursor += 2;
    }

    scene->field4a0 = 0;
    scene->field4a8 = 0;
    scene->field570 = 0;
    (&scene->field578)[0] = 0;
    scene->field590 = 0;
    scene->field598 = 0;
    scene->field59c = 0;

    return scene;
}
}   // namespace f4m_1428a78d0

// @f4 0x1428a79b0
namespace f4m_1428a79b0 {
extern "C" void FUN_1428a84c0(void* self);
extern "C" void FUN_1428f98f0(float* m);
extern "C" void FUN_14000a800(void* dst, uint32_t a, uint32_t b, const void* src);
extern "C" uint8_t DAT_1428a8850[];

struct Cls_1428a79b0 {
    uint8_t unk00[0x8110];
    uint8_t unk8110[0x590];
};

extern "C" void* FUN_1428a79b0(Cls_1428a79b0* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    FUN_1428a84c0(self);
    uint8_t* rbx = base + 0x8110;
    FUN_1428f98f0(reinterpret_cast<float*>(rbx));
    FUN_1428f98f0(reinterpret_cast<float*>(rbx + 0x40));
    int edx = 0x15;
    uint8_t* rax = rbx + 0x88;
    do {
        --edx;
        *reinterpret_cast<uint64_t*>(rax - 8) = 0;
        *reinterpret_cast<uint64_t*>(rax) = 0;
        rax += 0x10;
    } while (edx >= 0);
    *reinterpret_cast<uint64_t*>(rbx + 0x4a0) = 0;
    *reinterpret_cast<uint32_t*>(rbx + 0x4a8) = 0;
    *reinterpret_cast<uint64_t*>(rbx + 0x570) = 0;
    *reinterpret_cast<uint64_t*>(rbx + 0x578) = 0;
    *reinterpret_cast<uint64_t*>(base + 0x86a0) = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *reinterpret_cast<uint64_t*>(base + 0x86a8) = 0;
    *reinterpret_cast<uint64_t*>(base + 0x86b0) = 0;
    int esi = 7;
    rbx = base + 0x8b78;
    *reinterpret_cast<uint16_t*>(base + 0x86b8) = 0;
    *reinterpret_cast<uint8_t*>(base + 0x86ba) = 0;
    *reinterpret_cast<uint32_t*>(base + 0x86c0) = 0;
    do {
        FUN_1428f98f0(reinterpret_cast<float*>(rbx - 0x4a8));
        FUN_1428f98f0(reinterpret_cast<float*>(rbx - 0x468));
        FUN_14000a800(rbx - 0x428, 0x10, 0x16, DAT_1428a8850);
        --esi;
        *reinterpret_cast<uint64_t*>(rbx - 8) = 0;
        *reinterpret_cast<uint32_t*>(rbx) = 0;
        *reinterpret_cast<uint64_t*>(rbx + 0xc8) = 0;
        *reinterpret_cast<uint64_t*>(rbx + 0xd0) = 0;
        rbx += 0x590;
    } while (esi >= 0);
    return self;
}
}   // namespace f4m_1428a79b0

// @f4 0x1428a7b40
namespace f4m_1428a7b40 {
struct Record_1428a7b40 {
    void* pointer;
    uint32_t a;
    uint32_t b;
};

// Constructs a record in the storage (aligned to 8 bytes) when there is storage.
char* FUN_1428a7b40(char* storage, void* pointer, uint32_t a, uint32_t b)
{
    if (storage) {
        Record_1428a7b40* record = reinterpret_cast<Record_1428a7b40*>((reinterpret_cast<uintptr_t>(storage) + 7) & ~static_cast<uintptr_t>(7));
        if (record) {
            record->pointer = pointer;
            record->a = a;
            record->b = b;
        }
    }
    return storage;
}
}   // namespace f4m_1428a7b40

// @f4 0x1428a7b60
namespace f4m_1428a7b60 {
struct Record_1428a7b60 {
    void* first;
    void* second;
};

// Constructs an empty record in the storage (aligned to 8 bytes) when there is storage.
char* FUN_1428a7b60(char* storage)
{
    if (storage) {
        Record_1428a7b60* record = reinterpret_cast<Record_1428a7b60*>((reinterpret_cast<uintptr_t>(storage) + 7) & ~static_cast<uintptr_t>(7));
        if (record) {
            record->first = 0;
            record->second = 0;
        }
    }
    return storage;
}
}   // namespace f4m_1428a7b60

// @f4 0x1428a7b80
namespace f4m_1428a7b80 {
namespace Umbra
{
// src: registered Umbra query and array mapper symbols. Field names reflect their inferred roles.
struct QueryContext;
class StackAlloc
{
public:
    void deallocate(void* allocation);

private:
    void* stackBase;
    void* stackEnd;
    void* stackTop;
    void* lastAllocation;
    size_t stackSize;
    size_t highWaterMark;
    void* overflowBase;
    void* overflowEnd;
    void* overflowTop;
};

struct MapperSequence
{
    uint32_t activeCount;
    uint32_t nextId;

    uint32_t acquireId()
    {
        return nextId++;
    }
};

// src: inferred base-relative displacement in the serialized tome.
struct RelativeOffset
{
    uint32_t displacement;

    const void* resolve(const void* base) const
    {
        if (displacement == 0)
            return 0;
        return static_cast<const char*>(base) + displacement;
    }
};

struct DataArray
{
    DataArray(const void* base, const RelativeOffset& offset, int count, size_t stride)
        : base(base), offset(offset), count(count), stride(stride)
    {
    }

    const void* get() const
    {
        return offset.resolve(base);
    }

    const void* base;
    RelativeOffset offset;
    int count;
    size_t stride;
};

class ImpTome
{
public:
    // src: inferred serialized header extent. The prefix words are unidentified.
    uint64_t headerWord00;
    uint64_t headerWord08;
    uint64_t headerWord10;
    uint64_t headerWord18;
    uint64_t headerWord20;
    uint64_t headerWord28;
    uint64_t headerWord30;
    uint64_t headerWord38;
    uint64_t headerWord40;
    uint64_t headerWord48;
    uint64_t headerWord50;
    uint64_t headerWord58;
    uint64_t headerWord60;
    uint64_t headerWord68;
    uint64_t headerWord70;
    uint64_t headerWord78;
    uint64_t headerWord80;
    RelativeOffset clusterOffsetTable;
    uint32_t clusterOffsetAlignment;
    int lastClusterIndex;

    int getClusterCount() const
    {
        if (!clusterOffsetTable.displacement)
            return 0;

        const int* offsets = reinterpret_cast<const int*>(
            reinterpret_cast<const char*>(this) + clusterOffsetTable.displacement);
        return offsets[lastClusterIndex];
    }

    DataArray getClusterOffsets() const
    {
        return DataArray(reinterpret_cast<const char*>(this), clusterOffsetTable, lastClusterIndex + 1, sizeof(int));
    }
};

struct QueryState
{
    const ImpTome* tome;
};

struct QueryContext
{
    QueryState* state;
    StackAlloc allocator;
    MapperSequence mapperSequence;

    void* FUN_142903470(size_t bytes, bool clear);
};

// src: inferred owner of the mapper's stack allocation.
// The number a mapper takes from the running counter, given back when the mapper goes.
struct MapperIndex
{
    MapperIndex(MapperSequence* counter) : sequence(counter), id(sequence->acquireId()) {}
    ~MapperIndex();

    MapperSequence* sequence;
    uint32_t id;
};

class MapperAllocation
{
public:
    MapperAllocation(QueryContext* context)
        : allocator(&context->allocator)
    {
    }


protected:
    StackAlloc* allocator;
    const void* data;
    void* cache;
};

class ArrayMapper : private MapperAllocation
{
public:
    ArrayMapper(QueryContext* context, size_t elementSize, size_t capacity)
        : MapperAllocation(context), index(&context->mapperSequence)
    {
        FUN_142904c20(elementSize, capacity);
    }

    ArrayMapper(QueryContext* context, const DataArray& array, size_t capacity)
        : MapperAllocation(context), index(&context->mapperSequence)
    {
        FUN_142904c20(array.stride, capacity);
        // Q14: Preserve the table binding order.
        const int entryCount = array.count;
        const void* entries = array.get();
        count = entryCount;
        data = entries;
    }

    ~ArrayMapper();

private:
    void FUN_142904c20(size_t elementSize, size_t capacity);

    MapperIndex index;
    int cachedCount;
    int elementSize;
    int capacity;
    int count;
};

// src: inferred traversal entries and query state.
struct SegmentTraversalEntry
{
    SegmentTraversalEntry() : cellIndex(-1) {}

    int cellIndex;
    float enterDistance;
    float exitDistance;
};

#pragma pack(push, 4)
struct SegmentBounds
{
    SegmentBounds() : start(0), middle(0), end(0) {}

    uint64_t start;
    uint64_t middle;
    uint64_t end;
};
#pragma pack(pop)

struct SegmentHitList
{
    SegmentHitList() : first(0), last(0), writePosition(0), end(0), count(0) {}

    void* first;
    void* last;
    void* writePosition;
    void* end;
    int count;
};

// src: registered LineSegmentFinder destructor name. The constructor initializes traversal and cluster data.
class LineSegmentFinder
{
public:
    LineSegmentFinder(QueryContext* context);

private:
    QueryContext* context;
    SegmentTraversalEntry traversalStack[256];
    uint32_t cellHistory[256];
    int stackCount;
    int segmentCount;
    int cellCount;
    float minDistance;
    float maxDistance;
    SegmentBounds segmentBounds;
    void* queryResult;
    void* visitedClusters;
    ArrayMapper clusterNodes;
    ArrayMapper clusterLinks;
    SegmentHitList hits;
    ArrayMapper clusterOffsets;
};

// src: reasoned name from the LineSegmentFinder destructor and the traversal initialization.
LineSegmentFinder::LineSegmentFinder(QueryContext* context)
    : context(context), queryResult(0),
      clusterNodes(this->context, 36, 512), clusterLinks(this->context, 8, 512),
      clusterOffsets(this->context, this->context->state->tome->getClusterOffsets(), 512)
{
    visitedClusters = this->context->FUN_142903470(
        static_cast<size_t>((this->context->state->tome->getClusterCount() + 31) >> 5) * sizeof(uint32_t), true);
}
}
}   // namespace f4m_1428a7b80

// @f4 0x1428a7e50
namespace f4m_1428a7e50 {
void UmbraMatrix4x4SetIdentity(float* matrix);  // src: modding community (Buffout 4 PDB)

namespace Umbra {

// Matrix4x4: a 4x4 float matrix.
class Matrix4x4 {
public:
    Matrix4x4();  // src: modding community (Buffout 4 PDB)

private:
    float m[4][4];
};

// Constructs an identity matrix.
Matrix4x4::Matrix4x4()
{
    UmbraMatrix4x4SetIdentity(&m[0][0]);
}

}  // namespace Umbra
}   // namespace f4m_1428a7e50

// @f4 0x1428a7f80
namespace f4m_1428a7f80 {
void FUN_1428a8d70(char* a, char* b);

// Runs FUN_1428a8d70 on the 16-aligned buffers.
char* FUN_1428a7f80(char* first, char* second)
{
    char* b;
    if (!second) {
        b = 0;
    } else {
        b = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(second) + 0xF) & ~static_cast<uintptr_t>(0xF));
    }
    char* a = first ? reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(first) + 0xF) & ~static_cast<uintptr_t>(0xF)) : 0;
    FUN_1428a8d70(a, b);
    return first;
}
}   // namespace f4m_1428a7f80

// @f4 0x1428a7fc0
namespace f4m_1428a7fc0 {
namespace Umbra
{
class ImpOcclusionBuffer;
void FUN_1428a78d0(ImpOcclusionBuffer* imp);

class ImpOcclusionBuffer
{
public:
    ImpOcclusionBuffer()
    {
        FUN_1428a78d0(this);
    }
};

class OcclusionBuffer
{
public:
    OcclusionBuffer();

private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428a7fc0 (Umbra::OcclusionBuffer::OcclusionBuffer)
OcclusionBuffer::OcclusionBuffer()
{
    void* mem = this ? (void*)(((uintptr_t)this + 15) & ~(uintptr_t)15) : 0;
    new (mem) ImpOcclusionBuffer;
}
}
}   // namespace f4m_1428a7fc0
