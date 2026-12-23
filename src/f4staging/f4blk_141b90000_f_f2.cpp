// src/f4staging/f4blk_141b90000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <math.h>
#include <float.h>

// @f4 0x141b9f180
namespace f4m_141b9f180 {
namespace BSContainer { enum ForEachResult { Stop, Continue }; }

class ScrapHeap;
class BSTObjectArenaScrapAllocBase {
    ScrapHeap* pScrapHeap;
};
template<unsigned Alignment>
struct BSTObjectArenaScrapAlignAlloc : BSTObjectArenaScrapAllocBase {};

template<class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
    struct Page {
        T items[N]; // Objects held by this page.
        Page* pNext;
    };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
public:
    template<class F> BSContainer::ForEachResult ForEach(const F& aFunctor) const;
};

class BSIntrusiveRefCounted { unsigned int uiRefCount; };
namespace BSStringPool { class Entry; }
class BSGeometrySegmentSharedData : public BSIntrusiveRefCounted {
public:
    struct PerSegmentSharedData {
        unsigned userIndex;
        unsigned uiUnknown04; // meaning unknown
        float cutOffsets[8]; // Candidate cut positions.
    };
    BSFixedString SSFFileName;
    unsigned uiNumSegments;
    unsigned uiTotalNumSegments;
    unsigned* pSegmentStarts;
    PerSegmentSharedData* pPerSegmentSharedData;
};

class NiObject : public NiRefObject {};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pPtr;
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

// Segment and draw field names inferred from their readers and writers.
class BSGeometrySegmentData : public NiObject {
public:
    struct Segment {
        unsigned startIndex;
        unsigned numPrimitives;
        unsigned parentIndex;
        unsigned numSubSegments;
        unsigned char disableCount;
    };
    struct DrawRange;
    BSTSmartPointer<BSGeometrySegmentSharedData> sharedData;
    Segment* segments;
    DrawRange* draws;
    unsigned drawCount;
    unsigned numSegments;
    unsigned totalNumSegments;
    unsigned totalNumPrimitives;
    unsigned uiUnknown38; // meaning unknown
};

struct lambda_b81da4bb1dc3d543ff31717ba426f6bc {
    const BSGeometrySegmentData* geometry;
    const unsigned& segment;
    const float& target;
    float& bestDistance;
    float& bestOffset;

    BSContainer::ForEachResult operator()(unsigned subSegment) const
    {
        unsigned id = segment == geometry->uiUnknown38 ? 0 : segment;
        unsigned index = ~0u;

        if (id < geometry->numSegments) {
            if (geometry->sharedData) {
                unsigned start = geometry->sharedData->pSegmentStarts[id];
                if (subSegment == 0xff)
                    index = start;
                else if (geometry->segments[start].numSubSegments > subSegment)
                    index = start + 1 + subSegment;
            } else if (subSegment == 0xff) {
                index = id;
            }
        }
        for (int i = 0; i < 8; ++i) {
            float offset = geometry->sharedData->pPerSegmentSharedData[index].cutOffsets[i];
            if (offset != FLT_MAX) {
                float distance = fabs(offset - target);
                if (distance < bestDistance) {
                    bestDistance = distance;
                    bestOffset = offset;
                }
            }
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x141b9f180
template<class T, class Alloc, unsigned N>
template<class F>
BSContainer::ForEachResult BSTObjectArena<T, Alloc, N>::ForEach(const F& aFunctor) const
{
    Page* page = pHead;
    T* pos = reinterpret_cast<T*>(pCurrHeadPos);
    T* end = page->items + N;
    unsigned remaining = Size;
    while (remaining--) {
        if (aFunctor(*pos) == BSContainer::Stop)
            return BSContainer::Stop;
        if (++pos >= end) {
            page = page->pNext;
            if (page) {
                pos = page->items;
                end = page->items + N;
            }
        }
    }
    return BSContainer::Continue;
}

typedef BSTObjectArena<unsigned, BSTObjectArenaScrapAlignAlloc<16>, 32> IndexArena;
template BSContainer::ForEachResult IndexArena::ForEach(
    const lambda_b81da4bb1dc3d543ff31717ba426f6bc&) const;
}   // namespace f4m_141b9f180
