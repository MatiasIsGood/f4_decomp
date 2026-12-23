// src/f4staging/f4blk_141000000_b_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14100b7f0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14100b7f0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiRefObject; a private copy of the flag-only header with the engine's inline constructor, which
// the shared header does not declare: vtable, count 0, one more object)
class NiRefObject
{
public:
    NiRefObject() { m_uiRefCount = 0; _InterlockedIncrement(reinterpret_cast<long*>(&ms_uiObjects)); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;
    static unsigned int ms_uiObjects;
};

// src: PC_PDB_2019 (CombatObject, the base of CombatCoverLocation)
class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019 (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() : Flags(0) {}

    // src: reasoned names (test, set or clear flag bits)
    bool IsFlagSet(T aFlags) const { return (Flags & aFlags) != 0; }
    void SetFlag(T aFlags, bool abSet)
    {
        if (abSet)
            Flags |= aFlags;
        else
            Flags &= ~aFlags;
    }

    T Flags;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class Actor;

// src: reasoned layout (BSNavmeshTriHandle: the navmesh info and a triangle index; only offsets and widths are known)
struct BSNavmeshTriHandle
{
    BSNavmeshTriHandle() {}
    // Q14: member-wise copy; every kept copy that copies a navmesh edge handle copies these fields one by one
    // (CombatCoverReservation::CombatCoverReservation 0x141003c80, BSNavmeshEdgeHandle::BSNavmeshEdgeHandle 0x1425553f0)
    BSNavmeshTriHandle(const BSNavmeshTriHandle& arHandle) : pNavmeshInfo(arHandle.pNavmeshInfo), usTriangle(arHandle.usTriangle) {}

    const class BSNavmeshInfo* pNavmeshInfo;
    unsigned short usTriangle;
};

// src: reasoned layout (BSNavmeshEdgeHandle: a triangle handle and the edge index)
struct BSNavmeshEdgeHandle : public BSNavmeshTriHandle
{
    unsigned int uiEdge;
};

// src: PC_PDB_2019 (CombatCoverEdge, 88 bytes)
class CombatCoverEdge
{
public:
    bool IsDynamic() const;

    BSNavmeshEdgeHandle hEdge;                  // 00
    NiPoint3 VertexArray[2];                    // 18
    NiPoint3 Normal;                            // 30
    NiPoint3 EdgeVector;                        // 3C
    float fLength;                              // 48
    unsigned int uiCoverKey;                    // 4C
    unsigned short usCoverEdgeIndexArray[2];    // 50
};

// src: reasoned layout (CombatCoverData, 8 bytes: the cover type and the segment's flags; only offsets and widths are known)
class CombatCoverData
{
public:
    int iType;                    // 00
    unsigned short usUnknown04;   // 04
    CombatFlagsT<short> Flags;    // 06
};

// src: PC_PDB_2019 (CombatCoverEdgeSegment, 24 bytes)
class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

// src: PC_PDB_2019 (CombatRange)
class CombatRange
{
public:
    float fMin;
    float fMax;
};

// src: PC_PDB_2019 (CombatCoverSearchData, 120 bytes; the members used here)
class CombatCoverSearchData
{
public:
    BSPointerHandle<Actor> hActor;                // 00
    CombatFlagsT<int> Flags;                      // 04
    CombatRange OptimalRange;                     // 08
    CombatRange MaximumRange;                     // 10
    float fActorRadius;                           // 18
    float fActorHighAttackOffset;                 // 1C
    float fActorLowAttackOffset;                  // 20
    float fActorSpeed;                            // 24
    unsigned char ucActorMinCoverHeight;          // 28
    unsigned char ucActorVeryLowCoverHeight;      // 29
    unsigned char ucActorLowCoverHeight;          // 2A
    unsigned char ucActorLowNarrowCoverHeight;    // 2B
    unsigned char ucActorMidCoverHeight;          // 2C
    unsigned char ucActorHighCoverHeight;         // 2D
    unsigned char ucActorStandCoverHeight;        // 2E
    unsigned char ucActorCrouchCoverHeight;       // 2F
    NiPoint3 ActorLocation;                       // 30
    NiPoint3 ThreatLocation;                      // 3C
    NiPoint3 ThreatAimLocation;                   // 48
};

enum ACTOR_STANCE
{
};

class CombatCoverUtilities
{
public:
    static void GetCoverHeight(const CombatCoverEdge& arCoverEdge, float afStartOffset, float afEndOffset,
                               unsigned char& arucMinHeight, unsigned char& arucMaxHeight);
};

// the initial cover heights
extern unsigned char DAT_14302faf5;
// a function-local static (uioffset) and its guard ($S28)
extern unsigned int DAT_145ad7500;
extern unsigned int DAT_145ad7504;

// src: reasoned name (the low bit of a float's lowest-order byte is clear; the byte's offset is found once)
inline bool IsLowBitClear(float afValue)
{
    if (!(DAT_145ad7504 & 1)) {
        DAT_145ad7504 |= 1;
        DAT_145ad7500 = 0;
    }
    return !(reinterpret_cast<const unsigned char*>(&afValue)[DAT_145ad7500] & 1);
}

// src: PC_PDB_2019 (CombatCoverLocation, 192 bytes)
class CombatCoverLocation : public CombatObject
{
public:
    CombatCoverLocation(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment,
                        const CombatCoverSearchData& arSearchData, float afCoverOffset);
    virtual ~CombatCoverLocation();

    CombatCoverEdge CoverEdge;                  // 10
    CombatCoverEdgeSegment CoverEdgeSegment;    // 68
    NiPoint3 CoverLocation;                     // 80
    NiPoint3 AttackLocation;                    // 8C
    NiPoint3 ThreatLocation;                    // 98
    BSPointerHandle<Actor> hActor;              // A4
    ACTOR_STANCE eActorStance;                  // A8
    CombatFlagsT<int> Flags;                    // AC
    float fCoverOffset;                         // B0
    float fAttackOffset;                        // B4
    unsigned char ucMinHeight;                  // B8
    unsigned char ucMaxHeight;                  // B9
};

// src: PC_PDB_2019 0x14100b7f0
CombatCoverLocation::CombatCoverLocation(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment,
                                         const CombatCoverSearchData& arSearchData, float afCoverOffset)
    : CoverEdge(arCoverEdge), CoverEdgeSegment(arCoverEdgeSegment), CoverLocation(NiPoint3::ZERO),
      AttackLocation(NiPoint3::ZERO), fCoverOffset(afCoverOffset), fAttackOffset(0), ucMinHeight(DAT_14302faf5),
      ucMaxHeight(DAT_14302faf5)
{
    hActor = arSearchData.hActor;
    ThreatLocation = arSearchData.ThreatLocation;
    Flags.SetFlag(2, CoverEdgeSegment.iType == 1);
    Flags.SetFlag(1, CoverEdgeSegment.iType != 6);
    Flags.SetFlag(0x200, arCoverEdge.IsDynamic());
    Flags.SetFlag(8, IsLowBitClear(afCoverOffset));
    Flags.SetFlag(0x1000, true);
    Flags.SetFlag(0x4000, arSearchData.Flags.IsFlagSet(0x40000));
    if (!Flags.IsFlagSet(2)) {
        CombatCoverUtilities::GetCoverHeight(CoverEdge, fCoverOffset - arSearchData.fActorRadius,
                                             arSearchData.fActorRadius + fCoverOffset, ucMinHeight, ucMaxHeight);
        Flags.SetFlag(0x20, arSearchData.ucActorCrouchCoverHeight < arSearchData.ucActorStandCoverHeight &&
                                ucMaxHeight <= arSearchData.ucActorLowCoverHeight &&
                                ucMaxHeight <= arSearchData.ucActorVeryLowCoverHeight &&
                                !arCoverEdgeSegment.Flags.IsFlagSet(4));
        Flags.SetFlag(0x40, arSearchData.ucActorCrouchCoverHeight < arSearchData.ucActorStandCoverHeight &&
                                ucMaxHeight < arSearchData.ucActorMidCoverHeight && !arCoverEdgeSegment.Flags.IsFlagSet(4));
        Flags.SetFlag(0x80, ucMinHeight >= arSearchData.ucActorHighCoverHeight);
    }
}
}   // namespace f4m_14100b7f0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
