// src/f4staging/f4blk_140f50000_9_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140f590e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140f590e0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSPathingAvoidNode, 0x24 bytes: a sphere around Point1, or a capsule from Point1 to Point2)
class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_SPHERE = 0,    // name assumed
        AVOID_NODE_CAPSULE = 1    // name assumed
    };

    BSPathingAvoidNode() {}

    BSPathingAvoidNode(const NiPoint3& arCenter, float afRadius, float afCost)
        : Point1(arCenter), fRadius(afRadius), fCost(afCost), eType(AVOID_NODE_SPHERE)
    {
    }

    BSPathingAvoidNode(const NiPoint3& arStart, NiPoint3 kEnd, float afRadius, float afCost)
        : Point1(arStart), Point2(kEnd), fRadius(afRadius), fCost(afCost), eType(AVOID_NODE_CAPSULE)
    {
    }

    NiPoint3 Point1;            // 0x00
    NiPoint3 Point2;            // 0x0C
    float fRadius;              // 0x18
    float fCost;                // 0x1C
    AVOID_NODE_TYPE eType;      // 0x20
};

class NiAVObject;

// src: PC_PDB_2019 (SpectatorThreatInfo, 0x40 bytes)
class SpectatorThreatInfo
{
private:
    void GetAvoidNode(BSPathingAvoidNode& nodeOut) const;

public:
    uint32_t hSource;                  // 0x00 BSPointerHandle<Actor>
    uint32_t hTarget;                  // 0x04 BSPointerHandle<Actor>
    uint32_t eThreatLevel;             // 0x08 THREAT_LEVEL
    uint64_t iLastPerceivedTime;       // 0x10
    float fRadius;                     // 0x18
    NiPoint3 LastKnownPosSource;       // 0x1C
    NiPoint3 LastKnownPosTarget;       // 0x28
    bool bHasSource;                   // 0x34
    bool bHasTarget;                   // 0x35
    NiAVObject* spDebugGeometry;       // 0x38 NiPointer<NiAVObject>
};

// The area the threat covers, for the pathing to avoid: a capsule between the last known positions of the source
// and the target when both are known, otherwise a sphere around the one that is.
// src: PC_PDB_2019 0x140f590e0
void SpectatorThreatInfo::GetAvoidNode(BSPathingAvoidNode& nodeOut) const
{
    if (bHasSource)
    {
        if (bHasTarget)
            nodeOut = BSPathingAvoidNode(LastKnownPosSource, LastKnownPosTarget, fRadius, 100.0f);
        else
            nodeOut = BSPathingAvoidNode(LastKnownPosSource, fRadius, 100.0f);
    }
    else if (bHasTarget)
    {
        nodeOut = BSPathingAvoidNode(LastKnownPosTarget, fRadius, 100.0f);
    }
}
}   // namespace f4m_140f590e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
