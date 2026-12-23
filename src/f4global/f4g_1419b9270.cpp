#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142de8d00
#include "hkPlanarPrelude.h"
// src: rebuilt from the listing and PDB layouts; logic per Havok 2014.1 hkVectorNf.h (isOk declaration) and hkVector4f::isOk/allEqual in the SDK math headers

extern const hkFloat32 DAT_142c4b194;   // 1e-5f
extern const hkUint32 DAT_142de8e00[4];   // hkVectorNf::s_zeroMask

hkBool hkVectorNf::isOk() const
{
    const int numVecs = getNumVectors();
    for (int i = 0; i < numVecs; i++)
    {
        if (!m_elements[i].isOk<4>())
        {
            return false;
        }
    }
    if (m_size & 3)
    {
        hkFloat32 epsilon = DAT_142c4b194;
        const hkVector4f& last = m_elements[numVecs - 1];
        hkVector4fComparison mask;
        mask.set((hkVector4ComparisonMask::Mask)DAT_142de8e00[m_size & 3]);
        hkVector4f masked;
        masked.setSelect(mask, last, hkVector4f::getZero());
        return masked.allEqual<4>(last, hkSimdFloat32::fromFloat(epsilon)) != 0;
    }
    return true;
}
