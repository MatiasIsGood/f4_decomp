// src/f4staging/f4blk_142490000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x14249e010
namespace f4m_14249e010 {
struct Vec3_14249e010 { float x, y, z; };

struct Segment_14249e010
{
    Vec3_14249e010 start;
    Vec3_14249e010 end;
};

struct Query_14249e010
{
    void FUN_14249e010(const Vec3_14249e010* center, float a, float halfHeight, float b, bool c, uint64_t d, uint64_t e, float f);
    void FUN_1424a16b0(const Segment_14249e010* seg, float b, float a, bool c, uint64_t d, uint64_t e, float f);
};

void Query_14249e010::FUN_14249e010(const Vec3_14249e010* center, float a, float halfHeight, float b, bool c, uint64_t d, uint64_t e, float f)
{
    Segment_14249e010 seg;
    seg.start.x = center->x;
    seg.start.y = center->y;
    seg.start.z = center->z + halfHeight;
    seg.end.x = center->x;
    seg.end.y = center->y;
    seg.end.z = center->z - halfHeight;
    FUN_1424a16b0(&seg, b, a, c, d, e, f);
}
}   // namespace f4m_14249e010

// @f4 0x14249e220
namespace f4m_14249e220 {
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
};

extern float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
extern const float DAT_142c48d68;

class BSPathingSpline {
public:
    BSPathingSpline()
    {
        c3.x = DAT_145c08da0; c3.y = DAT_145c08da4; c3.z = DAT_145c08da8;
        c2.x = DAT_145c08da0; c2.y = DAT_145c08da4; c2.z = DAT_145c08da8;
        c1.x = DAT_145c08da0; c1.y = DAT_145c08da4; c1.z = DAT_145c08da8;
        c0.x = DAT_145c08da0; c0.y = DAT_145c08da4; c0.z = DAT_145c08da8;
        SplineDelta.x = DAT_145c08da0; SplineDelta.y = DAT_145c08da4; SplineDelta.z = DAT_145c08da8;
        fOneOverDeltaSqrXYLength = DAT_142c48d68;
    }

    void SetKeys(const NiPoint3& arLocation1, const NiPoint3& arTangent1, const NiPoint3& arLocation2, const NiPoint3& arTangent2, bool ab3DSpace);
    void FindTangentAndAccelerationOnSpline(float afParameter, NiPoint3& arReturnTangent, NiPoint3& arReturnAcc) const;

    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

// One node of a path, 0x48 bytes; only the fields read here are modelled.
class BSPathingNode {
public:
    NiPoint3 Location;      // +0x00
    uint32_t unkc;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    NiPoint3 Tangent;       // +0x38
    float unk44;
};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class BSPathingNodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSPathingNode& operator[](uint32_t i) const { return ((BSPathingNode*)data)[i]; }
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    bool FindTangentAndAccelerationOnPath(float afCurrentParameter, NiPoint3A& arReturnTangent, NiPoint3A& arReturnAcceleration) const;

    uint8_t VirtualPathingNodes[0x80];      // +0x08 BSTSmallArray<BSVirtualPathingNode,2>
    int32_t iFirstLoadedVirtualNodeIndex;   // +0x88
    int32_t iLastLoadedVirtualNodeIndex;    // +0x8c
    BSPathingNodeArray CurrentPathingNodes; // +0x90
    float fGoalRadius;                      // +0xa8
    bool bIncompletePath;                   // +0xac
    bool bRequestGoalUnused;                // +0xad
};

// src: PC_PDB_2019 0x14249e220
bool BSPathingSolution::FindTangentAndAccelerationOnPath(float afCurrentParameter, NiPoint3A& arReturnTangent, NiPoint3A& arReturnAcceleration) const
{
    int iNode = (int)afCurrentParameter;
    if (iNode < (int)CurrentPathingNodes.size - 1) {
        BSPathingSpline spline;
        const BSPathingNode& kNode = CurrentPathingNodes[iNode];
        const BSPathingNode& kNext = CurrentPathingNodes[iNode + 1];
        spline.SetKeys(kNode.Location, kNode.Tangent, kNext.Location, kNext.Tangent, false);
        spline.FindTangentAndAccelerationOnSpline(afCurrentParameter - (float)iNode, arReturnTangent, arReturnAcceleration);
        return true;
    }
    return false;
}
}   // namespace f4m_14249e220

// @f4 0x14249e350
namespace f4m_14249e350 {
void FUN_1424a07f0();
void FUN_1424a0c20(unsigned __int64, void*, unsigned __int64, float, unsigned __int64, unsigned __int64);

void FUN_14249e350(unsigned __int64 auiArg0, unsigned __int64 auiArg1, float afArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_1424a0c20(auiArg0, FUN_1424a07f0, auiArg1, afArg2, auiArg3, auiArg4);
}
}   // namespace f4m_14249e350

// @f4 0x14249e380
namespace f4m_14249e380 {
void FUN_1424a0860();
void FUN_1424a0c20(unsigned __int64, void*, unsigned __int64, float, unsigned __int64, unsigned __int64);

void FUN_14249e380(unsigned __int64 auiArg0, unsigned __int64 auiArg1, float afArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_1424a0c20(auiArg0, FUN_1424a0860, auiArg1, afArg2, auiArg3, auiArg4);
}
}   // namespace f4m_14249e380
