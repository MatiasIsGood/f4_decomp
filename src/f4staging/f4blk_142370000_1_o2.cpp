// src/f4staging/f4blk_142370000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423714d0
namespace f4m_1423714d0 {
extern "C" double fabs(double);

extern float DAT_142c48d60;
extern const uint64_t DAT_142c5ac20[2];

struct Object_1423714d0 {
    float x;  
    float y;  
};

bool FUN_1423714d0(const Object_1423714d0* a, const Object_1423714d0* b,
                   const Object_1423714d0* c, const Object_1423714d0* d,
                   float* outX, float* outY, float threshold)
{
    float cross = (b->x - a->x) * (d->y - c->y) - (b->y - a->y) * (d->x - c->x);
    float absCross = (float)fabs((double)cross);
    if (threshold > absCross)
        return false;

    float t = ((a->y - c->y) * (d->x - c->x) - (a->x - c->x) * (d->y - c->y)) / cross;
    if (t <= 0.0f || t >= DAT_142c48d60)
        return false;

    *outX = a->x + (b->x - a->x) * t;
    *outY = a->y + (b->y - a->y) * t;
    return true;
}
}   // namespace f4m_1423714d0

// @f4 0x1423715c0
namespace f4m_1423715c0 {
// Scaleform's tessellator: how sharply a path turns at the middle of three vertices. The cosine of the angle between
// the two edges (their lengths are given) is mirrored for a turn to the other side, then centred on zero.
// Function name, in the comment because the target keeps its placeholder: Scaleform::Render::Math2D::TurnRatio
// (instantiated for TessVertex) (src: PDB 1.10.155)

namespace Scaleform { namespace Render {

// src: PDB 1.10.155 (type and member layout)
struct TessVertex
{
    float          x;
    float          y;
    unsigned int   Idx;
    unsigned short Styles[2];
    unsigned short Flags;
    unsigned short Mesh;
};

}}

float FUN_1423715c0(const Scaleform::Render::TessVertex& previous, const Scaleform::Render::TessVertex& corner,
                    const Scaleform::Render::TessVertex& next, float lengthIn, float lengthOut)
{
    float inX = corner.x - previous.x;
    float inY = corner.y - previous.y;
    float outX = next.x - corner.x;
    float outY = next.y - corner.y;
    float ratio = (inX * outX + inY * outY) / (lengthIn * lengthOut * 2);
    if (outX * inY > outY * inX)
        ratio = 1 - ratio;
    return ratio - 0.5f;
}
}   // namespace f4m_1423715c0

