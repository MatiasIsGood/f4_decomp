// src/f4staging/f4blk_141000000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <intrin.h>
#include "Setting.h"
#include "NiPoint3.h"

// @f4 0x14100d3d0
namespace f4m_14100d3d0 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }

    float GetZAngleFromVector() const;
};

class CombatCoverEdge
{
public:
    char hEdge[0x30];       // BSNavmeshEdgeHandle hEdge + NiPoint3 VertexArray[2]
    NiPoint3 Normal;        // 0x30
    NiPoint3 EdgeVector;    // 0x3c
};

class CombatCoverData
{
public:
    char cCoverData[6];
    short sFlags;           // 0x06

    bool IsFlagSet(short asFlag) const { return (sFlags & asFlag) != 0; }
};

class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];      // 0x08
    float fLOSOffsetArray[2];   // 0x10
};

class CombatCoverUtilities
{
public:
    static float CalculateCoverAttackOffset(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, const NiPoint3& arCoverLocation, float afCoverOffset, unsigned int auiDirection, float afActorAttackOffset, float afActorRadius, const NiPoint3& arTargetLocation);
};

float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

extern const float DAT_1437b50a8;  // TWOPI
extern const float DAT_145ad7400;  // DEG_1
extern float DAT_143720258;
extern float DAT_143720270;

// src: PC_PDB_2019 0x14100d3d0
float CombatCoverUtilities::CalculateCoverAttackOffset(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, const NiPoint3& arCoverLocation, float afCoverOffset, unsigned int auiDirection, float afActorAttackOffset, float afActorRadius, const NiPoint3& arTargetLocation)
{
    float fResult;
    if (afActorAttackOffset != FLT_MAX)
    {
        if (auiDirection == 0)
            afActorAttackOffset = -afActorAttackOffset;

        if (arCoverEdgeSegment.IsFlagSet(4))
            afCoverOffset = arCoverEdgeSegment.fLOSOffsetArray[auiDirection] - afActorAttackOffset;

        NiPoint3 targetAttackVec = arTargetLocation - (arCoverLocation + arCoverEdge.EdgeVector * afActorAttackOffset);
        float fNormalAngle = (-arCoverEdge.Normal).GetZAngleFromVector();
        float fAngle = targetAttackVec.GetZAngleFromVector() - fNormalAngle;

        float fSign = 0.0f;
        if (fAngle != 0.0f)
        {
            fSign = 1.0f;
            if (fAngle < 0.0f)
            {
                if (fAngle > -3.1415927f)
                {
                    fAngle = -fAngle;
                    fSign = -1.0f;
                }
                else
                {
                    fAngle += DAT_1437b50a8;
                }
            }
            else if (fAngle > 3.1415927f)
            {
                fAngle = DAT_1437b50a8 - fAngle;
                fSign = -1.0f;
            }
        }
        fAngle = fabsf(fAngle);

        float fMaxAngle = ((fSign > 0.0f) != (auiDirection == 0)) ? DAT_143720258 : DAT_143720270;
        fResult = afCoverOffset - MapRangeClamped(fAngle, 0.0f, DAT_145ad7400 * fMaxAngle, 0.0f, afActorRadius) * fSign;
    }
    else
    {
        fResult = arCoverEdgeSegment.fLOSOffsetArray[auiDirection];
    }
    return fResult;
}
}   // namespace f4m_14100d3d0

// @f4 0x14100d5d0
namespace f4m_14100d5d0 {
// addr: 0x14100d5d0
// src: reasoned name, PC_PDB_2019 0x14100d5d0 CombatCoverUtilities::GetCoverIndex

extern float DAT_142c48d60;     // upper bound of the normalized offset
extern float DAT_14302fb00;     // 1 / 65535 position scale
extern uint32_t DAT_1438a55e8;  // cover edge flag mask

class BSNavmeshCoverEdge_14100d5d0
{
public:
    uint16_t usVertexArray[2];  // 0
    uint32_t uiData;            // 4
};

class BSNavmesh_14100d5d0
{
public:
    virtual void DeleteThis(unsigned int aFlags);
    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }

