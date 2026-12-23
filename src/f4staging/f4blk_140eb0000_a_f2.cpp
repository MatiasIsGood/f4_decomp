// src/f4staging/f4blk_140eb0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140eba310
namespace f4m_140eba310 {
// src: PC_PDB_2019 0x140eba310

extern float DAT_14372fae8;

class PlayerCharacter
{
public:
	char pad[0xd48];
	float VATSCriticalCharge;

	void SetVATSCriticalCharge(float afCharge);
};

void PlayerCharacter::SetVATSCriticalCharge(float afCharge)
{
	float fMaxCharge = DAT_14372fae8;

	if (afCharge > fMaxCharge)
	{
		afCharge = fMaxCharge;
	}
	else if (afCharge < 0.0f)
	{
		afCharge = 0.0f;
	}

	VATSCriticalCharge = afCharge;
}
}   // namespace f4m_140eba310

// @f4 0x140eba430
namespace f4m_140eba430 {
extern "C" {
extern int DAT_143796258;
extern void* DAT_1458d0ac0;
extern float DAT_142d458b8;

void FUN_140560d00(int index, void* entity, float* value);
float FUN_140d1dc90(void* global);
float FUN_140d1dba0(void* global);
void FUN_140ec9fb0(void* out, uint32_t* value, float amount);
}

struct Entity_140eba430
{
    uint8_t unk00[0xdb0];
    uint32_t unkdb0;
};

void FUN_140eba430(Entity_140eba430* entity, uint32_t* input)
{
    float raw = (float)DAT_143796258;
    float limit = raw < 0.0f ? 0.0f : raw;

    FUN_140560d00(0x7f, entity, &limit);

    void* global = DAT_1458d0ac0;
    uint32_t value = *input;
    float scaled = FUN_140d1dc90(global) * limit * DAT_142d458b8;
    float result = FUN_140d1dba0(global) + scaled;
    FUN_140ec9fb0(&entity->unkdb0, &value, result);
}
}   // namespace f4m_140eba430
