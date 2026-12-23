// src/f4staging/f4blk_141c50000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x141c59ce0
namespace f4m_141c59ce0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

union NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    struct { float x, y, z; };
    __m128 v;
};

class BSGeometry {};
class BSTriShape : public BSGeometry {
public:
    char reserved[0x160];
    unsigned int TriangleCount;
    unsigned short VertexCount;
    char tail[8];
};

namespace BSRandom {
float Float0To1();
}

void FUN_141c5abf0(BSTriShape*, int, NiPoint3&, NiPoint3&);

class NiPSysMeshEmitter {
public:
    char reserved[0xe0];
    int m_eInitVelocityType;

protected:
    bool EmitFromSkinnedVertex(BSTriShape* pkGeomEmitter, NiPoint3& kPosition, NiPoint3& kVelocity);
};

// src: PC_PDB_2019 0x141c59ce0
bool NiPSysMeshEmitter::EmitFromSkinnedVertex(BSTriShape* pkGeomEmitter, NiPoint3& kPosition, NiPoint3& kVelocity)
{
    const float fRandom = BSRandom::Float0To1();
    const unsigned int uiCount = pkGeomEmitter->VertexCount - 1;
    const int iVertex = static_cast<int>(static_cast<float>(uiCount) * fRandom);

    NiPoint3 kVertex(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
    NiPoint3 kNormal(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
    FUN_141c5abf0(pkGeomEmitter, iVertex, kVertex, kNormal);

    kPosition = kVertex;

    if (m_eInitVelocityType == 0)
    {
        const float fLen = sqrtf(kVelocity.x * kVelocity.x + kVelocity.y * kVelocity.y + kVelocity.z * kVelocity.z);
        const __m128 scaled = _mm_mul_ps(_mm_set1_ps(fLen), kNormal.v);
        kVelocity.y = _mm_cvtss_f32(_mm_shuffle_ps(scaled, scaled, 0x55));
        kVelocity.x = _mm_cvtss_f32(scaled);
        kVelocity.z = _mm_cvtss_f32(_mm_shuffle_ps(scaled, scaled, 0xaa));
    }

    return true;
}
}   // namespace f4m_141c59ce0
