#include "f4_common.h"

// src: RTTI (the vftable named in the listing)
class CombatBehaviorChargePast;

extern uint32_t DAT_1438cce00;   // MemoryManager::FlagsMemoryManager

class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t arg, bool zero);
};

extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, uint32_t* flags);   // MemoryManager::UpdateInitState
void FUN_1410cb900(void* object);

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

template <class Behavior, class Flag>
class CombatBehaviorTreeNodeObject1
{
public:
    CombatBehaviorTreeNodeObject1() {}
    virtual void Unknown();

    uint8_t unknown[0x20];
    uint8_t flag;
};

template <class Behavior, class Flag>
void CombatBehaviorTreeNodeObject1<Behavior, Flag>::Unknown() {}

CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>* FUN_140858130(uint8_t* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>* node =
        (CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>*)
            DAT_1438cc980.Allocate(sizeof(CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>), 0, false);
    if (node)
    {
        FUN_1410cb900(node);
        new (node) CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>();
        node->flag = *source;
        return node;
    }
    return node;
}