// @f4 0x142371a20
namespace f4m_142371a20 {
struct LinearHeap;
extern const void* const DAT_142f004e0[];

struct HeapArray {
    LinearHeap* heap;
    void* data;
    size_t size;
    void Init(LinearHeap* allocator) { heap = allocator; data = 0; size = 0; }
};

struct PagedArray {
    LinearHeap* heap;
    size_t size, pageCount, pageCapacity;
    void** pages;
    void Init(LinearHeap* allocator) {
        heap = allocator; size = 0; pageCount = 0; pageCapacity = 0; pages = 0;
    }
};

struct Tessellator {
    const void* dispatch;
    LinearHeap* workingStorage;
    LinearHeap* meshStorage;
    size_t pathCount;
    unsigned pageSize, vertexLimit;
    HeapArray meshVertices;
    unsigned meshVertexCount;
    PagedArray sourcePaths;
    PagedArray sourceVertices;
    unsigned currentPath;
    PagedArray sortedPaths;
    PagedArray edges;
    HeapArray scanLevels;
    PagedArray chains;
    PagedArray sortedChains;
    PagedArray activeChains;
    PagedArray intersections;
    PagedArray interiorChains;
    PagedArray exteriorChains;
    HeapArray styles;
    float lastY;
    float minX;
    float minY;
    float maxX;
    float maxY;
    PagedArray monotones;
    PagedArray monotoneVertices;
    PagedArray pendingEnds;
    PagedArray baselines;
    PagedArray outputVertices;
    PagedArray outputTriangles;
    PagedArray outputMeshes;
    HeapArray meshIndices;
    PagedArray meshStyles;
    HeapArray styleTable;
    size_t styleMask;
    unsigned styleCount;
    int lastStyle;
    unsigned flags;
    float edgeWidth;
    bool edgeAA;
    float tolerance;
    PagedArray fanEdges;
    PagedArray fanVertices;
    PagedArray outerEdges;
    HeapArray vertexMap;
    PagedArray edgeFans;
    PagedArray starVertices;
    PagedArray innerEdges;
    PagedArray strokerEdges;
    PagedArray edgePairs;
    PagedArray edgeVertices;
    PagedArray joins;
    unsigned joinCount;
    Tessellator* FUN_142371a20(LinearHeap* workHeap, LinearHeap* meshHeap);
};

Tessellator* Tessellator::FUN_142371a20(LinearHeap* workHeap, LinearHeap* meshHeap) {
    dispatch = DAT_142f004e0;
    workingStorage = workHeap;
    meshStorage = meshHeap;
    pathCount = 0;
    pageSize = 65536;
    vertexLimit = 65534;
    meshVertices.Init(meshHeap);
    meshVertexCount = 0;
    sourcePaths.Init(workHeap);
    sourceVertices.Init(workHeap);
    currentPath = 0;
    sortedPaths.Init(workHeap);
    edges.Init(workHeap);
    scanLevels.Init(workHeap);
    chains.Init(workHeap);
    sortedChains.Init(workHeap);
    activeChains.Init(workHeap);
    intersections.Init(workHeap);
    interiorChains.Init(workHeap);
    exteriorChains.Init(workHeap);
    styles.Init(workHeap);
    lastY = -1e30f;
    minX = 1e30f;
    minY = 1e30f;
    maxX = -1e30f;
    maxY = -1e30f;
    monotones.Init(workHeap);
    monotoneVertices.Init(workHeap);
    pendingEnds.Init(workHeap);
    baselines.Init(workHeap);
    outputVertices.Init(meshHeap);
    outputTriangles.Init(meshHeap);
    outputMeshes.Init(meshHeap);
    meshIndices.Init(meshHeap);
    meshStyles.Init(meshHeap);
    styleTable.Init(workHeap);
    styleMask = 0;
    styleCount = 0;
    lastStyle = -1;
    flags = 0;
    edgeWidth = 0.5f;
    edgeAA = true;
    tolerance = 0.01f;
    fanEdges.Init(workHeap);
    fanVertices.Init(workHeap);
    outerEdges.Init(workHeap);
    vertexMap.Init(workHeap);
    edgeFans.Init(workHeap);
    starVertices.Init(workHeap);
    innerEdges.Init(workHeap);
    strokerEdges.Init(workHeap);
    edgePairs.Init(workHeap);
    edgeVertices.Init(workHeap);
    joins.Init(workHeap);
    joinCount = 0;
    return this;
}
}   // namespace f4m_142371a20

// @f4 0x142371f00
namespace f4m_142371f00 {
// Scaleform::Render::ArrayPaged<unsigned int,3,4>::operator[]  // src: PDB 1.10.155
struct LinearHeap;

struct ArrayPagedUInt
{
    LinearHeap* pHeap;           // src: PDB 1.10.155
    unsigned __int64 Size;       // src: PDB 1.10.155
    unsigned __int64 NumPages;   // src: PDB 1.10.155
    unsigned __int64 MaxPages;   // src: PDB 1.10.155
    unsigned int** Pages;        // src: PDB 1.10.155
};

unsigned int* FUN_142371f00(ArrayPagedUInt* self, unsigned __int64 i)
{
    return &self->Pages[i >> 3][i & 7];
}
}   // namespace f4m_142371f00

// @f4 0x142371f20
namespace f4m_142371f20 {
// One 4-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x4];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_142371f20(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_142371f20(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142371f20

// @f4 0x142371f40
namespace f4m_142371f40 {
struct Object
{
    uint8_t unknown000[0x20];
    uint64_t** unknown020;
};

uint64_t* FUN_142371f40(Object* object, uint64_t index)
{
    return &object->unknown020[index >> 4][index & 0xf];
}
}   // namespace f4m_142371f40

// @f4 0x142371f60
namespace f4m_142371f60 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_142371f60(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_142371f60(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142371f60

// @f4 0x142371f80
namespace f4m_142371f80 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_142371f80(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_142371f80(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142371f80

// @f4 0x142371fa0
namespace f4m_142371fa0 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_142371fa0(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_142371fa0(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142371fa0

// @f4 0x142371fc0
namespace f4m_142371fc0 {
extern "C" uint64_t FUN_142371fc0(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
    
    uint64_t array_idx = rdx >> 4;
    uint32_t element_offset = static_cast<uint32_t>(rdx & 0xF);
    
    uint64_t base_val = array[array_idx];
    
    return base_val + (static_cast<uint64_t>(element_offset) * 0x1C);
}
}   // namespace f4m_142371fc0

// @f4 0x142371fe0
namespace f4m_142371fe0 {
struct PagedArray_142371fe0
{
    char pad00[0x20];
    void*** pages;              // 0x20: 16 slots per page
};

// Address of the slot at the index (16 slots per page).
void** FUN_142371fe0(PagedArray_142371fe0* array, uint64_t index)
{
    return &array->pages[index >> 4][index & 15];
}
}   // namespace f4m_142371fe0
