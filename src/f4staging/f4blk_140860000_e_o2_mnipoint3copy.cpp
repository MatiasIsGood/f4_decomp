// src/f4staging/f4blk_140860000_e_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"

// @f4 0x14086e710
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14086e710 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSNavmesh;
class CombatPathBuilder;

class CombatPathingSearchArea // src: PC_PDB_2019
{
public:
    // src: PC_PDB_2019 0x14086c350
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest // src: PC_PDB_2019, partial layout
{
    // The fields preceding the location radius are unresolved.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
public:
    float fPreferredLocationRadius; // src: reasoned from CheckPreferredLocation
private:
    // The fields between the radius and the search area are unresolved.
    uint32_t : 32;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64;
public:
    const CombatPathingSearchArea* pSearchArea; // src: reasoned from CheckPreferredLocation
};

template<>
class BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> // src: PC_PDB_2019
{
public:
    CombatPathingRequest* operator->() const { return pPtr; }

    CombatPathingRequest* pPtr; // src: shared smart pointer layout
};

struct BSFastNavmeshTriHandle // src: PC_PDB_2019, base of BSFastNavmeshTriLocation
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle)
        : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle)
    {
    }

    BSNavmesh* pNavMesh;        // 0x00
    unsigned short usTriangle;  // 0x08
};

struct BSFastNavmeshTriLocation // src: PC_PDB_2019
    : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // 0x10
};

template<class T>
class CombatFlagsT // src: PC_PDB_2019
{
public:
    CombatFlagsT() : Flags(0) {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;    // 0x00
};

class CombatNavmeshSearchNode // src: PC_PDB_2019, field names and layout
    : public BSFastNavmeshTriLocation
{
public:
    enum Flag
    {
        kPreferredLocation = 4 // src: reasoned from CheckPreferredLocation
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData), ucGoalIndex(aucGoalIndex),
          Flags(aFlags)
    {
    }

    float fDistance;            // 0x20
    unsigned short usUserData;  // 0x24
    unsigned char ucGoalIndex;  // 0x26
    CombatFlagsT<char> Flags;   // 0x27
};

class CombatNavmeshSearch // src: PC_PDB_2019, partial layout
{
    // Storage of the AStarSearch base.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;

public:
    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags);

    bool IsPreferredLocation(const BSFastNavmeshTriLocation& arLocation) const
    {
        const CombatPathingSearchArea* area = spRequest->pSearchArea;
        return area && area->CheckPreferredLocation(arLocation.Location, spRequest->fPreferredLocationRadius);
    }
};

// src: PC_PDB_2019 0x14086e710
CombatNavmeshSearchNode CombatNavmeshSearch::CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                                                              unsigned short ausUserData, unsigned char aucGoalIndex,
                                                              CombatFlagsT<char> aFlags)
{
    char flags = aFlags.Flags;
    flags = static_cast<char>(flags | (IsPreferredLocation(arSearchNode) ? CombatNavmeshSearchNode::kPreferredLocation : 0));
    return CombatNavmeshSearchNode(arSearchNode, afDistance, ausUserData, aucGoalIndex, flags);
}
}   // namespace f4m_14086e710
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14086e7c0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14086e7c0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSNavmesh;
class CombatPathBuilder;

BSNavmesh* FUN_142489a30(const BSPathingLocation* location);

extern unsigned char DAT_145a5cfb4;

namespace CombatMathUtilities
{
    class Sphere // src: PC_PDB_2019 name; layout reasoned from 0x14086c350
    {
    public:
        Sphere(const NiPoint3& arCenter, float afRadius)
            : usType(0), ucGroup(DAT_145a5cfb4), ucFlags(0), Center(arCenter), fRadius(afRadius)
        {
        }

        unsigned short usType;  // 0x00
        unsigned char ucGroup;  // 0x02
        unsigned char ucFlags;  // 0x03
        NiPoint3 Center;        // 0x04
        float fRadius;          // 0x10
    };

