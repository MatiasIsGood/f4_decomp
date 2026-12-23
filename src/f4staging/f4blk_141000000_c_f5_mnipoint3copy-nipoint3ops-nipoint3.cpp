// src/f4staging/f4blk_141000000_c_f5_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <float.h>

// @f4 0x14100c530
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14100c530 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
template<int V0, int V1> class BSUntypedPointerHandle;
template<> class BSUntypedPointerHandle<21, 5>
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& akOther) : iBits(akOther.iBits) {}
    unsigned int iBits;
};
template<class T0, class T1> class BSPointerHandle : public T1
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& akOther) : T1(akOther) {}
};

extern const float DAT_145ad7400;
extern float DAT_143720378;
extern float DAT_1437203a8;
extern unsigned DAT_145ad7500;
extern unsigned DAT_145ad7504;
extern unsigned DAT_145ad7508;
extern unsigned DAT_145ad750c;

enum ACTOR_STANCE
{
    ACTOR_STANCE_NONE = 0
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::data)[index]; }
};

class BSNavmeshInfo;
class BSPathingLocation
{
public:
    BSPathingLocation(const NiPoint3& akLocation, const BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>& aspCell);
    BSPathingLocation(const NiPoint3& akLocation, const BSPathingLocation& akOther);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class Actor;
class CombatCoverLocation;
class CombatPathingRequest
{
public:
    unsigned char pad[0xdc];
    unsigned char ucFlags;
};

class CombatNavmeshEdge
{
public:
    unsigned char pad[0x50];
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
};

class CombatCoverEdge
{
public:
    CombatNavmeshEdge* hEdge;
    unsigned char pad[0x30 - 8];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float GetHeading() const;
};

class CombatCoverEdgeSegment
{
public:
    unsigned int uiType;
    unsigned short usPad;
    short sFlags;
};

class ActorStance
{
public:
    unsigned char eStance;
    unsigned char ucOne;
    unsigned char ucFlip;
};

class CombatCoverSearchData
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    unsigned char pad04[2];
    unsigned char ucFlags;
    unsigned char pad07[9];
    float fMinDist;
    float fMaxDist;
    float fNavmeshRadius;
    float fExtentA;
    float fExtentB;
    float fRadiusScale;
    unsigned char pad28[0x14];
    NiPoint3 ThreatLocation;
    unsigned char pad48[0x10];
    BSTArray<NiPoint3, BSTArrayHeapAllocator> ThreatLocations;

    inline float GetNavmeshRadius() const { return fNavmeshRadius; }
    bool CheckRange(const NiPoint3& akPos, float afRange) const;
    bool CheckSecondaryThreatDistance(const NiPoint3& akPos, float afDist) const;
    ACTOR_STANCE GetActorStance(const CombatCoverEdgeSegment& arSegment, float afOffset) const;
    bool CheckAim(const ActorStance& arStance, float afHeading, const NiPoint3& akPos) const;
};

class CombatCoverSearch
{
public:
    unsigned char pad[0x10];
    CombatCoverSearchData SearchData;
    unsigned char pad2[0x138 - 0x10 - sizeof(CombatCoverSearchData)];
    const CombatPathingRequest* pRequest;
    unsigned char pad3[0x164 - 0x140];
    float fCurrentCoverOffset;

    bool CheckSearchArea(const NiPoint3& akPos);

    __forceinline unsigned char GetNavmeshFlags() const {
        return pRequest ? pRequest->ucFlags : 1;
    }
};

class CombatCoverMap
{
public:
    CombatCoverLocation* ReserveCover(const CombatCoverEdge& arEdge, const CombatCoverEdgeSegment& arSegment,
                                      const CombatCoverSearch* apSearch, float afOffset);
};
extern CombatCoverMap* DAT_145ad73f0;

class CombatCoverLocation
{
public:
    void Initialize(const CombatCoverSearchData& arData, const NiPoint3& akCover, const NiPoint3& akAttack,
                    float afOffset, ACTOR_STANCE aeStance);
};

class CombatPositionMap
{
public:
    bool CheckPosition(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, float afRadius,
                       const NiPoint3& akPos) const;
};
extern CombatPositionMap* DAT_145a5cd58;

