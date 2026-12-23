// src/f4staging/f4blk_140f60000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f631e0
namespace f4m_140f631e0 {
// A reference-counted object deleted through its virtual destructor.
class CountedRef {
public:
    virtual void* DeleteThis(uint32_t flags);
    volatile long refCount;
};

// A lookup result holding a counted reference.
struct LookupResult {
    ~LookupResult() {
        CountedRef* held = ref;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }

    uint64_t key;
    CountedRef* ref;
};

class ScoredActor {
public:
    LookupResult FUN_140dffd00(uint32_t mode);
    float FUN_14065fa90(const LookupResult& result, uint32_t mode);
};

// Scores actor against its own lookup result into score.
void FUN_140f631e0(void* unused1, void* unused2, void* unused3, ScoredActor* actor, float* score) {
    LookupResult result = actor->FUN_140dffd00(1);
    *score = actor->FUN_14065fa90(result, 1);
}
}   // namespace f4m_140f631e0
