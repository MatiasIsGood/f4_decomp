// src/f4staging/f4blk_140760000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "BSTArray.h"
#include <new>

// @f4 0x14076acd0
namespace f4m_14076acd0 {
struct PathSearch;
struct PathActor;
struct PathFilter;

struct Point3
{
    float x, y, z;
};

struct PathArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct PathResult
{
    PathArray nodes;
    PathArray segments;
    Point3 start;
    Point3 end;
    bool complete;
};

void FUN_14077ff40(PathResult* result);
void FUN_140780030(PathResult* result);
float FUN_140780160(const PathResult* result);
bool FUN_14076ab60(PathSearch* search, PathActor* actor, const Point3* destination,
                   PathResult* result, uint32_t options, float range,
                   const PathFilter* filter, uint32_t searchFlags);

float FUN_14076acd0(PathSearch* search, PathActor* actor, const Point3* destination,
                   float range, const PathFilter* filter, uint32_t searchFlags)
{
    PathResult path;
    FUN_14077ff40(&path);
    const bool found = FUN_14076ab60(search, actor, destination, &path, 0, range,
                                     filter, searchFlags);
    const float length = found ? FUN_140780160(&path) : FLT_MAX;
    FUN_140780030(&path);
    return length;
}
}   // namespace f4m_14076acd0

// @f4 0x14076ad80
namespace f4m_14076ad80 {
// A point (three floats).
struct AD80Point {
    float x;   // 00
    float y;   // 04
    float z;   // 08
};

// A recorded step (24 bytes): whether it has a start, the start and the end.
struct AD80Step {
    bool hasStart;     // 00
    void* start;       // 08
    void* end;         // 10
};

// The step list: the steps, then the two points of the request.
struct AD80StepList {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase steps;                // 10
    char unk14[0x1C];                  // 14
    AD80Point from;                    // 30
    AD80Point to;                      // 3C
};

void** FUN_142489a50(const AD80Point* point);   // the shape held at a point
void* FUN_140776450(void* shape);               // the shape's start
void* FUN_140776490(void* shape);               // the shape's end

// src: reasoned name (records a step between two points; the real name is not known yet).
// Fails without a list or a shape at the end point; otherwise appends the shape's start and end as a step and stores
// both points.
bool FUN_14076ad80(void* unused, const AD80Point* from, const AD80Point* to, AD80StepList* list)
{
    if (!list || !*FUN_142489a50(to)) {
        return false;
    }
    void* shape = *FUN_142489a50(to);
    void* start = FUN_140776450(shape);
    void* end = FUN_140776490(shape);
    AD80Step step;
    step.hasStart = FUN_140776450(shape) != NULL;
    step.start = start;
    step.end = end;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
    const uint32_t index = list->steps.AddUninitialized(functor, list->allocator.capacity, sizeof(AD80Step));
    if (index != static_cast<uint32_t>(-1)) {
        new (&static_cast<AD80Step*>(list->allocator.data)[index]) AD80Step(step);
    }
    list->from = *from;
    list->to = *to;
    return true;
}
}   // namespace f4m_14076ad80
