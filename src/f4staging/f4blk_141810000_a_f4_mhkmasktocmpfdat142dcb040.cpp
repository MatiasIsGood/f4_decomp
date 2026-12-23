// src/f4staging/f4blk_141810000_a_f4_mhkmasktocmpfdat142dcb040.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142dcb040
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
extern "C" {
extern __declspec(align(16)) const int DAT_142dcb040[16 * 4];
}

// @f4 0x14181a3d0
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkVector4Comparison_maskToFirstIndex")
namespace f4m_14181a3d0 {


#define HK_MASKTOCMP_F DAT_142dcb040
#define hkVector4Comparison_maskToFirstIndex DAT_142dcab80
#undef hkVector4Comparison_maskToFirstIndex
#undef HK_MASKTOCMP_F


extern const char DAT_142dcb200[];
extern const char DAT_142dcb270[];
extern const char DAT_142dcb290[];

struct hkgpConvexHullImpl
{
    unsigned char m_beforeUid[0x1e8];
    hkUint32 m_uid;
    hkBool m_hasMassProperties;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    void getLocalInertia(hkTransformf& localFrame, hkVector4f& principalInertia) const;
    hkVector4f getMajorPlane() const;

private:
    hkgpConvexHullImpl* m_data;
};

// src: PC_PDB_2019 0x14181a3d0
hkVector4f hkgpConvexHull::getMajorPlane() const
{
    struct Workspace
    {
        // The error stream is destroyed before the inertia vector is needed.
        __declspec(align(16)) unsigned char phase[
            sizeof(hkErrStream) > sizeof(hkVector4f) ? sizeof(hkErrStream) : sizeof(hkVector4f)];
        hkTransformf localFrame;
        char message[512];
    } workspace;

    const hkgpConvexHullImpl* const data = m_data;
    if (!data->m_hasMassProperties) {
        hkErrStream* const stream = reinterpret_cast<hkErrStream*>(workspace.phase);
        new (stream) hkErrStream(workspace.message, sizeof(workspace.message));
        *stream << DAT_142dcb270 << data->m_uid << DAT_142dcb290;
        if (hkError::messageError(0x79f9d887, workspace.message, DAT_142dcb200, 366)) {
            __debugbreak();
        }
        stream->hkErrStream::~hkErrStream();
    }

    hkVector4f& principalInertia = *new (workspace.phase) hkVector4f;
    getLocalInertia(workspace.localFrame, principalInertia);
    const int axis = principalInertia.getIndexOfMinAbsComponent<3>();
    hkVector4f plane;
    const hkVector4f& column = workspace.localFrame.getColumn(axis);
    const __m128 normal = _mm_load_ps(reinterpret_cast<const float*>(&column.m_quad));
    _mm_store_si128(reinterpret_cast<__m128i*>(&plane.m_quad), _mm_castps_si128(normal));
    plane.setPlaneConstant(workspace.localFrame.getTranslation());
    return plane;
}
}   // namespace f4m_14181a3d0
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkVector4Comparison_maskToFirstIndex")
