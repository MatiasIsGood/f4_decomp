// src/f4staging/f4blk_142490000_e_f2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include <float.h>

// @f4 0x14249e9d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14249e9d0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14249e9d0

extern const NiPoint3 DAT_145c08da0;   // all-zero point

// 0x48 bytes; the location at +0 (base) and the tangent at +0x38.
class BSPathingNode : public BSPathingLocation
{
public:
    void* pActionAtNode;   // 0x30  src: reasoned
    NiPoint3 Tangent;      // 0x38  src: reasoned
    float fUnknown44;      // 0x44  meaning unknown
};

// 0x40 bytes: four spline keys and the cached length.  src: reasoned (layout from the constructor 0x1400d23e0)
class BSPathingSpline
{
public:
    BSPathingSpline() : kStart(DAT_145c08da0), kStartTangent(DAT_145c08da0), kEnd(DAT_145c08da0), kEndTangent(DAT_145c08da0), kCoefficient(DAT_145c08da0), fLength(FLT_MAX)
    {
    }
    void SetKeys(const NiPoint3& arStart, const NiPoint3& arStartTangent, const NiPoint3& arEnd, const NiPoint3& arEndTangent, bool abNormalize);
    bool FindPointOnSpline(float afParameter, float afDistance, bool abForward, float& arfParameter, NiPoint3& arPoint, float afTolerance);
    float ApproxLength(float afStart, float afEnd, unsigned int auiSteps);

    NiPoint3 kStart;          // 0x00
    NiPoint3 kStartTangent;   // 0x0c
    NiPoint3 kEnd;            // 0x18
    NiPoint3 kEndTangent;     // 0x24
    NiPoint3 kCoefficient;    // 0x30
    float fLength;            // 0x3c
};

class BSPathingNodeArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSPathingNode& operator[](unsigned int auiIndex) const { return static_cast<BSPathingNode*>(data)[auiIndex]; }
    BSPathingNode& Last() const { return (*this)[size - 1]; }   // src: reasoned (the kept GetLastNode rereads the size here)
};

class BSPathingSolution
{
public:
    unsigned char kRefCountAndVirtualNodes[0x90];
    BSPathingNodeArray CurrentPathingNodes;   // 0x90

    // @f4-second-body 0x1424a3740
    const BSPathingNode* GetLastNode() const
    {
        if (CurrentPathingNodes.size == 0)
            return 0;
        return &CurrentPathingNodes.Last();
    }
    void ComputeApproxLocationForDistance(float afCurrentParameter, float afDistanceTraveled, float& arfNewParameter, NiPoint3& arRetPoint) const;
};

void BSPathingSolution::ComputeApproxLocationForDistance(float afCurrentParameter, float afDistanceTraveled, float& arfNewParameter, NiPoint3& arRetPoint) const
{
    if (afCurrentParameter >= (float)(CurrentPathingNodes.size - 1)) {
        arRetPoint = GetLastNode()->Location;
        arfNewParameter = (float)(CurrentPathingNodes.size - 1);
        return;
    }

    int iNode = (int)afCurrentParameter;
    unsigned int uiNextNode = iNode + 1;
    const BSPathingNode* pStartNode = &CurrentPathingNodes[iNode];
    const BSPathingNode* pEndNode = &CurrentPathingNodes[uiNextNode];
    afCurrentParameter -= (float)iNode;
    BSPathingSpline spline;
    spline.SetKeys(pStartNode->Location, pStartNode->Tangent, pEndNode->Location, pEndNode->Tangent, false);
    float fLength = spline.ApproxLength(afCurrentParameter, 1.0f, 2);
    while (iNode < (int)(CurrentPathingNodes.size - 2) && fLength < afDistanceTraveled) {
        afDistanceTraveled -= fLength;
        ++iNode;
        ++uiNextNode;
        pStartNode = pEndNode;
        pEndNode = &CurrentPathingNodes[uiNextNode];
        spline.SetKeys(pStartNode->Location, pStartNode->Tangent, pEndNode->Location, pEndNode->Tangent, false);
        afCurrentParameter = 0.0f;
        fLength = spline.ApproxLength(afCurrentParameter, 1.0f, 2);
    }

    if (fLength > afDistanceTraveled) {
        if (spline.FindPointOnSpline(afCurrentParameter, afDistanceTraveled, true, arfNewParameter, arRetPoint, 10.0f)) {
            arfNewParameter = (float)iNode + arfNewParameter;
        } else {
            arRetPoint = pEndNode->Location;
            arfNewParameter = (float)(iNode + 1);
        }
    } else {
        arRetPoint = GetLastNode()->Location;
        arfNewParameter = (float)(CurrentPathingNodes.size - 1);
    }
}
}   // namespace f4m_14249e9d0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
