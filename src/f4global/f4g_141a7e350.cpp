#include "f4_common.h"
#define g_vectordConstants DAT_1438287f0
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141a7e350
hkBool32 hkMatrix4d::isAffineTransformation() const
{
    hkVector4d row;
    getRow<3>(row);
    return row.equal(hkVector4d::getConstant<HK_QUADREAL_0001>()).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}
