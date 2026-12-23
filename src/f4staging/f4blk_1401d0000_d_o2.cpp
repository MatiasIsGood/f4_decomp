// src/f4staging/f4blk_1401d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1401ddeb0
namespace f4m_1401ddeb0 {
// The cell.  src: PC_PDB_2019
class TESObjectCELL
{
public:
    float GetDistanceFromPoint(const NiPoint3& point);
};

// The reference point holder.  src: reasoned
struct PointHolder
{
    char pad000[0x8b8];
    NiPoint3 m_point;   // 0x8b8
};
extern "C" PointHolder* DAT_145aa4388;

// src: reasoned 0x1401ddeb0
int FUN_1401ddeb0(TESObjectCELL* apCell1, TESObjectCELL* apCell2)
{
    PointHolder* holder = DAT_145aa4388;
    float d1 = apCell1->GetDistanceFromPoint(holder->m_point);
    float d2 = apCell2->GetDistanceFromPoint(holder->m_point);
    return (d2 > d1) ? 1 : -1;
}
}   // namespace f4m_1401ddeb0
