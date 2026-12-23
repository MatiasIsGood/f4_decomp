// src/f4staging/f4blk_1400b0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1400b2970
namespace f4m_1400b2970 {
struct BSFixedString { ~BSFixedString(); void* data; };
struct StringPair_1400b2970 { BSFixedString key; BSFixedString value; };
struct StringPairArray_1400b2970 { StringPair_1400b2970* data; void DestroyRange(uint32_t index, uint32_t count); };
void StringPairArray_1400b2970::DestroyRange(uint32_t index, uint32_t count) { StringPair_1400b2970* p = data + index; for (uint32_t i = 0; i < count; i++) p[i].~StringPair_1400b2970(); }
}   // namespace f4m_1400b2970

// @f4 0x1400b2a20
namespace f4m_1400b2a20 {
class BSTSmallArrayHeapAllocatorCore;
extern void FUN_141b10fc0(BSTArrayBase* self);
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore* self);

class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
class BSTSmallArrayHeapAllocatorCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void* heap;
        unsigned char local[sizeof(void*)];
    } Buffer;
public:
    void* GetBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
};
template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~BSTSmallArray() {
        if (GetBuffer()) {
            unsigned count = size;
            T* item = static_cast<T*>(GetBuffer());
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~T();
            FUN_141b11be0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class BGSKeyword;
class BGSAnimationSubGraphDataSingleton {
public:
    enum Role : int;
};
struct SubgraphIdentifier { unsigned __int64 identifier; };
struct SubGraphData {
    SubgraphIdentifier Identifier;
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA, TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    BGSAnimationSubGraphDataSingleton::Role eRole;
    BSFixedString GraphName;
    unsigned uiRank, uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;
};
template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned local : 1;
    union { void* heap; unsigned char buffer[Bytes]; };
    void* GetBuffer() { return local ? buffer : heap; }
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1400b2a20
void BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112> >::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    SubGraphData* item = static_cast<SubGraphData*>(GetBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~SubGraphData();
}
}   // namespace f4m_1400b2a20
