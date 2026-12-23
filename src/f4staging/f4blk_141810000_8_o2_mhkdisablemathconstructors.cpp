// src/f4staging/f4blk_141810000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141818cc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141818cc0 {
// src: PC_PDB_2019 0x141818cc0 (hkgpConvexHull::isVertexUsed, hkgpconvexhull.cpp:1904-1911 per the PDB line map);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:260
// 0.5 splat constant bound as DAT_143828570 (shared game constant); int conversion is hkIntVector::setConvertF32toS32 (2014 SDK hkSseIntVector.inl:1289-1299)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern const hkVector4f DAT_143828570;
struct hkgpConvexHullImpl
{
    struct Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
    char m_pad0[0x30];
    Vertex* m_first;
    char m_pad1[0x110 - 0x38];
    hkVector4f m_origin;
    hkVector4f m_scale;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkBool isVertexUsed(const hkVector4f& point) const;
    hkgpConvexHullImpl* m_data;
};

hkBool hkgpConvexHull::isVertexUsed(const hkVector4f& point) const
{
    hkgpConvexHullImpl::Vertex x;
    const hkgpConvexHullImpl* h = m_data;
    hkVector4f t;
    t.setSub(point, h->m_origin);
    t.mul(h->m_scale);
    hkVector4f hi; hi.setAll(8191.0f);
    hkVector4f lo; lo.setAll(-8192.0f);
    t.setSelect(t.less(hi), t, hi);
    t.setMax(lo, t);
    hkVector4f zero; zero.setZero();
    hkVector4fComparison neg = t.less(zero);
    hkVector4f up = t;
    t.sub(DAT_143828570);
    up.add(DAT_143828570);
    t.setSelect(neg, t, up);
    hkIntVector iv;
    iv.setConvertF32toS32(t);
    iv.store<3>((hkUint32*)x.m_x);
    for (const hkgpConvexHullImpl::Vertex* v = h->m_first; v; v = v->m_next)
    {
        if (x.m_x[0] == v->m_x[0] && x.m_x[1] == v->m_x[1])
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141818cc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
