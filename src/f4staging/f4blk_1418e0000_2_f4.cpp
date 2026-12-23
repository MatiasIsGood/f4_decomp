// src/f4staging/f4blk_1418e0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418e2470
namespace f4m_1418e2470 {
struct __declspec(novtable) hkStringData1418e2470 : public hkReferencedObject {
    hkArray<hkStringPtr> m_a;
    hkArray<hkStringPtr> m_b;
    hkArray<hkStringPtr> m_c;
    hkArray<hkStringPtr> m_d;
    hkStringPtr m_s0;
    hkStringPtr m_s1;
    hkStringPtr m_s2;
    hkStringPtr m_s3;
    hkStringPtr m_s4;
    hkStringPtr m_s5;
    virtual ~hkStringData1418e2470();
};

hkStringData1418e2470::~hkStringData1418e2470() {}
}   // namespace f4m_1418e2470
