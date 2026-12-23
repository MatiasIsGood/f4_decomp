// src/f4staging/f4blk_142520000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1425244a0
namespace f4m_1425244a0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct NiPoint3_1425244a0
{
    float x;                       
    float y;                       
    float z;                       
};

struct BSPathingLocation_1425244a0
{
    uint8_t unk00[0x2b];           
    uint8_t flags;                 
    uint8_t unk2c[4];              
};

struct ActionReference_1425244a0
{
    uint64_t unk00;                
};

struct VirtualNode_1425244a0 : BSPathingLocation_1425244a0
{
    ActionReference_1425244a0 action;   
};

struct PathNode_1425244a0
{
    uint8_t unk00[0x48];           
};

struct NavMeshInfo_1425244a0
{
    uint32_t unk00;                
    NiPoint3_1425244a0 location;   
};

struct PathData_1425244a0
{
    uint64_t unk00;
    uint32_t flags;
    uint32_t unk0c;
    VirtualNode_1425244a0* nodeBase;
    uint8_t unk18[0x78];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct PathBuilder_1425244a0
{
    uint8_t unk00[0x40];                      
    PathData_1425244a0* path;                 
};

static inline VirtualNode_1425244a0* GetLocations_1425244a0(PathData_1425244a0* path)
{
    if ((path->flags & 0x80000000u) != 0)
        return reinterpret_cast<VirtualNode_1425244a0*>(reinterpret_cast<uintptr_t>(path) + 0x10);
    return path->nodeBase;
}

BSPathingLocation_1425244a0* FUN_142488de0(BSPathingLocation_1425244a0* dest, const BSPathingLocation_1425244a0* src);
NavMeshInfo_1425244a0* FUN_142489760(const BSPathingLocation_1425244a0* location);
void FUN_1424892e0(BSPathingLocation_1425244a0* location, const NiPoint3_1425244a0* position);
void FUN_1424891c0(BSPathingLocation_1425244a0* location);
uint32_t FUN_1407990d0(BSTArrayHeapAllocator* nodes,const BSPathingLocation_1425244a0* location, const NiPoint3_1425244a0* position);
bool FUN_1424fba00(const VirtualNode_1425244a0* node);
void FUN_1424cb020(PathNode_1425244a0* node, const ActionReference_1425244a0* action);

bool FUN_1425244a0(PathBuilder_1425244a0* builder, uint32_t start, uint32_t end)
{
    BSPathingLocation_1425244a0 location;
    BSPathingLocation_1425244a0 nodeLocation;

    for (uint32_t index = start; index <= end; ++index)
    {
        VirtualNode_1425244a0* locations = GetLocations_1425244a0(builder->path);
        FUN_142488de0(&location, &locations[index]);

        locations = GetLocations_1425244a0(builder->path);
        if ((locations[index].flags & 2) == 0)
        {
            NavMeshInfo_1425244a0* info = FUN_142489760(&location);
            FUN_1424892e0(&location, &info->location);
        }

        NiPoint3_1425244a0 offset;
        offset.x = DAT_145c08da0;
        offset.y = DAT_145c08da4;
        offset.z = DAT_145c08da8;

        PathData_1425244a0* path = builder->path;
        BSPathingLocation_1425244a0* added = FUN_142488de0(&nodeLocation, &location);
        FUN_1407990d0(&path->allocator, added, &offset);
        FUN_1424891c0(&location);
    }

    VirtualNode_1425244a0* endNode = &GetLocations_1425244a0(builder->path)[end];
    if (FUN_1424fba00(endNode))
    {
        PathData_1425244a0* path = builder->path;
        VirtualNode_1425244a0* locations = GetLocations_1425244a0(path);
        PathNode_1425244a0* lastNode;
        if (path->base.size == 0)
            lastNode = 0;
        else
            lastNode = &static_cast<PathNode_1425244a0*>(path->allocator.data)[path->base.size - 1];
        FUN_1424cb020(lastNode, &locations[end].action);
    }
    return true;
}
}   // namespace f4m_1425244a0

