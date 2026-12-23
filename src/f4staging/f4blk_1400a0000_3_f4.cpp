// src/f4staging/f4blk_1400a0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1400a3e70
namespace f4m_1400a3e70 {
// src: PC_PDB_2019 0x1400a3e70

struct SubGraphData {
    SubGraphData(const SubGraphData& arSource);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

struct BSTObjectArenaScrapAlloc {
    void* Allocate(unsigned int auiSize) const;

    void* pHeap;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        Page() : pNext(0) {}

        char data[N * sizeof(T)];
        Page* pNext;
    };

    __forceinline Page* AllocatePage()
    {
        Page* pMem = pAvail;
        if (pMem)
            pAvail = pMem->pNext;
        else
            pMem = static_cast<Page*>(this->Allocate(sizeof(Page)));
        Page* pPage = new (pMem) Page;
        if (pPage) {
            *ppTail = pPage;
            ppTail = &pPage->pNext;
        }
        return pPage;
    }

    __forceinline void Add(const T& arValue)
    {
        if (!pCurr || pCurrAddPos == pCurr->data + sizeof(pCurr->data)) {
            Page* pPage = AllocatePage();
            pCurr = pPage;
            pCurrAddPos = reinterpret_cast<char*>(pPage);
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pPage);
        }
        char* pPos = pCurrAddPos;
        ++uiSize;
        pCurrAddPos = pPos + sizeof(T);
        new (pPos) T(arValue);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* QBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(local) : pHeap; }
    __forceinline const void* QBuffer() const
    {
        if (uiCapacity & 0x80000000)
            return local;
        else
            return pHeap;
    }

    unsigned int uiCapacity;
    union {
        void* pHeap;
        char local[N];
    };
};

template <class T>
class BSTArrayConstIterator {
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline T* data() { return static_cast<T*>(this->QBuffer()); }
    __forceinline const T* data() const { return static_cast<const T*>(this->QBuffer()); }

    template <class U, class Alloc, int N>
    bool AppendTo(BSTObjectArena<U, Alloc, N>& arDestObjectArena) const;

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return const_cast<BSTArray*>(this)->data();
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return data() + size;
    }
};

template <class T, class Allocator>
template <class U, class Alloc, int N>
bool BSTArray<T, Allocator>::AppendTo(BSTObjectArena<U, Alloc, N>& arDestObjectArena) const
{
    for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        arDestObjectArena.Add(*it);
    return true;
}

template bool BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112> >::AppendTo<SubGraphData, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>&) const;
}   // namespace f4m_1400a3e70
