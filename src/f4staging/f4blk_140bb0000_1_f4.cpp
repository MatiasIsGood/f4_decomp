// src/f4staging/f4blk_140bb0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140bb1e00
namespace f4m_140bb1e00 {
class BGSConstructibleObject;
class TESBoundObject;
class TESForm;
class BGSPerk;
namespace BGSMod { namespace Attachment { class Mod; } }
struct BGSTypedFormValuePair { union SharedVal; };
template<class A, class B> struct BSTTuple;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        union {
            BGSMod::Attachment::Mod* pMod;
            TESBoundObject* pObj;
        };
        const BGSConstructibleObject* pRecipe;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned>, BSTArrayHeapAllocator> RequiredPerksA;
        unsigned char cRank;
        unsigned char Index;

        void FUN_140bebaa0(BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char, unsigned char);

        ModChoiceData(BGSConstructibleObject* recipe, BGSMod::Attachment::Mod* mod,
                      unsigned char rank, unsigned char index)
        {
            FUN_140bebaa0(recipe, mod, rank, index);
        }
    };
};

template<> template<>
// src: PC_PDB_2019 0x140bb1e00
void BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::ConstructItems<
    BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char, unsigned char>(
    unsigned aiStartIndex, unsigned aiCount, BGSConstructibleObject* aP0,
    BGSMod::Attachment::Mod* aP1, unsigned char aP2, unsigned char aP3)
{
    typedef WorkbenchMenuBase::ModChoiceData ModChoiceData;
    ModChoiceData* next = static_cast<ModChoiceData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ModChoiceData(aP0, aP1, aP2, aP3);
}
}   // namespace f4m_140bb1e00
