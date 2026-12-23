// src/f4staging/f4blk_140010000_b_f5_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x14001b620
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14001b620 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSNavmesh;
class BSNavmeshInfo;
class BSPathingCell;

template <class T, class Allocator>
class BSTArray;

class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class FindTriangleForLocationFilter {
public:
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavmesh, unsigned short ausTriangle, const NiPoint3& arTriLocation) = 0;
};

class FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter {
public:
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMinZ, float afMaxZ);
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavmesh, unsigned short ausTriangle, const NiPoint3& arTriLocation);

    unsigned char ucTraversalFlags;
    float fMinZ;
    float fMaxZ;
};

class CombatUtilities {
public:
    static bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndPosition);
};

class MagicTarget {
public:
    virtual ~MagicTarget();

    char unk08[0x18 - 0x8];
};

class IMovementState {
public:
    virtual ~IMovementState();
    virtual void Unk08() const;
    virtual void GetPathingCurrentLocation(BSPathingLocation& arLocation) const = 0;
};

class ActorState : public IMovementState {
public:
    char unk08[0x10 - 0x8];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    unsigned char GetTraversalFlags() const;
    float FUN_140d86660() const;   // the forward length
};

// src: PC_PDB_2019 0x14001b620
// Whether the navmesh is clear on a straight line from the actor's pathing location to a point a little beyond the
// target position (extended along the flat direction by the actor's forward length).
bool FUN_14001b620(const Actor* const apActor, const NiPoint3& arTargetPosition)
{
    bool bClear = false;
    BSPathingLocation startLocation;
    apActor->GetPathingCurrentLocation(startLocation);
    NiPoint3 kDirection(arTargetPosition.x - startLocation.Location.x, arTargetPosition.y - startLocation.Location.y, 0.0f);
    float fLength = sqrtf(kDirection.y * kDirection.y + kDirection.x * kDirection.x + kDirection.z * kDirection.z);
    if (fLength > 1e-06f) {
        float fInvLength = 1.0f / fLength;
        kDirection.x *= fInvLength;
        kDirection.y *= fInvLength;
        kDirection.z *= fInvLength;
    } else {
        kDirection.x = 0.0f;
        kDirection.y = 0.0f;
        kDirection.z = 0.0f;
    }
    float fForwardLength = apActor->FUN_140d86660();
    kDirection.x *= fForwardLength;
    kDirection.y *= fForwardLength;
    NiPoint3 extendedEndPosition(arTargetPosition.x + kDirection.x, arTargetPosition.y + kDirection.y, arTargetPosition.z + kDirection.z * fForwardLength);
    FindTriangleForLocationTraversableFilter filter(apActor->GetTraversalFlags(), 0.0f, 64.0f);
    if (CombatUtilities::CheckNavmeshLineOfSight(startLocation, extendedEndPosition))
        bClear = true;
    return bClear;
}
}   // namespace f4m_14001b620
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
