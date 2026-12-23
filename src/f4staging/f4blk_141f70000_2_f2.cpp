// src/f4staging/f4blk_141f70000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141f72790
namespace f4m_141f72790 {
struct Object;

struct Object
{
	char pad00[0x58];
	float f58;
	float f5c;
	unsigned int u60;
};

extern char DAT_142ea63c0[];
extern char DAT_142ea6400[];
extern char DAT_142ea6440[];
extern char DAT_142ea6490[];
void FUN_1414b01e0(unsigned __int64, void*, float);

unsigned char FUN_141f72790(Object* apThis, void*, unsigned __int64 auiArg2)
{
	float v0 = apThis->f58;
	if (v0 < 0.0f)
	{
	FUN_1414b01e0(auiArg2, DAT_142ea63c0, 0.0f);
	return 0;
	}
	float v1 = apThis->f5c;
	if (v1 < 0.0f)
	{
	FUN_1414b01e0(auiArg2, DAT_142ea6400, 0.0f);
	return 0;
	}
	if (v0 > v1)
	{
	FUN_1414b01e0(auiArg2, DAT_142ea6440, 0.0f);
	return 0;
	}
	if (apThis->u60 == 0xffffffff)
	{
	FUN_1414b01e0(auiArg2, DAT_142ea6490, 0.0f);
	return 0;
	}
	return 1;
}
}   // namespace f4m_141f72790

// @f4 0x141f72820
namespace f4m_141f72820 {
class BSRandomAlarmModifier;
class hkbContext;
class BSRandomAlarmModifier {
public:
    virtual void update(hkbContext const & context, float timestep);
protected:
    float ChooseNewRandomNumber(hkbContext const &);
};

void FUN_14164a090(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x141f72820
void BSRandomAlarmModifier::update(hkbContext const & context, float timestep)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&context;
    int v1;
    int64_t *v2;
    uint64_t v3;
    uint8_t *this_00;
    float v4;
    struct { int f0 [2]; uint64_t f1; uint8_t *f2; } m_s38;

    v4 = *(float *)(self + 0x74) - timestep;
    if ((0.0f <= v4) || (*(float *)(self + 0x74) < 0.0f)) {
        *(float *)(self + 0x74) = v4;
        return;
    }
    v1 = *(int *)(self + 0x60);
    if (v1 != -1) {
        this_00 = *(uint8_t **)(a1 + 0x20);
        v2 = *(int64_t **)(*(int64_t *)(a1 + 0x10) + 0xf0);
        if (this_00 == (uint8_t *)0x0) {
            this_00 = *(uint8_t **)(*(int64_t *)a1 + 0xb8);
        }
        m_s38.f1 = *(uint64_t *)(self + 0x68);
        m_s38.f0[0] = v1;
        m_s38.f2 = self;
        if (v2 != (int64_t *)0x0) {
            v3 = (*(uint64_t (**)(int64_t *, int))(*v2 + 0x20))(v2,v1);
            m_s38.f0[0] = (int)v3;
        }
        FUN_14164a090(this_00,(uint8_t *)m_s38.f0);
    }
    if (self[0x70] != (uint8_t)0x0) {
        v4 = ((BSRandomAlarmModifier *)(self))->ChooseNewRandomNumber(*(hkbContext const *)(a1));
        *(float *)(self + 0x74) = v4;
        return;
    }
    *(float *)(self + 0x74) = v4;
    return;
}
}   // namespace f4m_141f72820