class CombatThreatMap
{
public:
    bool CheckLocationForThreats(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
                                 const NiPoint3& akPos, float afRadius, float afScale) const;
};
extern CombatThreatMap* DAT_1458d3478;

class CombatUtilities
{
public:
    static bool CheckNavmeshLocation(BSPathingLocation& arLoc, float afRadius, unsigned char aucFlags);
    static bool CheckNavmeshLocation(const BSPathingLocation& arLoc, float afRadius, unsigned char aucFlags);
};

class CombatCoverUtilities
{
public:
    static CombatCoverLocation* CheckCoverLocation(const CombatCoverEdge& arCoverEdge,
                                                   const CombatCoverEdgeSegment& arCoverEdgeSegment,
                                                   float afCoverOffset, CombatCoverSearch* apCoverSearch);
    static bool CheckCover(const CombatCoverEdge& arEdge, const CombatCoverEdgeSegment& arSegment,
                           const NiPoint3& akPos, unsigned int auiDir, const NiPoint3& akThreat);
    static bool GetCoverOffsetEdge(float afOffset);
    static bool CheckCoverAngle(const CombatCoverEdge& arEdge, const NiPoint3& akPos, const NiPoint3& akThreat,
                                bool abEdge, unsigned int auiDir, float afAngle);

protected:
    static float CalculateCoverLocations(const CombatCoverEdge& arEdge, const CombatCoverEdgeSegment& arSegment,
                                         const CombatCoverSearchData& arData, float afOffset, NiPoint3& akCover,
                                         NiPoint3& akAttack);
    static void AdjustCoverLocations(const CombatCoverEdgeSegment& arSegment, const CombatCoverSearchData& arData,
                                     NiPoint3& akCover, NiPoint3& akAttack);
    static bool CheckThreatLOS(BSPathingLocation& arLoc, const BSTArray<NiPoint3, BSTArrayHeapAllocator>& arThreats);
};

static __forceinline bool GetOffsetAttackFlag(float afOffset)
{
    if (!(DAT_145ad750c & 1)) {
        DAT_145ad750c |= 1;
        DAT_145ad7508 = 0;
    }
    return (((const unsigned char*)&afOffset)[DAT_145ad7508] & 2) != 0;
}

static __forceinline unsigned int GetOffsetOrient(float afOffset)
{
    if (!(DAT_145ad7504 & 1)) {
        DAT_145ad7504 |= 1;
        DAT_145ad7500 = 0;
    }
    return ((const unsigned char*)&afOffset)[DAT_145ad7500] & 1;
}

static __forceinline bool CheckAttackRangeSq(const NiPoint3& akAttack, const NiPoint3& akThreat, const CombatCoverSearchData& arData)
{
    NiPoint3 d = akAttack - akThreat;
    float fDistSq = d.x * d.x + d.y * d.y + d.z * d.z;
    float fMax = arData.fMaxDist;
    float fMin = arData.fMinDist;
    return fDistSq >= fMin * fMin && fDistSq <= fMax * fMax;
}
static __forceinline bool CheckNavWrap(unsigned char aucFlags, float afRadius, const BSPathingLocation& arLoc)
{
    return CombatUtilities::CheckNavmeshLocation(arLoc, afRadius, aucFlags);
}
static __forceinline NiPoint3 MulScalarLeft(float f, const NiPoint3& v)
{
    return NiPoint3(v.x * f, v.y * f, v.z * f);
}

