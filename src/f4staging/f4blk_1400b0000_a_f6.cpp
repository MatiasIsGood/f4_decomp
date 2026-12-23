// src/f4staging/f4blk_1400b0000_a_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400ba180
namespace f4m_1400ba180 {
class TESForm;
class ExtraLinkedRef;

struct RemoveLinkedReference
{
    ExtraLinkedRef* pLinkedRef;
    TESForm** ppOwner;
};

RemoveLinkedReference* FUN_1400c96b0(RemoveLinkedReference* apThis, ExtraLinkedRef* apLinkedRef, TESForm** appOwner);

class LinkedReferenceArray
{
public:
    void ConditionalRemove(const RemoveLinkedReference& arFunctor, bool abCompact);

    uint8_t unk00[0x20];
};

class ExtraLinkedRef
{
public:
    void InitItem(TESForm* apOwner);

    uint8_t unk00[0x18];
    LinkedReferenceArray LinkedRefsA;
    bool bTransientRefs;
};

// src: PC_PDB_2019 0x1400ba180
void ExtraLinkedRef::InitItem(TESForm* apOwner)
{
    uint32_t uiUnused = 0;
    RemoveLinkedReference kFunctor;
    LinkedRefsA.ConditionalRemove(*FUN_1400c96b0(&kFunctor, this, &apOwner), true);
}
}   // namespace f4m_1400ba180
