// src/f4staging/f4blk_140430000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140439f10
namespace f4m_140439f10 {
struct BSTEventSinkBGSEventProcessedEvent;  // BSTEventSink<BGSEventProcessedEvent>

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSEventProcessedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSEventProcessedEvent>*, BSTEventSink<BGSEventProcessedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSEventProcessedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSEventProcessedEvent* a, const BSTEventSinkBGSEventProcessedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140439f10(BSTEventSinkBGSEventProcessedEventPtrArray& array, BSTEventSinkBGSEventProcessedEvent*& key, uint32_t start, BSTEventSinkBGSEventProcessedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSEventProcessedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140439f10

// @f4 0x140439f60
namespace f4m_140439f60 {
struct BSTEventSinkBGSEventProcessedEvent;  // BSTEventSink<BGSEventProcessedEvent>

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSEventProcessedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140439f60(BSTEventSinkBGSEventProcessedEventPtrArray& array, BSTEventSinkBGSEventProcessedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSEventProcessedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140439f60

// @f4 0x140439fb0
namespace f4m_140439fb0 {
struct BSTEventSinkBGSLocationLoadedEvent;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSLocationLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSLocationLoadedEvent>*, BSTEventSink<BGSLocationLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSLocationLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSLocationLoadedEvent* a, const BSTEventSinkBGSLocationLoadedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140439fb0(BSTEventSinkBGSLocationLoadedEventPtrArray& array, BSTEventSinkBGSLocationLoadedEvent*& key, uint32_t start, BSTEventSinkBGSLocationLoadedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSLocationLoadedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140439fb0