// src: PC_PDB_2019 0x14100c530
CombatCoverLocation* CombatCoverUtilities::CheckCoverLocation(const CombatCoverEdge& arCoverEdge,
                                                              const CombatCoverEdgeSegment& arCoverEdgeSegment,
                                                              float afCoverOffset,
                                                              CombatCoverSearch* apCoverSearch)
{
    CombatCoverLocation* pLocation = 0;
    NiPoint3 coverLocation;
    NiPoint3 attackLocation;
    CombatCoverSearchData& data = apCoverSearch->SearchData;

    float fResult = CalculateCoverLocations(arCoverEdge, arCoverEdgeSegment, data, afCoverOffset, coverLocation,
                                            attackLocation);

    bool bUseAttack = (data.ucFlags & 1) && fResult != -FLT_MAX && GetOffsetAttackFlag(afCoverOffset);
    NiPoint3& rChosen = bUseAttack ? attackLocation : coverLocation;
    bool bCheckAttack = fResult != -FLT_MAX && !bUseAttack;

    if (apCoverSearch->CheckSearchArea(rChosen)) {
        unsigned int uiDir = GetOffsetOrient(afCoverOffset);

        int iFlags = arCoverEdgeSegment.sFlags;
        bool bOffsetCover = (bool)(((unsigned)iFlags >> 2) & 1) &&
            !(!uiDir ? (bool)(((unsigned)iFlags >> 4) & 1) : (bool)(((unsigned)iFlags >> 3) & 1));
        NiPoint3 kCheckLoc = bOffsetCover ? (rChosen + MulScalarLeft((arCoverEdgeSegment.uiType == 6) ? data.fExtentA : data.fExtentB, !uiDir ? -arCoverEdge.EdgeVector : arCoverEdge.EdgeVector) * 0.5f) : rChosen;

        if (fResult != FLT_MAX && CheckCover(arCoverEdge, arCoverEdgeSegment, kCheckLoc, uiDir, data.ThreatLocation)) {
            if (CheckCoverAngle(arCoverEdge, attackLocation, data.ThreatLocation, GetCoverOffsetEdge(afCoverOffset), uiDir,
                                DAT_145ad7400 * DAT_1437203a8) &&
                data.CheckRange(rChosen, 0.0f)) {
                if (!bCheckAttack || CheckAttackRangeSq(attackLocation, data.ThreatLocation, data)) {
                    if (data.CheckSecondaryThreatDistance(rChosen, DAT_143720378)) {
                        BSPathingLocation coverPathingLocation(rChosen, arCoverEdge.hEdge->spCell);
                        if (CombatUtilities::CheckNavmeshLocation(coverPathingLocation, data.fNavmeshRadius, apCoverSearch->GetNavmeshFlags()) &&
                            DAT_145a5cd58->CheckPosition(data.hActor, data.fNavmeshRadius, rChosen)) {
                            bool bAttackFail = bCheckAttack &&
                                (!CombatUtilities::CheckNavmeshLocation(BSPathingLocation(attackLocation, coverPathingLocation), data.GetNavmeshRadius(), apCoverSearch->GetNavmeshFlags()) ||
                                 !DAT_145a5cd58->CheckPosition(data.hActor, data.fNavmeshRadius, attackLocation));
                            if (!bAttackFail) {
                                float fScale = apCoverSearch->fCurrentCoverOffset / data.fRadiusScale;
                                if (!DAT_1458d3478->CheckLocationForThreats(data.hActor, coverLocation, data.fNavmeshRadius, fScale) &&
                                    !(bCheckAttack && DAT_1458d3478->CheckLocationForThreats(data.hActor, attackLocation, data.fNavmeshRadius, fScale))) {
                                    BSPathingLocation checkCoverPathingLocation(kCheckLoc, coverPathingLocation);
                                    if (!CheckThreatLOS(checkCoverPathingLocation, data.ThreatLocations)) {
                                        AdjustCoverLocations(arCoverEdgeSegment, data, coverLocation, attackLocation);
                                        ActorStance stance;
                                        stance.eStance = (unsigned char)data.GetActorStance(arCoverEdgeSegment, afCoverOffset);
                                        stance.ucOne = 1;
                                        stance.ucFlip = (uiDir == 0);
                                        if (data.CheckAim(stance, arCoverEdge.GetHeading(), attackLocation)) {
                                            pLocation = DAT_145ad73f0->ReserveCover(arCoverEdge, arCoverEdgeSegment, apCoverSearch, afCoverOffset);
                                            if (pLocation) {
                                                pLocation->Initialize(data, coverLocation, attackLocation, fResult, (ACTOR_STANCE)stance.eStance);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return pLocation;
}
}   // namespace f4m_14100c530
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