    long refCount;     // 0x08
};

struct BSTSmartPointerIntrusiveRefCount_14100d5d0 {};

template <class T, class R>
class BSTSmartPointer_14100d5d0
{
public:
    BSTSmartPointer_14100d5d0() : pPtr(0) {}
    ~BSTSmartPointer_14100d5d0() throw()
    {
        T* p = pPtr;
        if (p)
        {
            if (_InterlockedDecrement(&p->refCount) == 0)
                p->DeleteThis(1);
        }
    }
    T* pPtr;
};

class BSNavmeshInfo_14100d5d0
{
public:
    bool GetNavMesh(BSTSmartPointer_14100d5d0<BSNavmesh_14100d5d0, BSTSmartPointerIntrusiveRefCount_14100d5d0>& arNavmesh) const throw();
};

struct BSNavmeshEdgeHandle_14100d5d0
{
    BSNavmeshInfo_14100d5d0* pInfo;
    char pad08[0x18 - 8];
};

struct NiPoint3_14100d5d0
{
    float x, y, z;
};

extern "C" const BSNavmeshCoverEdge_14100d5d0& FUN_1424aec50(const BSNavmesh_14100d5d0* apNavmesh, uint16_t ausIndex) throw();
extern "C" bool FUN_14250edb0(const BSNavmeshInfo_14100d5d0* apInfo, BSTSmartPointer_14100d5d0<BSNavmesh_14100d5d0, BSTSmartPointerIntrusiveRefCount_14100d5d0>& arNavmesh) throw();

class CombatCoverEdge_14100d5d0
{
public:
    BSNavmeshEdgeHandle_14100d5d0 hEdge;          // 0x00
    NiPoint3_14100d5d0 VertexArray[2];            // 0x18
    NiPoint3_14100d5d0 Normal;                    // 0x30
    NiPoint3_14100d5d0 EdgeVector;                // 0x3c
    float fLength;                      // 0x48
    uint32_t uiCoverKey;                // 0x4c
    uint16_t usCoverEdgeIndexArray[4];  // 0x50
};

class CombatCoverUtilities_14100d5d0
{
public:
    static unsigned short GetCoverIndex(const CombatCoverEdge_14100d5d0& arCoverEdge, float afOffset);
};

unsigned short CombatCoverUtilities_14100d5d0::GetCoverIndex(const CombatCoverEdge_14100d5d0& arCoverEdge, float afOffset)
{
    unsigned short usIndex = 0xFFFF;
    float fFraction = afOffset / arCoverEdge.fLength;
    if (fFraction >= 0.0f && fFraction <= DAT_142c48d60)
    {
        BSTSmartPointer_14100d5d0<BSNavmesh_14100d5d0, BSTSmartPointerIntrusiveRefCount_14100d5d0> spnavmesh;
        BSNavmeshInfo_14100d5d0* pInfo = arCoverEdge.hEdge.pInfo;
        if (pInfo && FUN_14250edb0(pInfo, spnavmesh))
        {
            usIndex = arCoverEdge.usCoverEdgeIndexArray[0];
            while (FUN_1424aec50(spnavmesh.pPtr, usIndex).uiData & DAT_1438a55e8)
            {
                if ((float)FUN_1424aec50(spnavmesh.pPtr, usIndex).usVertexArray[1] * DAT_14302fb00 >= fFraction)
                    break;
                ++usIndex;
            }
        }
    }
    return usIndex;
}
}   // namespace f4m_14100d5d0

// @f4 0x14100db40
namespace f4m_14100db40 {
extern SettingT<GameSettingCollection> fCombatCoverCheckExtendEdgeDistance;
extern SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightMin;
extern SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightOffset;

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    float Dot(const NiPoint3& arPoint) const { return x * arPoint.x + y * arPoint.y + z * arPoint.z; }

    float x;
    float y;
    float z;
};

class BSNavmeshEdgeHandle
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

