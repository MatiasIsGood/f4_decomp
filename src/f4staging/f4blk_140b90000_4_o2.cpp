// src/f4staging/f4blk_140b90000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b94e10
namespace f4m_140b94e10 {
struct Local18;
struct Type_145aa4388;

struct Local18
{
	void* p0;
};

struct Member738_Type_145aa4388
{
	char data[0x8];
};

struct Type_145aa4388
{
	char pad00[0x738];
	Member738_Type_145aa4388 k738;
};

extern Type_145aa4388* DAT_145aa4388;
void FUN_140b97090(void*, void*);

void FUN_140b94e10(void*, unsigned int auiArg1)
{
	Local18 kLocal18;
	kLocal18.p0 = &auiArg1;
	FUN_140b97090(&DAT_145aa4388->k738, &kLocal18);
}
}   // namespace f4m_140b94e10

// @f4 0x140b94e50
namespace f4m_140b94e50 {
bool FUN_140cbce70(uint32_t mode);

struct MenuState {
    uint8_t unk00[0x1a8];
    uint32_t pendingCount;
    uint8_t unk1ac[0x1a];
    bool busy;
    bool locked;
};

extern MenuState* DAT_1459d9dd0;

struct MenuOwner {
    bool FUN_140b94e50();

    uint8_t unk00[0x248];
    uint8_t openCount;
};

// True when no menu blocks the action.
bool MenuOwner::FUN_140b94e50() {
    return !FUN_140cbce70(1) && !(openCount > 0) && !DAT_1459d9dd0->busy && !DAT_1459d9dd0->locked && !DAT_1459d9dd0->pendingCount;
}
}   // namespace f4m_140b94e50
