#define hkSse_signMask DAT_142db9e00
#define hkSse_floatOne DAT_142db9e80
#define hkSse_intOne DAT_142db9ec0
#define hkSse_fourOverPi DAT_142db9e40
#define hkSse_DP1 DAT_142db9e50
#define hkSse_DP2 DAT_142db9e60
#define hkSse_DP3 DAT_142db9e70
#define hkSse_cosCoeff0 DAT_142db9dd0
#define hkSse_cosCoeff1 DAT_142db9de0
#define hkSse_cosCoeff2 DAT_142db9df0
#define hkSse_sinCoeff0 DAT_142db9da0
#define hkSse_sinCoeff1 DAT_142db9db0
#define hkSse_sinCoeff2 DAT_142db9dc0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#include "hkPlanarPrelude.h"


namespace __hkMatrix4UtilAlgo { hkResult setInverse(const hkMatrix4f&, hkMatrix4f&, const hkSimdFloat32&); }
struct hkgpTriangulatorBase {
    struct VertexBase;
    struct TriangleBase;
    template<typename Allocator> struct DefaultEdgeData;
    template<typename EdgeData, typename Allocator> struct SparseEdgeDataPolicy;
};

template<class Allocator, class Vertex, class Triangle, class Edge, class Policy, int A, int B, int C, int D>
class hkgpTriangulatorType {
    char m_topology[0xc70];
    int m_margin;
    hkMatrix4f m_localToWorld, m_worldToLocal;
public:
    void reset(bool);
    void setDomain(const hkVector4f&, const hkVector4f&, float, bool);
};
typedef hkContainerHeapAllocator Alloc;
typedef hkgpTriangulatorBase Base;
typedef Base::DefaultEdgeData<Alloc> EdgeData;
typedef hkgpTriangulatorType<Alloc, Base::VertexBase, Base::TriangleBase, EdgeData, Base::SparseEdgeDataPolicy<EdgeData, Alloc>, -1, 4, 15, 0> Triangulator;

// src: PC_PDB_2019 0x141976ae0
template<> void Triangulator::setDomain(const hkVector4f& dmin, const hkVector4f& dmax, float angle, bool margin) {
    m_margin = margin ? 1 : 0;
    hkSimdFloat32 invExt;
    invExt.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(hkSimdFloat32::fromInt32(32767 - m_margin * 2));
    hkVector4f size;
    hkSimdFloat32 sine, cosine;
    hkVector4UtilImpl<float>::sinCos(hkSimdFloat32::fromFloat(angle), sine, cosine);
    size.setSub(dmax, dmin);
    size.mul(invExt);
    hkSimdFloat32 zero; zero.setZero();
    m_localToWorld.setIdentity();
    m_localToWorld.getColumn(0).set(cosine * size.getComponent<0>(), -sine * size.getComponent<0>(), zero, zero);
    m_localToWorld.getColumn(1).set(sine * size.getComponent<1>(), cosine * size.getComponent<1>(), zero, zero);
    m_localToWorld.getColumn(3).setSelect<hkVector4ComparisonMask::MASK_XY>(dmin, hkVector4f::getConstant<HK_QUADREAL_0001>());
    __hkMatrix4UtilAlgo::setInverse(m_localToWorld, m_worldToLocal, zero);
    reset(true);
}
