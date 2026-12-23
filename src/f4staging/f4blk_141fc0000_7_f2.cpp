// src/f4staging/f4blk_141fc0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141fc7e30
namespace f4m_141fc7e30 {
void FUN_1414d7200(void* allocator, void* array, int32_t elementSize);
extern uint8_t DAT_14382a4d0[];

// A Havok-style array: data, size, and capacity with two flag bits on top.  src: modding community (hkArray)
template <class T>
struct HkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    int32_t GetCapacity() const { return capacityAndFlags & 0x3fffffff; }
    void PushBack(const T& value) {
        if (size == GetCapacity()) {
            FUN_1414d7200(DAT_14382a4d0, this, sizeof(T));
        }
        data[size++] = value;
    }
};

struct WeightedPairs {
    HkArray<float> weights;
    HkArray<int32_t> first;
    HkArray<int32_t> second;
};

// Appends the pair with its weight; zero weights are skipped.
void FUN_141fc7e30(WeightedPairs* pairs, int32_t first, int32_t second, float weight) {
    if (weight != 0.0f) {
        pairs->first.PushBack(first);
        pairs->second.PushBack(second);
        pairs->weights.PushBack(weight);
    }
}
}   // namespace f4m_141fc7e30