template <class T>
class CombatFlagsT
{
public:
    bool IsSet(int aiBit) const { return (((unsigned int)Flags >> aiBit) & 1) != 0; }

    T Flags;
};

// Field names of CombatCoverData are guesses: only the offsets and widths are known.
class CombatCoverData
{
public:
    uint32_t uiUnknown00;   // meaning unknown
    uint8_t ucHeight;       // guess: cover height
    uint8_t ucUnknown05;    // meaning unknown
    CombatFlagsT<short> Flags;   // guess
};

class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

class BSNavmeshMath
{
public:
    static bool LineSegmentToLine2DIntersection(const NiPoint3& arStart, const NiPoint3& arEnd,
                                                const NiPoint3& arLineStart, const NiPoint3& arLineEnd,
                                                NiPoint3* apIntersection);
};

class CombatCoverUtilities
{
public:
    static bool CheckCover(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment,
                           const NiPoint3& arCoverLocation, unsigned int auiDirection,
                           const NiPoint3& arThreatLocation);
};

// src: PC_PDB_2019 0x14100db40
bool CombatCoverUtilities::CheckCover(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment,
                                      const NiPoint3& arCoverLocation, unsigned int auiDirection,
                                      const NiPoint3& arThreatLocation)
{
    bool bResult = false;
    NiPoint3 intersection;
    if (BSNavmeshMath::LineSegmentToLine2DIntersection(arCoverLocation, arThreatLocation, arCoverEdge.VertexArray[0],
                                                       arCoverEdge.VertexArray[1], &intersection))
    {
        // Distance of the intersection along the edge.
        float fOffset = (intersection - arCoverEdge.VertexArray[0]).Dot(arCoverEdge.EdgeVector);

        // Open segment ends may be extended past their offsets.
        float afOffset[2];
        afOffset[0] = (auiDirection == 1 && arCoverEdgeSegment.Flags.IsSet(3))
                          ? arCoverEdgeSegment.fOffsetArray[0] - fCombatCoverCheckExtendEdgeDistance.uValue.f
                          : arCoverEdgeSegment.fOffsetArray[0];
        afOffset[1] = (auiDirection == 0 && arCoverEdgeSegment.Flags.IsSet(4))
                          ? arCoverEdgeSegment.fOffsetArray[1] + fCombatCoverCheckExtendEdgeDistance.uValue.f
                          : arCoverEdgeSegment.fOffsetArray[1];

        if (fOffset >= afOffset[0] && fOffset <= afOffset[1])
        {
            float fHeight = (float)arCoverEdgeSegment.ucHeight;
            float fHeightMin = fCombatCoverCheckCoverHeightMin.uValue.f;
            fHeight = fHeight > fHeightMin ? fHeight : fHeightMin;
            if (arCoverLocation.z + fHeight > intersection.z + fCombatCoverCheckCoverHeightOffset.uValue.f)
                bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14100db40

// @f4 0x14100de50
namespace f4m_14100de50 {
class CombatCoverEdge {
public:
    char unknown00[0x18];
    NiPoint3 start;
    NiPoint3 end;
    char unknown30[0xC];
    NiPoint3 direction;
};

class CombatCoverUtilities {
public:
    static float CalculateLedgeCoverDistance(const CombatCoverEdge& edge, float edgePosition, const NiPoint3& location, float height);
};

template <class T>
inline T Min(T a, T b) {
    return a < b ? a : b;
}

// src: PC_PDB_2019 0x14100de50
float CombatCoverUtilities::CalculateLedgeCoverDistance(const CombatCoverEdge& edge, float edgePosition, const NiPoint3& location, float height)
{
    float ledgeZ = Min(edge.start.z, edge.end.z);
    if (location.z < ledgeZ + height) {
        float dx = edge.start.x + edge.direction.x * edgePosition - location.x;
        float dy = edge.start.y + edge.direction.y * edgePosition - location.y;
        float distance = sqrtf(dy * dy + dx * dx);
        return distance * height / (ledgeZ - location.z);
    }
    return FLT_MAX;
}
}   // namespace f4m_14100de50