// @f4 0x142524650
namespace f4m_142524650 {
struct PathingLocation {
    float position[3];
    void* cell;
    void* world;
    void* navmesh;
    uint16_t triangle;
    uint8_t flags, status;
    bool IsStartNode() const { return (status & 2) != 0; }
};
struct PathPoint {
    PathingLocation location;
    uint64_t links;
};
struct PointList {
    void* state;
    uint32_t capacity;
    union {
        PathPoint* heap;
        PathPoint inlinePoints[2];
    } storage;
    uint32_t size;
    uint32_t pathFlags;
    int splitIndex;

    PathingLocation& At(uint32_t index) {
        return (capacity & 0x80000000u ? storage.inlinePoints : storage.heap)[index].location;
    }
};
struct PathingRequest {
    char settings[0xdc];
    uint8_t traversalFlags;
};
struct PathingLog;
struct SearchNodes;
struct SearchContext;
struct NavmeshManager;
struct FindTriangleForLocationTraversableFilter {
    void* methods;
    float minimum, maximum;
    uint8_t flags;
};
struct StartNodeSearch {
    char state[0x38];
    PathingRequest* request;
    PointList* path;
    void* searchData;
    bool skipPrevious;
    PathingLog* Log() const;
};

void FUN_142488da0(PathingLocation*);
void FUN_1424891c0(PathingLocation*);
PathingLocation* FUN_142488de0(PathingLocation*, const PathingLocation*);
bool FUN_142525910(StartNodeSearch*, PathingLocation&, PathingLocation&, PathingLocation&);
void FUN_142527f60(SearchNodes*, PathingLocation*);
void FUN_14248c5c0(FindTriangleForLocationTraversableFilter*, uint8_t, float, float);
bool FUN_142489ab0(PathingLocation*, FindTriangleForLocationTraversableFilter&);
bool FUN_142489a60(PathingLocation*);
bool FUN_14248b070(PathingLocation*, uint8_t);
PathingLog* FUN_1424c2a60(const PathingRequest*);
PathingLog* FUN_1424c3d40();
void FUN_1425204b0(PathingLog*, const char*, ...);
void FUN_1425204f0(PathingLog*, const char*, ...);
extern NavmeshManager* DAT_1458ceb18;
int FUN_14248cb90(NavmeshManager*, PathingLocation&, uint8_t, int, SearchContext*);
int FUN_142524c70(StartNodeSearch*, PathingLocation&, SearchNodes*, bool, SearchContext*);
inline PathingLog* StartNodeSearch::Log() const {
    return request ? FUN_1424c2a60(request) : FUN_1424c3d40();
}
inline void AppendLocation(SearchNodes* nodes, const PathingLocation& location) {
    PathingLocation copy;
    FUN_142527f60(nodes, FUN_142488de0(&copy, &location));
}

// src: reasoned from the search diagnostics and the traversal filter used for the start location.
int FindStartTriangle(StartNodeSearch& search, int index, SearchNodes* nodes, SearchContext* context) {
    PathingLocation& point = search.path->At(index);
    if (index != 0 && !search.skipPrevious) {
        PathingLocation& previous = search.path->At(index - 1);
        if (index > search.path->splitIndex) {
            if (!previous.IsStartNode())
                goto checkCurrent;
        } else if (point.IsStartNode()) {
            goto checkCurrent;
        }
        PathingLocation start;
        FUN_142488da0(&start);
        if (FUN_142525910(&search, previous, point, start)) {
            AppendLocation(nodes, start);
            FUN_1424891c0(&start);
            return 1;
        }
        FUN_1424891c0(&start);
    }
checkCurrent:
    if (point.IsStartNode()) {
        FindTriangleForLocationTraversableFilter filter;
        FUN_14248c5c0(&filter, search.request->traversalFlags, 0.0f, 64.0f);
        if (FUN_142489ab0(&point, filter)) {
            if (!FUN_142489a60(&point) || !FUN_14248b070(&point, search.request->traversalFlags)) {
                FUN_1425204b0(search.Log(), "Start node isn't on the navmesh");
                switch (FUN_14248cb90(DAT_1458ceb18, point, search.request->traversalFlags, 10, context)) {
                case 1: break;
                case 2: return FUN_142524c70(&search, point, nodes, true, context);
                default: return 2;
                }
            }
            AppendLocation(nodes, point);
            return 1;
        }
    } else {
        FUN_1425204f0(search.Log(), "Could not find a valid start triangle for the search");
    }
    return 2;
}
}   // namespace f4m_142524650
