// src/f4staging/f4blk_1427c0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427cfd50
namespace f4m_1427cfd50 {
class NiColor {
public:
    float r, g, b;
    bool operator==(const NiColor& other) const {
        return r == other.r && g == other.g && b == other.b;
    }
};

template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(const T& value, const U& element) const { return value == element; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

template<class T, class Functor, class Allocator, class U>
unsigned Find(const BSTArray<T, Allocator>&, const U&, unsigned, const Functor&);

template<>
// src: PC_PDB_2019 0x1427cfd50
unsigned Find<NiColor, ArrayEqualFunctor<NiColor, NiColor>, BSTArrayHeapAllocator, NiColor>(
    const BSTArray<NiColor, BSTArrayHeapAllocator>& arArray, const NiColor& arValue,
    unsigned aiStartIndex, const ArrayEqualFunctor<NiColor, NiColor>& arFunctor)
{
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_1427cfd50
