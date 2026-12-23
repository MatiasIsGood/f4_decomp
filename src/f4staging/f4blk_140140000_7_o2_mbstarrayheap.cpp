// src/f4staging/f4blk_140140000_7_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

// @f4 0x140147ea0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140147ea0 {
// src: PC_PDB_2019 0x140147ea0
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESFaction;

struct FACTION_RANK
{
    TESFaction* pFaction;   // 0x0
    signed char cRank;      // 0x8
};

template<int V0> class BSTSmallArrayHeapAllocator;

template<> class BSTSmallArrayHeapAllocator<1024>
{
public:
    __forceinline void* QBuffer() { return (uiAllocSize & 0x80000000) ? static_cast<void*>(LocalBuffer) : pHeapBuffer; }

    unsigned int uiAllocSize;   // 0x0 (high bit: the local buffer is in use)
    union
    {
        void* pHeapBuffer;
        char LocalBuffer[1024];
    };
};

template<class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* p) : m_p(p) {}
    T& operator*() { return *m_p; }
    const T& operator*() const { return *m_p; }
    BSTArrayIterator& operator++() { ++m_p; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return m_p != other.m_p; }
private:
    T* m_p;
};

template<> class BSTArray<FACTION_RANK, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<FACTION_RANK> begin() { return BSTArrayIterator<FACTION_RANK>(size == 0 ? 0 : static_cast<FACTION_RANK*>(this->QBuffer())); }
    BSTArrayIterator<FACTION_RANK> end() { return BSTArrayIterator<FACTION_RANK>(size == 0 ? 0 : static_cast<FACTION_RANK*>(this->QBuffer()) + size); }
    BSTArrayIterator<const FACTION_RANK> begin() const { return BSTArrayIterator<const FACTION_RANK>(size == 0 ? 0 : static_cast<const FACTION_RANK*>(this->QBuffer())); }
    BSTArrayIterator<const FACTION_RANK> end() const { return BSTArrayIterator<const FACTION_RANK>(size == 0 ? 0 : static_cast<const FACTION_RANK*>(this->QBuffer()) + size); }
};

template<> class BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024> > : public BSTSmallArrayHeapAllocator<1024>, public BSTArrayBase
{
public:
    unsigned int Add(TESFaction* const& arItem);
};

template<class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace FactionUtil
{
    void CopyFactionArray(BSTSmallArray<TESFaction*, 128>& arDest, const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arFactions);
    void IntegrateFactionArrays(BSTSmallArray<TESFaction*, 128>& arDest, const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arFactions1A, const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arFactions2A);
}

void FactionUtil::IntegrateFactionArrays(BSTSmallArray<TESFaction*, 128>& arDest, const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arFactions1A, const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arFactions2A)
{
    CopyFactionArray(arDest, arFactions1A);
    for (const FACTION_RANK& rrank : arFactions2A)
    {
        const unsigned int uiSize = arDest.size;
        if (rrank.cRank != -1)
        {
            unsigned int uiIndex = 0xFFFFFFFF;
            for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
            {
                if (static_cast<TESFaction**>(arDest.QBuffer())[i] == rrank.pFaction)
                    uiIndex = i;
            }
            if (uiIndex == 0xFFFFFFFF)
                arDest.Add(rrank.pFaction);
        }
        else
        {
            unsigned int uiIndex = 0xFFFFFFFF;
            for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
            {
                if (static_cast<TESFaction**>(arDest.QBuffer())[i] == rrank.pFaction)
                    uiIndex = i;
            }
            if (uiIndex != 0xFFFFFFFF)
            {
                unsigned int uiCount = 1;
                const unsigned int uiTail = uiSize - uiIndex - 1;
                if (uiTail < uiCount)
                    uiCount = uiTail;
                const unsigned int uiSource = uiSize - uiCount;
                arDest.MoveItems(arDest.QBuffer(), uiIndex, uiSource, uiCount, sizeof(TESFaction*));
                --arDest.size;
            }
        }
    }
}
}   // namespace f4m_140147ea0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
