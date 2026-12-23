// src/f4staging/f4blk_1428b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x1428b5090
namespace f4m_1428b5090 {
namespace Umbra
{
struct ImpTome;
struct ImpTomeCollection;
struct LineSegmentQuery;

// src: QueryContext constructor signature and the required scene data.
struct QueryState
{
    const ImpTome* tome;
};

// src: StackAlloc allocation and deallocation symbols.
class StackAlloc
{
public:
    void* allocate(size_t size, const char* description);
    void deallocate(void* block);

private:
    // src: Inferred stack allocator state layout.
    void* buffer;
    void* cursor;
    void* limit;
    void* fallbackAllocator;
    unsigned allocationCount;
    unsigned highWaterMark;
};

// src: QueryContext constructor symbol and query state, allocator, and result accesses.
class QueryContext
{
public:
    QueryContext(QueryState* state, unsigned flags);
    ~QueryContext();

    QueryState* state;
    StackAlloc allocator;
    unsigned flags;
    unsigned error;

private:
    // src: Inferred query context layout for scene data and traversal state.
    const ImpTome* tome;
    const ImpTomeCollection* collection;
    void* mappedTile;
    void* mappedCluster;
    void* debugRenderer;
    void* tileMapper;
    void* tagManager;
};

void FUN_142902c00(QueryContext*);
inline QueryContext::~QueryContext()
{
    FUN_142902c00(this);
}

// src: LineSegmentFinder destructor symbol and constructor call.
class LineSegmentFinder_FUN_1428a7b80;
typedef LineSegmentFinder_FUN_1428a7b80 LineSegmentFinder;

void FUN_1428a5b10(LineSegmentFinder* finder);

class LineSegmentFinder_FUN_1428a7b80
{
public:
    explicit LineSegmentFinder_FUN_1428a7b80(QueryContext* context);
    ~LineSegmentFinder_FUN_1428a7b80() { FUN_1428a5b10(this); }

    static const size_t AllocationSize = 0x11b0;
};

void FUN_14290c450(LineSegmentFinder*, LineSegmentQuery*, unsigned);
}

using namespace Umbra;

// src: Reasoned names for the query inputs and error codes.
enum QueryError
{
    QuerySuccess = 0,
    QueryOutOfMemory = 2,
    QueryInvalidArgument = 3,
    QueryNoSceneData = 6
};

// src: The entry point validates a batch and runs a line segment finder.
QueryError FUN_1428b5090(void* queryStorage, LineSegmentQuery* queries, unsigned count)
{
    if (!queries || !count)
        return QueryInvalidArgument;

    uintptr_t alignedStorage;
    if (!queryStorage)
        alignedStorage = 0;
    else
        alignedStorage = (reinterpret_cast<uintptr_t>(queryStorage) + 7) & ~uintptr_t(7);

    QueryContext context(reinterpret_cast<QueryState*>(alignedStorage), 0);
    if (!context.state->tome)
        return QueryNoSceneData;

    void* storage = context.allocator.allocate(LineSegmentFinder::AllocationSize, 0);
    LineSegmentFinder* finder = new (storage) LineSegmentFinder(&context);
    if (!finder)
        return QueryOutOfMemory;

    FUN_14290c450(finder, queries, count);
    finder->~LineSegmentFinder();
    context.allocator.deallocate(finder);
    return static_cast<QueryError>(context.error);
}
}   // namespace f4m_1428b5090

// @f4 0x1428b5190
namespace f4m_1428b5190 {
// Umbra region query: keeps the spheres that a path search accepts.
// Field names are inferred from their uses.
namespace Umbra
{
class Tome;

struct QueryState
{
    const Tome* tome;
};

class StackAlloc
{
public:
    void* allocate(size_t size, const char* name);
    void deallocate(void* ptr);

    StackAlloc* parent;    // 00
    void* start;           // 08
    void* end;             // 10
    void* current;         // 18
    size_t capacity;       // 20
};

struct QueryContext;
void FUN_142902c00(QueryContext* context);

struct QueryContext
{
    QueryContext(QueryState* state, unsigned flags);
    ~QueryContext() { FUN_142902c00(this); }

    QueryState* state;     // 00
    StackAlloc allocator;  // 08
    int iUnknown30;        // meaning unknown
    int error;             // 34
    unsigned flags;        // 38
    void* savedTagManager; // 40
    int savedTag;          // 48
    int tag;               // 4C
    int nextTag;           // 50
    unsigned savedFPState; // 54
    uint64_t uiUnknown58;  // meaning unknown
    void* uiUnknown60;     // meaning unknown
    int* statistics;       // 68
};

struct Vector3
{
    float x;
    float y;
    float z;
};

struct Sphere
{
    Vector3 center;        // 00
    float radius;          // 0C
};

template <class T> inline const T& min2(const T& a, const T& b)
{
    return a <= b ? a : b;
}

struct ImpIndexList
{
    int* list;             // 00
    int capacity;          // 08
    int size;              // 0C

    bool pushBack(int value)
    {
        bool fits = size < capacity;
        if (fits)
            list[size] = value;
        size++;
        return fits;
    }
};

class IndexList
{
public:
    int getSize() const
    {
        const ImpIndexList* imp = reinterpret_cast<const ImpIndexList*>((reinterpret_cast<uintptr_t>(this) + 7) & ~uintptr_t(7));
        return min2(imp->size, imp->capacity);
    }
};

class ArrayMapper
{
public:
    ~ArrayMapper();

    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
};

// Path search state built from the query context.
struct _FUN_1428a70c0
{
    _FUN_1428a70c0(QueryContext* context, void* reserved);
    ~_FUN_1428a70c0()
    {
        if (buffer)
            context->allocator.deallocate(reinterpret_cast<char*>(buffer) - 16);
    }