    struct ShapeOverlapFunctor // src: reasoned from 0x14086c350
    {
        ShapeOverlapFunctor(const Sphere& arShape) : pShape(&arShape) {}

        const Sphere* pShape;   // 0x00
    };
}

int FUN_140859110(const void* apShapes, CombatMathUtilities::ShapeOverlapFunctor* apFunctor);

class CombatPathingSearchArea // src: PC_PDB_2019
{
public:
    // src: PC_PDB_2019 0x14086c350
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    uint64_t : 64; uint64_t : 64;
    char PreferredShapes[8];    // 0x10, storage of the preferred shape collection
};

// src: PC_PDB_2019 0x14086c350. Body reasoned from that function; it is defined here, not only declared, because the
// caller below is compiled differently when it can see that the location passed in is only read.
bool CombatPathingSearchArea::CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const
{
    CombatMathUtilities::Sphere sphere(arLocation, afRadius);
    CombatMathUtilities::ShapeOverlapFunctor functor(sphere);
    return FUN_140859110(PreferredShapes, &functor) == 0;
}

class CombatPathingRequest // src: PC_PDB_2019, partial layout
{
    // The fields preceding the location radius are unresolved.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
public:
    float fPreferredLocationRadius; // src: reasoned from CheckPreferredLocation
private:
    // The fields between the radius and the search area are unresolved.
    uint32_t : 32;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64;
public:
    const CombatPathingSearchArea* pSearchArea; // src: reasoned from CheckPreferredLocation
};

template<>
class BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> // src: PC_PDB_2019
{
public:
    CombatPathingRequest* operator->() const { return pPtr; }

    CombatPathingRequest* pPtr; // src: shared smart pointer layout
};

struct BSFastNavmeshTriLocation // src: PC_PDB_2019, base of CombatNavmeshSearchNode
{
    BSFastNavmeshTriLocation(BSNavmesh* apNavMesh, unsigned short ausTriangle, const NiPoint3& arLocation)
        : pNavMesh(apNavMesh), usTriangle(ausTriangle), Location(arLocation)
    {
    }

    BSNavmesh* pNavMesh;        // 0x00
    unsigned short usTriangle;  // 0x08
    __declspec(align(16)) NiPoint3 Location;   // 0x10 (a 16-byte aligned point in the engine)
};

class CombatNavmeshSearchNode // src: PC_PDB_2019, field names and layout
    : public BSFastNavmeshTriLocation
{
public:
    enum Flag
    {
        kPreferredLocation = 4 // src: reasoned from CheckPreferredLocation
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
        : BSFastNavmeshTriLocation(arLocation), fDistance(0.0f), usUserData(0), ucGoalIndex(0),
          Flags(abPreferred ? kPreferredLocation : 0)
    {
    }

    float fDistance;            // 0x20
    unsigned short usUserData;  // 0x24
    unsigned char ucGoalIndex;  // 0x26
    char Flags;                 // 0x27
};

class CombatNavmeshSearch // src: PC_PDB_2019, partial layout
{
    // Storage of the AStarSearch base.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;

public:
    CombatNavmeshSearchNode CreateSearchNode(const BSPathingLocation& arLocation);

    bool IsPreferredLocation(const BSFastNavmeshTriLocation& arLocation) const
    {
        const CombatPathingSearchArea* area = spRequest->pSearchArea;
        return area && area->CheckPreferredLocation(arLocation.Location, spRequest->fPreferredLocationRadius);
    }
};

// src: PC_PDB_2019 0x14086e7c0
CombatNavmeshSearchNode CombatNavmeshSearch::CreateSearchNode(const BSPathingLocation& arLocation)
{
    BSFastNavmeshTriLocation triLocation(FUN_142489a30(&arLocation), arLocation.usTriangle, arLocation.Location);
    return CombatNavmeshSearchNode(triLocation, IsPreferredLocation(triLocation));
}
}   // namespace f4m_14086e7c0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
