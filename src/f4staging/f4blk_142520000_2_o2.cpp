// src/f4staging/f4blk_142520000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142522140
namespace f4m_142522140 {

struct PathingLocation {
    float position[3];
    void* cell;
    void* world;
    void* navmesh;
    uint16_t triangle;
    uint8_t flags, status;
};
struct NavmeshInfo { uint32_t id; };
struct PathingLog;
struct PathingRequest {
    uint8_t requestState[0x58];
    PathingLocation goal;
};
struct PathPointList;
PathingLocation* FUN_142488de0(PathingLocation*, const PathingLocation*);
uint32_t FUN_140288d40(PathPointList*, PathingLocation*);
PathingLog* FUN_1424c2a60(const PathingRequest*);
PathingLog* FUN_1424c3d40();
void FUN_142520480(PathingLog*, const char*, ...);
void FUN_1425204b0(PathingLog*, const char*, ...);
void FUN_1425204f0(PathingLog*, const char*, ...);
extern bool DAT_1438a6c38, DAT_146594938;

struct PathPointList {
    uint32_t capacity;
    union {
        void* heap;
        uint8_t localPoints[2][0x38];
    } storage;
    uint32_t size;
    void Append(const PathingLocation& source) {
        PathingLocation copy;
        FUN_140288d40(this, FUN_142488de0(&copy, &source));
    }
};
struct PathingResult {
    void* state;
    PathPointList points;
};
struct NavmeshInfoSearch {
    void* state;
    PathingLocation start;
    PathingRequest* request;
    PathingResult* result;
    PathingLog* Log() const {
        return request ? FUN_1424c2a60(request) : FUN_1424c3d40();
    }
    bool FindPath(const NavmeshInfo* startMesh, const NavmeshInfo* goalMesh);
};
bool FUN_142521d00(NavmeshInfoSearch*, const NavmeshInfo*, const NavmeshInfo*);

// src: the NavmeshInfo Search diagnostics and the direct path for two locations on one mesh.
bool NavmeshInfoSearch::FindPath(const NavmeshInfo* startMesh, const NavmeshInfo* goalMesh)
{
    if (startMesh && goalMesh) {
        if (startMesh == goalMesh) {
            const uint32_t startID = startMesh->id;
            FUN_142520480(Log(), "Start and Goal are on the same Navmesh: 0x%08x", startID);
            result->points.Append(start);
            result->points.Append(request->goal);
            return true;
        }
        FUN_142520480(Log(), "Start and Goal are on different Navmeshes");
        if (FUN_142521d00(this, startMesh, goalMesh)) {
            const uint32_t count = result->points.size;
            FUN_142520480(Log(), "NavmeshInfo Search Succeeded and returned %u virtual navmesh infos", count);
            return true;
        }
        FUN_1425204f0(Log(), "NavmeshInfo Search Failed");
        return false;
    }
    if (DAT_1438a6c38 || DAT_146594938) {
        if (!startMesh) {
            if (!goalMesh)
                FUN_1425204b0(Log(), "Neither Start or Goal Locations are on the navmesh");
            else
                FUN_1425204b0(Log(), "Start Location is not on the navmesh");
        } else {
            FUN_1425204b0(Log(), "Goal Location is not on the navmesh");
        }
    }
    return false;
}
}   // namespace f4m_142522140
