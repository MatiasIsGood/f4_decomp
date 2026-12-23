// src/f4staging/f4blk_141840000_7_o2_mhkmasktocmpfdat142dcb6d0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142dcb6d0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141847080
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141847080 {
#define HK_MASKTOCMP_F DAT_142dcb6d0
struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;
    void getAabb(int index, hkAabb* __restrict aabb) const;
};
// src: PC_PDB_2019 0x141847080
void hkcdFourAabb::getAabb(int index, hkAabb* __restrict aabb) const {
    aabb->m_min.set(m_lx.getComponent(index), m_ly.getComponent(index), m_lz.getComponent(index), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    aabb->m_max.set(m_hx.getComponent(index), m_hy.getComponent(index), m_hz.getComponent(index), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
}

}   // namespace f4m_141847080
#pragma pop_macro("HK_MASKTOCMP_F")
