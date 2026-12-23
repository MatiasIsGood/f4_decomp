// src/f4staging/f4blk_140e60000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140e6b980
namespace f4m_140e6b980 {

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140e6b980Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pooled string.  src: f4decomp_symbols.json (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    const char* pData;
};

namespace AnimationSpeedInformationTypes {

// One adjustment of an animation state's speed.  src: PC_PDB_2019 AnimationSpeedInformationTypes::AnimationStateAdjustment
struct AnimationStateAdjustment {
    // The value the adjustment holds.
    union Variable {
        float fValue;
        uint32_t uiValue;
    };

    BSFixedString AdjustmentName;
    Variable AdjustmentVariable;
    bool bUseFloat;
    bool bIsVariable;
};

} // namespace AnimationSpeedInformationTypes

// BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140e6b980
class Unknown140e6b980 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Add: appends a copy of aValue and returns its index.  src: PC_PDB_2019 0x140e6b980
    uint32_t FUN_140e6b980(const AnimationSpeedInformationTypes::AnimationStateAdjustment& aValue);
};

uint32_t Unknown140e6b980::FUN_140e6b980(const AnimationSpeedInformationTypes::AnimationStateAdjustment& aValue)
{
    Unknown140e6b980Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(AnimationSpeedInformationTypes::AnimationStateAdjustment));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        AnimationSpeedInformationTypes::AnimationStateAdjustment* slot = static_cast<AnimationSpeedInformationTypes::AnimationStateAdjustment*>(data) + index;
        if (slot) {
            new (slot) AnimationSpeedInformationTypes::AnimationStateAdjustment(aValue);
        }
    }
    return index;
}
}   // namespace f4m_140e6b980
