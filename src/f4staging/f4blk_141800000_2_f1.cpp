// src/f4staging/f4blk_141800000_2_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141802530
namespace f4m_141802530 {
class hkFourTransposedPointsf
{
public:
    void setRotatedDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v);

private:
    hkVector4f m_vertices[3];
};

// src: PC_PDB_2019 0x141802530
void hkFourTransposedPointsf::setRotatedDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v)
{
    const hkVector4f& col0 = m.getColumn<0>();
    const hkVector4f& col1 = m.getColumn<1>();
    const hkVector4f& col2 = m.getColumn<2>();
    const hkVector4f& x = v.m_vertices[0];
    const hkVector4f& y = v.m_vertices[1];
    const hkVector4f& z = v.m_vertices[2];

    hkVector4f resultX;
    resultX.setMul(x, col0.getComponent<0>());
    resultX.addMul(col1.getComponent<0>(), y);
    resultX.addMul(col2.getComponent<0>(), z);

    hkVector4f resultY;
    resultY.setMul(x, col0.getComponent<1>());
    resultY.addMul(col1.getComponent<1>(), y);
    resultY.addMul(col2.getComponent<1>(), z);

    hkVector4f resultZ;
    resultZ.setMul(x, col0.getComponent<2>());
    resultZ.addMul(col1.getComponent<2>(), y);
    resultZ.addMul(col2.getComponent<2>(), z);

    m_vertices[0] = resultX;
    m_vertices[1] = resultY;
    m_vertices[2] = resultZ;
}
}   // namespace f4m_141802530

// @f4 0x1418029a0
namespace f4m_1418029a0 {
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
    void _setRotatedDir(hkMatrix3f const& m, hkFourTransposedPointsf const& v);
};

// src: PC_PDB_2019 0x1418029a0
void hkFourTransposedPointsf::_setRotatedDir(hkMatrix3f const& m, hkFourTransposedPointsf const& v)
{
    const hkVector4f& c0 = m.getColumn<0>();
    const hkVector4f& c1 = m.getColumn<1>();
    const hkVector4f& c2 = m.getColumn<2>();
    const hkVector4f& v0 = v.m_vertices[0];
    const hkVector4f& v1 = v.m_vertices[1];
    const hkVector4f& v2 = v.m_vertices[2];
    hkVector4f r0, r1, r2;
    r0.setMul(v0, c0.getComponent<0>());
    r0.addMul(v1, c1.getComponent<0>());
    r0.addMul(v2, c2.getComponent<0>());
    r1.setMul(v0, c0.getComponent<1>());
    r1.addMul(v1, c1.getComponent<1>());
    r1.addMul(v2, c2.getComponent<1>());
    r2.setMul(v0, c0.getComponent<2>());
    r2.addMul(v1, c1.getComponent<2>());
    r2.addMul(v2, c2.getComponent<2>());
    m_vertices[0] = r0;
    m_vertices[1] = r1;
    m_vertices[2] = r2;
}
}   // namespace f4m_1418029a0
