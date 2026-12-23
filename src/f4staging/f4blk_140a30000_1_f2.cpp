// src/f4staging/f4blk_140a30000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a316d0
namespace f4m_140a316d0 {
// src: PDB 1.10.155 - 12-byte element, the middle float is the sort key.
struct HUDExplosiveIndicatorData
{
    float field0;
    float key;
    float field2;
};

struct ExplosiveIndicatorArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

namespace BSTArrayInternal
{
    void SwapElements(void* first, void* second, void* temp, unsigned int elementSize);
}

unsigned int FUN_140a316d0(ExplosiveIndicatorArray& arArray, const void* arFunctor,
                           unsigned int aiLowIndex, unsigned int aiHighIndex) // src: PC_PDB_2019 0x140a316d0
{
    (void)arFunctor;
    unsigned int low = aiLowIndex;
    const size_t pivotOffset = (size_t)low * sizeof(HUDExplosiveIndicatorData);
    HUDExplosiveIndicatorData* initialBuffer = static_cast<HUDExplosiveIndicatorData*>(arArray.data);
    unsigned int high = aiHighIndex;
    unsigned char temp[12];

    while (low < high)
    {
        HUDExplosiveIndicatorData* current = static_cast<HUDExplosiveIndicatorData*>(arArray.data);
        float* initialKeys = reinterpret_cast<float*>(reinterpret_cast<char*>(initialBuffer) + pivotOffset);
        float pivot = initialKeys[1];

        while (low < high)
        {
            const float upperKey = current[high].key;
            if (upperKey < pivot || upperKey == pivot)
                break;
            --high;
        }

        while (low < high && (current[low].key < pivot || current[low].key == pivot))
            ++low;

        if (low >= high)
            break;

        BSTArrayInternal::SwapElements(&current[low], &current[high], temp, 12u);
    }

    HUDExplosiveIndicatorData* finalBuffer = static_cast<HUDExplosiveIndicatorData*>(arArray.data);
    BSTArrayInternal::SwapElements(
        reinterpret_cast<char*>(finalBuffer) + pivotOffset,
        &finalBuffer[high], temp, 12u);
    return high;
}
}   // namespace f4m_140a316d0

// @f4 0x140a318f0
namespace f4m_140a318f0 {
struct HUDExplosiveIndicatorData {
    unsigned handle;
    float angle;
    float distance;

    bool operator==(const HUDExplosiveIndicatorData& other) const {
        return handle == other.handle && angle == other.angle && distance == other.distance;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
};

template <class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T& left, const U& right) const { return left == right; }
};

template <class T, class Compare, class A, class B>
bool CompareArrays(const BSTArray<T, A>&, const BSTArray<T, B>&, const Compare&);

template <>
// src: PC_PDB_2019 0x140a318f0
bool CompareArrays(const BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>& arArray,
                   const BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>& arOtherArray,
                   const ArrayEqualFunctor<HUDExplosiveIndicatorData, HUDExplosiveIndicatorData>& arFunctor)
{
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}
}   // namespace f4m_140a318f0
