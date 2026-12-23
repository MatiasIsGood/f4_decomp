// src/f4staging/f4blk_141be0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141bed720
namespace f4m_141bed720 {
class NiBoundingVolume
{
public:
    char pad[8];
};

class NiCapsuleBV
{
public:
    // src: PC_PDB_2019 0x141bed720
    static bool CapsuleCapsuleFindIntersect(float fTime,
                                           const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                           const NiBoundingVolume& kABV1, const NiPoint3& kV1,
                                           float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
                                           NiPoint3& kNormal0, NiPoint3& kNormal1);
};

class NiIntersectorStorage
{
public:
    char data[0x60];
};

extern "C" {
void FUN_141bfe440(void* pThis, const NiBoundingVolume& cap0, const NiBoundingVolume& cap1,
                   float fTime, float tolerance0, float tolerance1, int maxIterations);
void FUN_141bfbcc0(void* pThis, const NiPoint3& v0, const NiPoint3& v1);
float FUN_141bfbf20(void* pThis);
int FUN_141bfbf10(void* pThis);
const NiPoint3* FUN_141bfbf30(void* pThis);
const NiPoint3* FUN_141bfbf40(void* pThis);
void FUN_141bfbc90(void* pThis);
}

// src: PC_PDB_2019 0x141bed720
bool NiCapsuleBV::CapsuleCapsuleFindIntersect(float fTime,
                                             const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                             const NiBoundingVolume& kABV1, const NiPoint3& kV1,
                                             float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
                                             NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    NiIntersectorStorage intersector;
    FUN_141bfe440(&intersector, kABV0, kABV1, fTime, 0.001f, 0.0001f, 32);
    FUN_141bfbcc0(&intersector, kV0, kV1);
    fIntrTime = FUN_141bfbf20(&intersector);
    bool found;
    if (FUN_141bfbf10(&intersector) == 3 || FUN_141bfbf10(&intersector) == 2)
    {
        const NiPoint3* contactPoint = FUN_141bfbf30(&intersector);
        kIntrPt = *contactPoint;
        if (bCalcNormals)
        {
            const NiPoint3& normal = *FUN_141bfbf40(&intersector);
            kNormal0.x = normal.x;
            const float x = kNormal0.x;
            kNormal0.y = normal.y;
            const float z = normal.z;
            const float y = kNormal0.y;
            kNormal0.z = z;
            NiPoint3 negated = { -x, -y, -z };
            kNormal1 = negated;
        }
        found = true;
    }
    else
        found = false;
    FUN_141bfbc90(&intersector);
    return found;
}
}   // namespace f4m_141bed720

// @f4 0x141bedfa0
namespace f4m_141bedfa0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Pt_141bedfa0
{
    Pt_141bedfa0() : x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8) {}
    float x, y, z;
};

class NiCapsuleBV
{
public:
    NiCapsuleBV(const NiCapsuleBV& other);
    virtual ~NiCapsuleBV();
    void FUN_141bee2e0();

    uint32_t f08, f0c, f10, f14, f18, f1c, f20;
    Pt_141bedfa0 a;
    Pt_141bedfa0 b;
    uint32_t f3c;
};


NiCapsuleBV::NiCapsuleBV(const NiCapsuleBV& other)
{
    f3c = 0;
    f08 = other.f08;
    f0c = other.f0c;
    f10 = other.f10;
    f14 = other.f14;
    f18 = other.f18;
    f1c = other.f1c;
    f20 = other.f20;
    f3c = other.f3c;
    this->FUN_141bee2e0();
}
}   // namespace f4m_141bedfa0
