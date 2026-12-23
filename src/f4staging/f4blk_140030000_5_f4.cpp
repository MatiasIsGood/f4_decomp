// src/f4staging/f4blk_140030000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140035180
namespace f4m_140035180 {
// src: PC_PDB_2019 0x140035180
// SubGraphData::~SubGraphData() (Shared/Animation/BGSAnimationSubGraphDataSingleton.cpp).

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// Defined out of line in the game (0x14002d770).
template <>
BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >::~BSTArray();

class BGSKeyword;

// src: PC_PDB_2019 (SubgraphIdentifier, reduced)
struct SubgraphIdentifier
{
    uint64_t uiID;
};

// src: PC_PDB_2019 (SubGraphData)
struct SubGraphData
{
    ~SubGraphData();

    SubgraphIdentifier Identifier;                     // 00
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA; // 08
    BSTSmallArray<const BGSKeyword*, 1> TargetKeywordA;// 20
    BSTSmallArray<BSFixedString, 1> AnimationPathA;    // 38
    uint32_t eRole;                                    // 50
    BSFixedString GraphName;                           // 58
    unsigned int uiRank;                               // 60
    unsigned int uiOrder;                              // 64
    unsigned short OwnedRaceIndex;                     // 68
    bool bFirst;                                       // 6a
};

SubGraphData::~SubGraphData()
{
}
}   // namespace f4m_140035180

// @f4 0x140035ce0
namespace f4m_140035ce0 {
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
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140035ce0
void BSTArray<SubGraphData, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    SubGraphData* item = static_cast<SubGraphData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~SubGraphData();
}
}   // namespace f4m_140035ce0
