#define g_vectorfConstants DAT_143828450
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x1416542e0
void setTransformedPosWithScale(hkVector4f& output, const hkQsTransformf& transform, hkVector4fParameter point)
{
    hkVector4f scaled;
    scaled.load<4, HK_IO_SIMD_ALIGNED>(&point(0));
    scaled.mul(transform.getScale());
    hkVector4f rotated;
    rotated._setRotatedDir(transform.getRotation(), scaled);
    output.setAdd(transform.getTranslation(), rotated);
}
