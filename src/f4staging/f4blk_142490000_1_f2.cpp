// src/f4staging/f4blk_142490000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"

// @f4 0x142491840
namespace f4m_142491840 {
// src: PC_PDB_2019 0x142491840


class BSPathingGoal
{
public:
    float GetZAngle(const NiPoint3& arLocation, float afDefaultAngle) const;

    unsigned char pad00[0x3b];
    unsigned char ucFlags;        // 0x3b
    unsigned char pad3c[0x0c];
    float fZAngleDelta;           // 0x48
    unsigned char pad4c[0x04];
};

class BSPathingActorAttributes
{
public:
    float fRadius;                // 0x00
    unsigned char pad04[0x1c];
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    unsigned int pad0c;                         // 0x0c
    unsigned char pad10[0x38];                  // 0x10
    BSPathingGoal Goal;                         // 0x48
    unsigned char pad98[0x28];                  // 0x98
    BSPathingActorAttributes ActorAttributes;   // 0xc0
    unsigned char padE0[0x60];                  // 0xe0
};

struct BSPathingNode
{
    BSPathingLocation Location;   // 0x00
    unsigned char pad30[0x08];
    NiPoint3 Tangent;             // 0x38
    unsigned int uiFlags;         // 0x44
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    unsigned int pad04;                       // 0x04
    unsigned char pad08[0x78];                // 0x08
    unsigned int uiVirtualNodeCount;          // 0x80
    unsigned int pad84;                       // 0x84
    int iFirstLoadedVirtualNodeIndex;         // 0x88
    int iLastLoadedVirtualNodeIndex;          // 0x8c
    BSPathingNode* pCurrentPathingNodes;      // 0x90
    unsigned int uiCurrentPathingCapacity;    // 0x98
    unsigned int uiCurrentPathingPad;         // 0x9c
    unsigned int uiCurrentPathingCount;       // 0xa0
    unsigned char padA4[0x0c];
};

class BSPathing
{
public:
    bool AdjustPathEndTangent(const BSPathingRequest& arRequest, BSPathingSolution& arPath);
    NiPoint3 ComputeFinalTangentForActor(float afZAngle, const BSPathingLocation& arLocation, float afRadius);
};

extern BSPathing* DAT_1458ceb18;

// src: PC_PDB_2019 0x142491840
bool BSPathing::AdjustPathEndTangent(const BSPathingRequest& arRequest, BSPathingSolution& arPath)
{
    bool ok = false;

    const BSPathingGoal& goal = arRequest.Goal;
    if ((goal.ucFlags & 0x0c) != 0 &&
        arPath.iLastLoadedVirtualNodeIndex == (int)(arPath.uiVirtualNodeCount - 1) &&
        arPath.uiCurrentPathingCount >= 2)
    {
        unsigned int count = arPath.uiCurrentPathingCount;
        BSPathingNode* last = &arPath.pCurrentPathingNodes[count - 1];
        BSPathingNode* prev = &arPath.pCurrentPathingNodes[count - 2];

        if (last && prev)
        {
            float angle = goal.GetZAngle(last->Location.Location, 0.0f);
            if (angle != FLT_MAX)
            {
                float dx = last->Location.Location.x - prev->Location.Location.x;
                float dy = last->Location.Location.y - prev->Location.Location.y;
                float dz = last->Location.Location.z - prev->Location.Location.z;
                if (dy * dy + dx * dx + dz * dz > 4096.0f)
                {
                    last->Tangent = DAT_1458ceb18->ComputeFinalTangentForActor(
                        angle, last->Location, arRequest.ActorAttributes.fRadius);
                    ok = (0.0f < goal.fZAngleDelta);
                }
            }
        }
    }

    return ok;
}
}   // namespace f4m_142491840
