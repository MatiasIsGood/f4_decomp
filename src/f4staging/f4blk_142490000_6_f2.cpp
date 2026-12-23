// src/f4staging/f4blk_142490000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424969c0
namespace f4m_1424969c0 {
struct BSNavmesh;
struct __declspec(align(16)) Direction { float x, y, z, w; };
struct TriangleHandle { BSNavmesh* mesh; unsigned short triangle; };
struct PathPoint { TriangleHandle face; NiPoint3 position; };
struct TriangleEdge {
    TriangleHandle face;
    int edgeIndex;
};
struct NavLocation : TriangleEdge {
    NiPoint3 position;
    NavLocation() {}
    NavLocation(const PathPoint& src) {
        face.mesh = src.face.mesh;
        face.triangle = src.face.triangle;
        edgeIndex = -1;
        position.x = src.position.x;
        position.y = src.position.y;
        position.z = src.position.z;
    }
};
struct NavSegment { const NavLocation& start; const NiPoint3& end; };
struct TraversalContext;
typedef bool (*TraversalFilter)(const NavLocation&, const NavLocation&, int);
extern bool FUN_142494df0(const NavLocation&, const NavLocation&, int);
extern bool FUN_142495ae0(const NavSegment&, TraversalContext&, TraversalFilter, NavLocation&);

void FUN_1424969c0(void*, float scale, TraversalContext& context, const PathPoint& first,
                   const Direction& firstDir, float firstScale, const PathPoint& second,
                   const Direction& secondDir, float secondScale, float& firstLength, float& secondLength) {
    NavLocation start(first), end(second);
    NavLocation front(first), back(second), intersection;
    NavSegment crossing = {front, back.position};
    firstLength = scale * firstScale;
    secondLength = scale * secondScale;
    for (unsigned attempt = 0; attempt < 3; ++attempt) {
        if (firstScale != 0.0f) {
            NiPoint3 goal = {firstDir.x, firstDir.y, firstDir.z};
            float span = firstLength * 0.3333f;
            goal.x *= span;
            goal.y *= span;
            goal.z *= span;
            goal.x += start.position.x;
            goal.y += start.position.y;
            goal.z += start.position.z;
            NavSegment ray = {start, goal};
            if (!FUN_142495ae0(ray, context, FUN_142494df0, front)) {
                float dx = front.position.x - first.position.x;
                float dy = front.position.y - first.position.y;
                float limit = sqrtf(dx * dx + dy * dy) * 3.0f;
                firstLength = firstLength < limit ? firstLength : limit;
            }
        }
        if (secondScale != 0.0f) {
            NiPoint3 goal = {secondDir.x, secondDir.y, secondDir.z};
            float span = secondLength * 0.3333f;
            goal.x *= span;
            goal.y *= span;
            goal.z *= span;
            goal.x += end.position.x;
            goal.y += end.position.y;
            goal.z += end.position.z;
            NavSegment ray = {end, goal};
            if (!FUN_142495ae0(ray, context, FUN_142494df0, back)) {
                float dx = back.position.x - second.position.x;
                float dy = back.position.y - second.position.y;
                float limit = sqrtf(dx * dx + dy * dy) * 3.0f;
                secondLength = secondLength < limit ? secondLength : limit;
            }
        }
        if (FUN_142495ae0(crossing, context, FUN_142494df0, intersection)) return;
        firstLength *= 0.5f;
        secondLength *= 0.5f;
    }
    firstLength = 0.0f;
    secondLength = 0.0f;
}
}   // namespace f4m_1424969c0
