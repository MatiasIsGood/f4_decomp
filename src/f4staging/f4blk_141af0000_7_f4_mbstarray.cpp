// src/f4staging/f4blk_141af0000_7_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x141af74a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141af74a0 {
#define BSTARRAY_SPECIAL_MEMBERS

class ScrapHeap;

class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;      // name guessed
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data)
            size = 0;
    }

    bool SetAllocSize(uint32_t auiCapacity)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), capacity, auiCapacity, sizeof(T));
    }

    bool Insert(uint32_t auiIndex, const T& arItem)
    {
        if (!InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), data, capacity, auiIndex, sizeof(T)))
            return false;
        new (static_cast<T*>(data) + auiIndex) T(arItem);
        return true;
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BSXAudio2DataSrc {
public:
    struct StreamPacket {
        uint32_t uiUnknown00;       // meaning unknown; the packet counts as active while uiUnknown10 is below it
        uint32_t uiUnknown04;       // meaning unknown
        uint32_t uiUnknown08;       // meaning unknown
        uint32_t uiFlags;           // name guessed
        uint32_t uiUnknown10;       // meaning unknown
        int32_t iSubmitOrdinal;     // name guessed: the sort key

    };
};

class BSIntrusiveRefCounted {
public:
    volatile uint32_t uiRefCount;
};

class BSXAudio2StreamEvent;

template <class T>
class BSTEventSink;

template <class T>
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class BSXAudio2StreamState : public BSIntrusiveRefCounted, public BSTEventSource<BSXAudio2StreamEvent> {
public:
    void GetActivePackets(BSScrapArray<BSXAudio2DataSrc::StreamPacket*>& arOutArray) const;

    BSXAudio2DataSrc::StreamPacket* pStreamPacketA[3];
};

// src: PC_PDB_2019 0x141af74a0
void BSXAudio2StreamState::GetActivePackets(BSScrapArray<BSXAudio2DataSrc::StreamPacket*>& arOutArray) const
{
    arOutArray.Clear();
    arOutArray.SetAllocSize(3);

    for (BSXAudio2DataSrc::StreamPacket* pPacket : pStreamPacketA) {
        const bool bInUse = (pPacket->uiFlags & 2) != 0;
        if (bInUse && pPacket->uiUnknown10 < pPacket->uiUnknown00) {
            // sorted insert by submit ordinal
            uint32_t uiIndex = (uint32_t)-1;
            if (arOutArray.size == 0) {
                uiIndex = 0;
            } else {
                int32_t iLow = 0;
                int32_t iHigh = arOutArray.size - 1;
                while (iLow <= iHigh && uiIndex == (uint32_t)-1) {
                    int32_t iMid = iLow + ((iHigh - iLow) >> 1);
                    int32_t iCompare = pPacket->iSubmitOrdinal - arOutArray[iMid]->iSubmitOrdinal;
                    if (iCompare > 0)
                        iLow = iMid + 1;
                    else if (iCompare < 0)
                        iHigh = iMid - 1;
                    else
                        uiIndex = iMid;
                }
                if (uiIndex == (uint32_t)-1)
                    uiIndex = iLow;
            }
            if (uiIndex != (uint32_t)-1)
                arOutArray.Insert(uiIndex, pPacket);
        }
    }
}
}   // namespace f4m_141af74a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
