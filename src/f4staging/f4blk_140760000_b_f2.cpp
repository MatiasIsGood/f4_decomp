// src/f4staging/f4blk_140760000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x14076b340
namespace f4m_14076b340 {
struct Point {
    float x, y, z;
    float distance(const Point& other) const {
        float dx = x-other.x, dy = y-other.y, dz = z-other.z;
        return sqrtf((dy*dy+dx*dx)+dz*dz);
    }
};
struct MeshInfo;
struct PathLocation {
    Point position; MeshInfo* mesh; void* world; void* cell; unsigned short triangle, flags;
};
struct Door { char referenceData[0xd0]; Point position; };
struct NavLink;
struct ObjectHandle { unsigned value; };
struct AttachedData { virtual ~AttachedData(); volatile long references; };
struct DoorStep { Door* door; void* cell; void* context; };
template<class T> struct ScrapArray {
    void* heap; T* data; unsigned capacity, flags, count;
};
struct Route { ScrapArray<void*> steps; ScrapArray<NavLink*> links; };
struct DoorResults {
    void* visited; unsigned visitedCapacity, visitedFlags, visitedCount;
    DoorStep* doors; unsigned capacity, flags, count; void* lastLocation[3]; bool partial;
};
struct TeleportDoorSearch {
    char traversal[0x158]; void* origin[3]; PathLocation destination;
    unsigned char useTarget; void* target[2]; unsigned flags; float cost;
    void* context; unsigned mode;
};
struct BSNavmeshInfoSearch {
    char traversal[0x210]; void* start; Point end;
    void* endMesh; void* filter; unsigned mode; unsigned char flags[4];
};
struct RouteManager;
extern unsigned DAT_1438cce04;
bool FUN_142489a90(const PathLocation*);
void FUN_14248c370(Route*);
void FUN_1405157d0(ScrapArray<NavLink*>*);
void FUN_141b114b0(ScrapArray<void*>*);
void FUN_141b10fc0(unsigned*);
bool FUN_142493f30(RouteManager*, unsigned, const Point*, MeshInfo*, const Point*, MeshInfo*, Route*, unsigned);
float FUN_14248d0a0(RouteManager*, const PathLocation*, const PathLocation*, const Route*);
ObjectHandle* FUN_1407789b0(NavLink*, ObjectHandle*);
void FUN_14077c8a0(TeleportDoorSearch*);
void FUN_14077c8e0(TeleportDoorSearch*);
void FUN_14077ff40(DoorResults*);
void FUN_140780030(DoorResults*);
bool FUN_14077c920(TeleportDoorSearch*, const PathLocation*, const PathLocation*, DoorResults*, unsigned, float, void*, unsigned);
ObjectHandle* FUN_140411410(Door*, ObjectHandle*);
void FUN_1424fba90(BSNavmeshInfoSearch*);
void FUN_1424fbae0(BSNavmeshInfoSearch*);
void FUN_14076c070(RouteManager*, Door*, AttachedData**);
void FUN_142488fd0(PathLocation*, const Point*, AttachedData**);
void FUN_1424891c0(PathLocation*);
bool FUN_1424fc480(BSNavmeshInfoSearch*, unsigned, const Point*, MeshInfo*, const Point*, MeshInfo*, Route*, unsigned, bool);
const Point* FUN_14047fc40(Door*);
void* FUN_14047fc20(Door*);
const Point* FUN_1400dff90(void*);

static inline void clearRoute(Route& route) {
    FUN_1405157d0(&route.links);
    if (route.steps.data) {
        FUN_141b114b0(&route.steps);
        route.steps.count = 0;
    }
    FUN_141b10fc0(&route.steps.count);
}

// Finds the next door on a route and optionally measures the distance to the destination.
bool FUN_14076b340(RouteManager* manager, const PathLocation* start, const PathLocation* end, void* context,
                   ObjectHandle* outHandle, unsigned mode, float* distance) {
    outHandle->value = DAT_1438cce04;
    bool found = false, searchDoors = true;
    if (FUN_142489a90(start) && FUN_142489a90(end)) {
        Route route;
        FUN_14248c370(&route);
        MeshInfo* goalMesh = end->mesh;
        MeshInfo* startMesh = start->mesh;
        if (FUN_142493f30(manager, 0, &start->position, startMesh, &end->position, goalMesh, &route, mode)) {
            searchDoors = false;
            if (distance) *distance = FUN_14248d0a0(manager, start, end, &route);
            if (route.links.count) {
                for (unsigned i = 0; i < route.links.count; ++i) {
                    if (route.links.data[i]) {
                        ObjectHandle handle;
                        *outHandle = *FUN_1407789b0(route.links.data[i], &handle);
                        found = true;
                    }
                }
            }
        }
        clearRoute(route);
    }
    if (searchDoors) {
        TeleportDoorSearch finder;
        FUN_14077c8a0(&finder);
        DoorResults result;
        FUN_14077ff40(&result);
        if (FUN_14077c920(&finder, start, end, &result, 0, 0.0f, context, mode)) {
            if (result.count) {
                Door* first = result.doors[0].door;
                ObjectHandle handle;
                *outHandle = *FUN_140411410(first, &handle);
                found = true;
                if (distance) {
                    Point position = start->position;
                    float total = 0;
                    unsigned index = 0;
                    BSNavmeshInfoSearch search;
                    FUN_1424fba90(&search);
                    Route route;
                    FUN_14248c370(&route);
                    AttachedData* attached = 0;
                    FUN_14076c070(manager, first, &attached);
                    PathLocation atDoor;
                    FUN_142488fd0(&atDoor, &first->position, &attached);
                    AttachedData* held = attached;
                    if (held && !_InterlockedDecrement(&held->references))
                        delete held;
                    if (FUN_142489a90(&atDoor) &&
                       FUN_1424fc480(&search, 0, &start->position, start->mesh, &atDoor.position, atDoor.mesh, &route, mode, false)) {
                        total = FUN_14248d0a0(manager, start, &atDoor, &route);
                        position = *FUN_14047fc40(first);
                        index = 1;
                    }
                    for (; index < result.count; ++index) {
                        Door* door = result.doors[index].door;
                        total += door->position.distance(position);
                        position = *FUN_1400dff90(FUN_14047fc20(door));
                    }
                    *distance = end->position.distance(position)+total;
                    FUN_1424891c0(&atDoor);
                    clearRoute(route);
                    FUN_1424fbae0(&search);
                }
            } else if (distance) *distance = start->position.distance(end->position);
        }
        FUN_140780030(&result);
        FUN_14077c8e0(&finder);
    }
    return found;
}
}   // namespace f4m_14076b340
