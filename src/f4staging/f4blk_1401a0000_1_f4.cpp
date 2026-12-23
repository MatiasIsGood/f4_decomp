// src/f4staging/f4blk_1401a0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1401a1e60
namespace f4m_1401a1e60 {
class ScrapHeap;
extern void FUN_141b10fc0(BSTArrayBase*);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class ClipGeneratorData;
class BoundAnimationData;
namespace AnimationSystemUtils {
    struct UtilsClipData;
}
extern void FUN_1407ff8b0(AnimationSystemUtils::UtilsClipData*);
namespace AnimationSystemUtils {
    struct UtilsClipData {
        const ClipGeneratorData* pClipData;
        const BoundAnimationData* pAnimData;
        float playbackParameters[3];
        ~UtilsClipData() { FUN_1407ff8b0(this); }
    };
}

class TESIdleForm;
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
struct SubgraphIdentifier { unsigned __int64 value; };
namespace InteractionUtils {
    struct InteractionData {
        BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator> clips;
        SubgraphIdentifier subgraph;
        BSFixedString event;
        const TESIdleForm* idle;
    };
}

template<class T, class Allocator>
// src: PC_PDB_2019 0x1401a1e60
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    T* item = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~T();
}

template void BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::DestructItems(unsigned, unsigned);
}   // namespace f4m_1401a1e60
