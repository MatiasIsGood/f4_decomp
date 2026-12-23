// src/f4staging/f4blk_1419a0000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419a31e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1419a31e0 {
// src: PC_PDB_2019 0x1419a31e0

extern "C" __declspec(align(16)) const int32_t DAT_142e869e0[16 * 4];
#define HK_MASKTOCMP_F DAT_142e869e0
#define HK_DISABLE_MATH_CONSTRUCTORS

// Real name: hkMxQuaternionf<4>::setMulQ(const hkMxQuaternionf<4>& p, const hkMxQuaternionf<4>& q)
// (?setMulQ@?$hkMxQuaternionf@$03@@QEAAXAEBV1@0@Z), the header template's body (setMulQH<4> inlined).
// `template void hkMxQuaternionf<4>::setMulQ(...)` compiles to exactly these 474 bytes, but the build also
// emits its inlinee setMulQH<4> (twin 0x1419a08f0) at the same size, so f4check cannot tell the target apart.
// It is therefore written under its placeholder name with `this` as the first parameter and the member's body.
void FUN_1419a31e0(hkMxQuaternionf<4>* pThis, const hkMxQuaternionf<4>& p, const hkMxQuaternionf<4>& q)
{
	hkMxQuaternionf_Implementation::setMulQH<4>( (hkQuaternionf*)pThis->m_vec.v, (const hkQuaternionf*)p.m_vec.v, (const hkQuaternionf*)q.m_vec.v);
}
}   // namespace f4m_1419a31e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