    QueryContext* context;          // 00
    uint64_t uiUnknown08;           // meaning unknown
    ArrayMapper first;              // 10
    ArrayMapper second;             // 48
    uint8_t storage[0x138b8];       // 80, meaning unknown
    int* buffer;                    // 13938
};
}

using namespace Umbra;

int* FUN_1428aeb10(const IndexList* list);
int* FUN_1428aa670(QueryContext* context, int cellCount, const void* params);
int FUN_142903a50(QueryContext* context, const Vector3& point);
bool FUN_14290bde0(_FUN_1428a70c0* finder, void* reserved, int* path, int cell, const Vector3& point,
                   float radius, void* output);

int FUN_1428b5190(void* query, ImpIndexList* result, const void* reserved, const Sphere* spheres,
                  int sphereCount, const void* params, const IndexList* indices)
{
    QueryContext context(!query ? 0 : reinterpret_cast<QueryState*>((reinterpret_cast<uintptr_t>(query) + 7) & ~uintptr_t(7)), 0);
    if (!context.state->tome)
        return 6;

    result->size = 0;
    int* path = FUN_1428aa670(&context, *reinterpret_cast<const int*>(reinterpret_cast<const char*>(context.state->tome) + 0x7c), params);
    _FUN_1428a70c0* finder = new (context.allocator.allocate(sizeof(_FUN_1428a70c0), 0)) _FUN_1428a70c0(&context, 0);

    if (!path || !finder)
    {
        context.error = 2;
    }
    else if (!context.error)
    {
        int count;
        if (indices)
            count = indices->getSize();
        else
            count = sphereCount;
        for (int i = 0; i < count; i++)
        {
            int index = i;
            if (indices)
            {
                index = FUN_1428aeb10(indices)[i];
                if (index < 0 || index >= sphereCount)
                {
                    context.error = 3;
                    break;
                }
            }
            const Sphere& sphere = spheres[index];
            int cell = FUN_142903a50(&context, sphere.center);
            if (cell == -1 || FUN_14290bde0(finder, 0, path, cell, sphere.center, sphere.radius, 0))
            {
                result->pushBack(index);
            }
        }
        context.error = result->size > result->capacity ? 2 : context.error;
    }

    if (finder)
    {
        finder->~_FUN_1428a70c0();
        context.allocator.deallocate(finder);
    }
    if (path)
        context.allocator.deallocate(reinterpret_cast<char*>(path) - 16);
    return context.error;
}
}   // namespace f4m_1428b5190

// @f4 0x1428b5800
namespace f4m_1428b5800 {
typedef int32_t S32;
typedef uint32_t U32;
typedef intptr_t IntPtr;

namespace Umbra { struct QueryContext; }
void FUN_142902c00(Umbra::QueryContext* context);
namespace Umbra {

struct QueryState {};

class Vector3 {
public:
    float x, y, z;
};

class StackAlloc {
public:
    void* allocate(size_t size, const char* info);
    void deallocate(void* ptr);
    uint8_t pad0[0x2c];
};

struct QueryContext {
public:
    QueryContext(QueryState* state, U32 flags);
    ~QueryContext() { FUN_142902c00(this); }
    void** m_imp;        // +0x00
    StackAlloc m_alloc;  // +0x08
    S32 m_error;         // +0x34
    uint8_t pad1[0x38];  // +0x38 .. +0x70
};

class ImpPath {
public:
    uint8_t pad0[0xc];
    S32 m_status;        // +0x0c
};

class Path : public ImpPath {
public:
};

class TraversalStorage {
public:
    TraversalStorage(QueryContext& ctx);
    uint8_t pad0[0x20];
};

class PathFinder : public TraversalStorage {
public:
    uint32_t m_init;
    ~PathFinder();
    void FUN_14290d1a0(ImpPath& path, const Vector3& from, const Vector3& to, float maxDist);
};

}

// src: PC_PDB_2019 0x1428b5800
S32 FUN_1428b5800(void* ext, U32 flags, Umbra::Path* path, const Umbra::Vector3* from, const Umbra::Vector3* to, float maxDist)
{
    Umbra::QueryState* state;
    if (!ext)
        state = (Umbra::QueryState*)0;
    else
        state = (Umbra::QueryState*)(((IntPtr)ext + 7) & ~(IntPtr)7);
    Umbra::QueryContext ctx(state, flags);
    if (!*ctx.m_imp)
        return 6;
    Umbra::Path* p;
    if (!path)
        p = (Umbra::Path*)0;
    else
        p = (Umbra::Path*)(((IntPtr)path + 7) & ~(IntPtr)7);
    p->m_status = 0;
    Umbra::PathFinder* pf = (Umbra::PathFinder*)new (ctx.m_alloc.allocate(0x5ed8, 0)) Umbra::TraversalStorage(ctx);
    if (!pf)
        return 2;
    if (ctx.m_error == 0)
        pf->FUN_14290d1a0(*p, *from, *to, maxDist);
    pf->~PathFinder();
    ctx.m_alloc.deallocate(pf);
    return ctx.m_error;
}
}   // namespace f4m_1428b5800
