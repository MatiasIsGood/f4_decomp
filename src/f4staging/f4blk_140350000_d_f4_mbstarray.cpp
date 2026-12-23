// src/f4staging/f4blk_140350000_d_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14035deb0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14035deb0 {
#define BSTARRAY_SPECIAL_MEMBERS

void FUN_1403694a0(void* a, void* b, void* c);
bool FUN_140369ab0(void* a, void* b, void* c);

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void push_back(const T& val) {
        uint32_t idx = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(T));
        T* dst = (T*)data + idx;
        if (dst) {
            *dst = val;
        }
    }
};

namespace BGSCombinedCellGeometryDB {

struct CDXInfoKey {
    uint64_t a;
    uint64_t b;
};

struct LoadTask {
    uint8_t pad0[0x100];
    BSTArray<uint32_t> refrKeys;
    uint8_t pad1[0x1c];
    uint32_t cellId;
};

struct CDX {
    uint8_t pad0[0x18];
    uint8_t Tr;

    void FUN_14035deb0(void* aCursor, const CDXInfoKey& aCellKey, LoadTask* apTask);
};

void CDX::FUN_14035deb0(void* aCursor, const CDXInfoKey& aCellKey, LoadTask* apTask)
{
    if (apTask->refrKeys.size == 0) {
        uint64_t keyPrefix = (aCellKey.a & 0xffffffffffffff86ULL) | 6;
        CDXInfoKey workingKey;
        {
            CDXInfoKey startRefrKey;
            startRefrKey.b = 0;
            workingKey.a = 0;
            workingKey.b = 0;
            startRefrKey.a = keyPrefix;
            FUN_1403694a0(&Tr, aCursor, &startRefrKey);
        }
        if (FUN_140369ab0(&Tr, aCursor, &workingKey) && workingKey.a == keyPrefix) {
            uint32_t prev = apTask->cellId & 0xff000000;
            apTask->cellId = (uint32_t)(workingKey.b >> 32);
            *((uint8_t*)&apTask->cellId + 3) = 0;
            apTask->cellId |= prev;
            do {
                apTask->refrKeys.push_back((uint32_t)workingKey.b);
            } while (FUN_140369ab0(&Tr, aCursor, &workingKey) && workingKey.a == keyPrefix);
        }
    }
}

}
}   // namespace f4m_14035deb0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
