// src/f4staging/f4blk_141150000_6_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411566b0
namespace f4m_1411566b0 {
struct CombatBehaviorPerchAttack
{
    void** vtable;
    long refCount;
};

struct CombatBehaviorStackEntry
{
    CombatBehaviorPerchAttack* first;
    CombatBehaviorPerchAttack* second;
};

class CombatBehaviorStack
{
public:
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void Deallocate();
};

// src: PC_PDB_2019 0x1411566b0
void CombatBehaviorStack::Deallocate()
{
    uint32_t offset = uiSize - 0x20;
    CombatBehaviorStack* self = this;
    CombatBehaviorStackEntry* entry = (CombatBehaviorStackEntry*)(pBuffer + offset);

    CombatBehaviorPerchAttack* second = entry->second;
    if (second != 0 && _InterlockedDecrement(&second->refCount) == 0)
    {
        void** vtable = second->vtable;
        ((void (__stdcall *)(CombatBehaviorPerchAttack*))vtable[1])(second);
    }

    CombatBehaviorPerchAttack* first = entry->first;
    if (first != 0 && _InterlockedDecrement(&first->refCount) == 0)
    {
        void** vtable = first->vtable;
        ((void (__stdcall *)(CombatBehaviorPerchAttack*))vtable[1])(first);
    }

    self->uiSize += 0xffffffe0;
    char pad[8];
    pad[0] = 0;
}
}   // namespace f4m_1411566b0
