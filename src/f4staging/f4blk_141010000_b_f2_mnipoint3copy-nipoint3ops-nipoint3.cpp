// src/f4staging/f4blk_141010000_b_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x14101b510
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14101b510 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
struct TraversalFlags;
struct Coverage
{
    TraversalFlags flag() const;
    unsigned value;
    Coverage(bool v) : value(v) {}
};
struct TraversalFlags
{
    enum
    {
        ParentFlags = 3,
        Covered = 4
    };
    signed char bits;
    TraversalFlags(signed char b) : bits(b) {}
    operator signed char() const { return bits; }
    TraversalFlags operator|(TraversalFlags v) const { return TraversalFlags(bits | v.bits); }
};

inline TraversalFlags Coverage::flag() const
{
    if (!static_cast<unsigned char>(value))
        return 0;
    return TraversalFlags::Covered;
}
struct PathTriangle
{
    struct NavMeshInfo* mesh;
    unsigned short triangle;
    PathTriangle() {}
    PathTriangle& operator=(const PathTriangle& p)
    {
        mesh = p.mesh;
        triangle = p.triangle;
        return *this;
    }
    PathTriangle(const PathTriangle& p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct CombatNavmeshSearchNode
{
    PathTriangle surface;
    NiPoint3 position;
    unsigned positionState;
    float distance;
    unsigned short edge;
    unsigned char depth;
    signed char flags;
    bool hasTraversalFlag() const { return ((static_cast<unsigned>(flags) >> 2) & 1) != 0; }
    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& p)
        : surface(p.surface), position(p.position), distance(p.distance), edge(p.edge), depth(p.depth),
          flags(p.flags)
    {
    }
};
struct BSFastNavmeshEdgeHandle
{
    PathTriangle surface;
    unsigned edge;
};
struct SearchNode
{
    float cost, heuristic;
    CombatNavmeshSearchNode location;
    BSFastNavmeshEdgeHandle entry;
    unsigned long long key;
    SearchNode* parent;
    SearchNode** previous;
    SearchNode* next;
    SearchNode(const CombatNavmeshSearchNode& value)
        : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0), next(0)
    {
    }
};
struct CombatPathingSearchArea;
extern bool FUN_14086c350(const CombatPathingSearchArea*, const NiPoint3&, float);
struct SearchSettings
{
    char parameters[0xc0];
    float radius;
    char filters[0x94];
    CombatPathingSearchArea* cover;
    Coverage coverageAt(const NiPoint3& point) const
    {
        if (cover && FUN_14086c350(cover, point, radius))
            return Coverage(true);
        return Coverage(false);
    }
};
struct InitialCost
{
    float cost, heuristic;
};
struct PathState
{
    char searchState[0x118];
    InitialCost* initial;
};
struct CombatCoverEdgeLocation
{
    unsigned fields[2];
};
struct CombatCoverSearch
{
    char policyState[0x18];
    float nearDistance, farDistance;
    char pathState[0x2c];
    NiPoint3 center;
    char coverState[0x60];
    CombatCoverEdgeLocation* entries;
    float rangeError(const NiPoint3& candidatePoint) const
    {
        float cost;
        NiPoint3 diff = candidatePoint - center;
        float d = diff.y * diff.y + diff.x * diff.x + diff.z * diff.z;
        if (d < nearDistance * nearDistance)
            cost = nearDistance - sqrtf(d);
        else if (d > farDistance * farDistance)
            cost = sqrtf(d) - farDistance;
        else
            cost = 0;
        return cost;
    }
};
struct CombatPathingSearchPolicyStandard
{
    char state[0x18];
};
extern float FUN_1411ec8d0(const CombatPathingSearchPolicyStandard&, const CombatNavmeshSearchNode&,
                           const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, float);
struct CombatCostPolicy : CombatPathingSearchPolicyStandard
{
    float fallback;
};
struct FindCoverTunnelSearch
{
    char header[0x10];
    char pool[0x58];
    char openList[0x108];
    SearchSettings* settings;
    char searchData[0x58];
    PathState* pathState;
    CombatCoverSearch* goal;
    CombatCostPolicy policy;
};

extern unsigned FUN_14100b060(const CombatCoverSearch*, const CombatCoverEdgeLocation&);
extern void* FUN_14087aef0(void*);
extern void FUN_140869810(void* self, void* apNode);
extern float DAT_143724398, DAT_1437204b0, DAT_1437204c8, DAT_1437204e0;
extern const float DAT_142c48d68, DAT_142c48d60;

// src: RTTI identifies the FindCover tunnel search specialization.
SearchNode* FUN_14101b510(FindCoverTunnelSearch* search, SearchNode* source, const NiPoint3& position,
                          unsigned short edge)
{
    SearchNode* result = 0;
    TraversalFlags flags(source->location.flags | TraversalFlags::ParentFlags);
    unsigned char level = source->location.depth;
    float lengthSoFar = source->location.distance;
    Coverage covered = search->settings->coverageAt(source->location.position);
    CombatNavmeshSearchNode location(source->location);
    location.edge = edge;
    location.depth = level;
    location.flags = covered.flag() | flags;
    location.distance = lengthSoFar;
    location.position = position;
    const NiPoint3 candidatePoint = location.position;
    bool hasTraversal = source->location.hasTraversalFlag();
    float scale = hasTraversal ? DAT_143724398 : DAT_142c48d60;
    float cost = 0;
    switch (location.depth + 1)
    {
    case 1:
        cost = search->pathState->initial->heuristic;
        break;
    case 2: {
        CombatCoverSearch* goal = search->goal;
        cost = goal->rangeError(candidatePoint);
        if (cost > 0)
        {
            cost *= DAT_1437204b0;
            cost += DAT_1437204c8;
        }
        const unsigned index = edge;
        CombatCoverEdgeLocation* entries = goal->entries;
        unsigned rank = FUN_14100b060(goal, entries[index]);
        cost += (6u - rank) * DAT_1437204e0;
        break;
    }
    }
    scale *= cost;
    if (scale < DAT_142c48d68)
    {
        SearchNode* parent = source->parent ? source->parent : source;
        NiPoint3 delta(candidatePoint - parent->location.position);
        float length = sqrtf(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z);
        // Tunnel pricing tests this local edge before the triangle index has been initialized.
        BSFastNavmeshEdgeHandle link;
        const CombatCostPolicy& policy = search->policy;
        float segment;
        if (link.surface.triangle == 0xffff)
        {
            segment = policy.fallback;
        }
        else
        {
            segment = FUN_1411ec8d0(policy, parent->location, location, link, length);
            // Only the pricing call receives the destination by reference.
            level = location.depth;
        }
        if (segment < DAT_142c48d68)
        {
            location.distance = parent->location.distance + length;
            location.depth = level + 1;
            float accumulated = parent->cost;
            SearchNode* node = ::new (FUN_14087aef0(search->pool)) SearchNode(location);
            node->cost = accumulated + segment;
            node->heuristic = scale;
            FUN_140869810(search->openList, node);
            node->parent = parent;
            node->entry = source->entry;

            result = node;
        }
    }
    return result;
}
}   // namespace f4m_14101b510
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
