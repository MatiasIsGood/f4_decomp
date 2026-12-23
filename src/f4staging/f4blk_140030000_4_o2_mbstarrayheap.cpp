// src/f4staging/f4blk_140030000_4_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x1400342a0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1400342a0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BGSKeyword;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const
    {
        return ExtendedBuffer.Core.uiUsingInternalBuffer ? ExtendedBuffer.Core.Buffer.InternalA
                                                         : ExtendedBuffer.Core.Buffer.pExternal;
    }

    union
    {
        struct
        {
            unsigned int uiAllocSize : 31;
            unsigned int uiUsingInternalBuffer : 1;
            union
            {
                unsigned char InternalA[8];
                void* pExternal;
            } Buffer;
        } Core;
        uint8_t RawBuffer[BufferBytes + 0x8];
    } ExtendedBuffer;
};

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
};

template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

template <class T, class TAllocator, class TValue>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TValue& arValue, unsigned int aiStartIndex)
{
    unsigned int uiFoundIndex = 0xFFFFFFFFu;
    const unsigned int uiCount = arArray.QSize();
    for (unsigned int uiIndex = aiStartIndex; uiIndex < uiCount; ++uiIndex)
    {
        if (uiFoundIndex != 0xFFFFFFFFu)
            break;
        if (arArray[uiIndex] == arValue)
            uiFoundIndex = uiIndex;
    }
    return uiFoundIndex;
}

struct SubGraphData
{
    uint64_t ulIdentifier;
    BSTSmallArray<BGSKeyword const*, 1> ActorKeywordA;
    BSTSmallArray<BGSKeyword const*, 1> TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    int eRole;
    BSFixedString GraphName;
    unsigned int uiRank;
    unsigned int uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;
};

class SubGraphDataArray : public BSTArray<SubGraphData, BSTArrayHeapAllocator>
{
public:
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorKeywordCountStartIndexA;
};

class IRaceSubGraphDataFunctor
{
public:
    BSContainer::ForEachResult operator()(const SubGraphData& arSubGraphData)
    {
        return ForEachOperator(arSubGraphData);
    }

    virtual BSContainer::ForEachResult ForEachOperator(const SubGraphData& arSubGraphData) = 0;
};

class lambda_2b465da35de771582277d6dc3c22fb0e
{
public:
    IRaceSubGraphDataFunctor& arFunctor;

    BSContainer::ForEachResult operator()(const SubGraphData& arData) const { return arFunctor(arData); }
};

class RaceSubGraphData
{
public:
    template <class TFunctor>
    void ForEachSubGraphData(unsigned int aAddedRaceFilterID, const TFunctor& arFunctor) const;

    SubGraphDataArray SubGraphDataArrayA[10];
    BSTSmallArray<unsigned int, 2> OwnedRaceA;
    unsigned char ucUseCount;
};

// src: PC_PDB_2019 0x1400342a0
template <>
void RaceSubGraphData::ForEachSubGraphData<lambda_2b465da35de771582277d6dc3c22fb0e>(
    unsigned int aAddedRaceFilterID, const lambda_2b465da35de771582277d6dc3c22fb0e& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    const unsigned int uiRaceIndex = Find(OwnedRaceA, aAddedRaceFilterID, 0);
    for (unsigned int uiIndex = 0; uiRaceIndex < OwnedRaceA.QSize() && uiIndex < 10 && eResult == BSContainer::Continue;
         ++uiIndex)
    {
        const SubGraphDataArray& arSubGraphDataArray = SubGraphDataArrayA[uiIndex];
        for (unsigned int uiSubGraphIndex = 0;
             uiSubGraphIndex < arSubGraphDataArray.QSize() && eResult == BSContainer::Continue; ++uiSubGraphIndex)
        {
            if (arSubGraphDataArray[uiSubGraphIndex].OwnedRaceIndex == uiRaceIndex)
                eResult = arFunctor(arSubGraphDataArray[uiSubGraphIndex]);
        }
    }
}
}   // namespace f4m_1400342a0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
