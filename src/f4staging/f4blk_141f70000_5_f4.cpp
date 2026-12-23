// src/f4staging/f4blk_141f70000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f75200
namespace f4m_141f75200 {
// src: PC_PDB_2019 0x141f75200
// Havok/Physics/Constraint/Data/PointToPath/hkpLinearParametricCurve.cpp

class hkpParametricCurve : public hkReferencedObject
{
public:
    virtual hkpParametricCurve* clone() = 0;
};

class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
    hkpLinearParametricCurve();

    void addPoint(const hkVector4f& p);
    virtual hkpParametricCurve* clone();

    hkReal m_smoothingFactor;
    hkBool m_closedLoop;
    hkVector4f m_dirNotParallelToTangentAlongWholePath;
    hkArray<hkVector4f> m_points;
    hkArray<hkReal> m_distance;
};

hkpParametricCurve* hkpLinearParametricCurve::clone()
{
    hkpLinearParametricCurve* lpc = new hkpLinearParametricCurve();

    const int numPoints = m_points.getSize();
    for (int i = 0; i < numPoints; i++)
    {
        lpc->addPoint(m_points[i]);
    }

    lpc->m_closedLoop = m_closedLoop;
    lpc->m_dirNotParallelToTangentAlongWholePath.setXYZ_0(m_dirNotParallelToTangentAlongWholePath);
    lpc->m_distance = m_distance;
    lpc->m_smoothingFactor = m_smoothingFactor;

    return lpc;
}
}   // namespace f4m_141f75200
