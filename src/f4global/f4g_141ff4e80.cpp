#define g_intVectorConstants DAT_142dcccf0
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141ff4e80
void hkcdPlanarGeometryPredicates::approximateEdgeDirection(PlaneParam planeA, PlaneParam planeB, hkIntVector& edgeDirectionOut) {
    hkInt64Vector4 nA, nB;
    planeA.getExactNormal(nA);
    planeB.getExactNormal(nB);
    hkInt128Vector4 vDir;
    vDir.setCross(nA, nB);
    hkInt128Vector4 vAbsDir;
    vAbsDir.setAbs<3>(vDir);
    const int z = vAbsDir.getIndexOfMaxComponent<3>();
    const int x = (1 << z) & 3;
    const int y = (1 << x) & 3;
    hkSimdInt<128> dx = vAbsDir.getComponent(x), dy = vAbsDir.getComponent(y), dz = vAbsDir.getComponent(z);
    hkSimdInt<128> gcdxz, gcdyz;
    gcdxz.setGreatestCommonDivisor(dx, dz);
    gcdyz.setGreatestCommonDivisor(dy, dz);
    hkInt128Vector4 vTop, vBot;
    vTop.set(vAbsDir.getComponent(x), vAbsDir.getComponent(z), vAbsDir.getComponent(y), vAbsDir.getComponent(z));
    vBot.set(gcdxz, gcdxz, gcdyz, gcdyz);
    vTop.setUnsignedDiv<3>(vTop, vBot);
    dx.setShiftLeft<28>(vTop.m_x);
    dy.setShiftLeft<28>(vTop.m_z);
    dx.setUnsignedDiv(dx, vTop.m_y);
    dy.setUnsignedDiv(dy, vTop.m_w);
    hkIntVector vEdgeDir;
    vEdgeDir.setComponent(x, dx.getWord<0>());
    vEdgeDir.setComponent(y, dy.getWord<0>());
    vEdgeDir.setComponent(z, 1 << 28);
    hkVector4fComparison flip;
    flip.setXor(vDir.lessZero(), vDir.getComponent(z).lessZero());
    edgeDirectionOut.setFlipSignS32(vEdgeDir, flip);
}
