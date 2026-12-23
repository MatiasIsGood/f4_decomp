// src/f4staging/f4blk_140e60000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140e668d0
namespace f4m_140e668d0 {
namespace AnimationSpeedInformationTypes {
    struct AnimationStateAdjustment {
        const char* state;
        union { float speed; unsigned index; } adjustment;
        bool useSpeed;
        bool relative;

        bool operator==(const AnimationStateAdjustment& rhs) const {
            return state == rhs.state && relative == rhs.relative && useSpeed == rhs.useSpeed &&
                (useSpeed ? adjustment.speed == rhs.adjustment.speed : adjustment.index == rhs.adjustment.index);
        }
    };
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(const T& lhs, const U& rhs) const { return lhs == rhs; }
};

template<class T, class F, class A, class U>
unsigned Find(const BSTArray<T,A>&, const U&, unsigned, const F&);

typedef AnimationSpeedInformationTypes::AnimationStateAdjustment Adjustment;
typedef ArrayEqualFunctor<Adjustment, Adjustment> Equal;
template<>
// src: PC_PDB_2019 0x140e668d0
unsigned Find<Adjustment, Equal, BSTArrayHeapAllocator, Adjustment>(
    const BSTArray<Adjustment, BSTArrayHeapAllocator>& arArray, const Adjustment& arValue,
    unsigned aiStartIndex, const Equal& arFunctor)
{
    unsigned found = -1;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == -1; ++i) {
        if (arFunctor(static_cast<const Adjustment*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_140e668d0
