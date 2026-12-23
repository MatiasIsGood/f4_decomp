// src/f4staging/f4blk_1410b0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1410b4720
namespace f4m_1410b4720 {
class BSNavmeshInfo;

class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const NiPoint3& aLocation, const BSNavmeshInfo* apNavMesh, unsigned short ausTriangle);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    bool HasNavMeshData() const;
    bool ResolveNavMeshInfo();

    char data[48];
};

struct BSFastNavmeshEdgeLocation
{
    void* pNavmesh;             // 0x00
    unsigned short usTriangle;  // 0x08
    char pad0a[0x0e];
    NiPoint3 Location;          // 0x18
};

namespace CombatNavmeshUtilities
{
struct CheckNavmeshLineOfSightFilter {};

template <class Filter>
bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSFastNavmeshEdgeLocation& arIntersection, const Filter& arFilter);
}

const BSNavmeshInfo* FUN_1424acdf0(void* navmesh);

class CombatUtilities
{
public:
    static bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation);
};

// src: PC_PDB_2019 0x1410b4720
bool CombatUtilities::CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation)
{
    BSPathingLocation location;
    bool result = false;
    if (arStartLocation.ResolveNavMeshInfo() && arStartLocation.HasNavMeshData())
    {
        BSFastNavmeshEdgeLocation intersection;
        CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter filter;
        result = CombatNavmeshUtilities::CheckNavmeshLineOfSight(arStartLocation, arEndLocation, intersection, filter);
        location = BSPathingLocation(intersection.Location, FUN_1424acdf0(intersection.pNavmesh), intersection.usTriangle);
    }
    else
    {
        location = arStartLocation;
    }
    return result;
}
}   // namespace f4m_1410b4720
