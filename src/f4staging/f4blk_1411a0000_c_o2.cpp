// src/f4staging/f4blk_1411a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1411ac0d0
namespace f4m_1411ac0d0 {
// CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicySearchWander,
// CombatPathingSearchPolicyStandard>, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>
extern char DAT_142d77508;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1411ac0d0
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1411ac0d0
{
    void* vtbl;
    Owner_FUN_1411ac0d0* owner;
};

struct Search_FUN_1411ac0d0
{
    void* vtbl;
};

void FUN_1411a2050(void* memory, PathBuilder_FUN_1411ac0d0* builder, Owner_FUN_1411ac0d0** owner);
Search_FUN_1411ac0d0* FUN_1411a2110(void* memory, PathBuilder_FUN_1411ac0d0* builder, Owner_FUN_1411ac0d0** owner);

Search_FUN_1411ac0d0* FUN_1411ac0d0(PathBuilder_FUN_1411ac0d0* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x218, 0, false);
            if (memory)
                return FUN_1411a2110(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_1411ac0d0* search = (Search_FUN_1411ac0d0*)FUN_141b0efd0(&DAT_1438cc980, 0x220, 0, false);
            if (search)
            {
                FUN_1411a2050(search, self, &self->owner);
                search->vtbl = &DAT_142d77508;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1411ac0d0
