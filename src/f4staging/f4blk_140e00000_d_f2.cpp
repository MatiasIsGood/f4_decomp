// src/f4staging/f4blk_140e00000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x140e0d710
namespace f4m_140e0d710 {
class ActorKnowledge
{
public:
    float GetDamagePerSecond();  // src: PC_PDB_2019 0x140e0d710
protected:
    float CalculateDamagePerSecond();  // src: PC_PDB_2019 0x140f5df50
private:
    char pad0[0x20];
    float fDamagePerSecond;
};

float ActorKnowledge::GetDamagePerSecond()
{
    float result = this->fDamagePerSecond;
    if (result == -FLT_MAX)
        return this->CalculateDamagePerSecond();
    return result;
}
}   // namespace f4m_140e0d710
