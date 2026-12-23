// src/f4staging/f4blk_1410c0000_5_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x1410c5940
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1410c5940 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class CombatBehaviorController;

// src: PC_PDB_2019 0x1410c7d50, 0x1410c7e40, 0x1410c7ec0
class CombatBehaviorThread
{
public:
    bool CheckParent(const CombatBehaviorThread* apThread) const;
    void Abort();
    void Suspend();
};

template <class First, class Second>
struct BSTTuple
{
    BSTTuple(const First& first, const Second& second) : first(first), second(second) {}

    First first;
    Second second;
};

typedef BSTTuple<unsigned int, CombatBehaviorThread*> ThreadEntry;
typedef BSTArray<ThreadEntry, BSTArrayHeapAllocator> RequestArray;
typedef BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadStack;

extern "C" unsigned int FUN_1410c2370(ThreadStack* threads, CombatBehaviorThread* const& thread);

// src: PC_PDB_2019 0x1410c5940
class CombatBehaviorResource : public NiRefObject
{
public:
    bool AcquireResource(CombatBehaviorThread* apThread, unsigned int auiPriority, bool abInterrupt);

private:
    CombatBehaviorController* pController;
    BSFixedString ResourceID;
    CombatBehaviorThread* pOwner;
    ThreadStack InterruptedThreadStack;
    RequestArray ThreadArray;
};

inline unsigned int LastIndex(const BSTArrayBase& array)
{
    return array.size - 1;
}

struct RequestView
{
    struct Index
    {
        Index(unsigned int i) : value(i) {}
        unsigned int value;
    };

    explicit RequestView(const RequestArray& requests)
        : data(static_cast<const ThreadEntry*>(requests.QBuffer())) {}

    const ThreadEntry& operator[](Index i) const { return data[i.value]; }

    const ThreadEntry* data;
};

// src: PC_PDB_2019 0x1410c5940
bool CombatBehaviorResource::AcquireResource(CombatBehaviorThread* apThread, unsigned int auiPriority,
                                             bool abInterrupt)
{
    RequestArray& threads = ThreadArray;
    const ThreadEntry request(auiPriority, apThread);
    int insertionIndex = -1;
    int low = 0;
    const unsigned int count = threads.size;
    if (count == 0) {
        insertionIndex = low;
    } else {
        int high = static_cast<int>(count - 1);
        while (low <= high && insertionIndex == -1) {
            const int middle = low + ((high - low) >> 1);
            const ThreadEntry& entry = RequestView(threads)[middle];
            if (request.first <= entry.first) {
                if (entry.first > request.first) {
                    high = middle - 1;
                } else {
                    insertionIndex = middle;
                }
            } else {
                low = middle + 1;
            }
        }
        if (insertionIndex == -1) {
            insertionIndex = low;
        }
    }

    if (insertionIndex != -1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&threads);
        if (threads.InsertUninitialized(allocator, threads.QBuffer(), threads.QAllocSize(),
                                        static_cast<unsigned int>(insertionIndex), sizeof(ThreadEntry))) {
            ThreadEntry* entry = static_cast<ThreadEntry*>(threads.QBuffer()) + static_cast<unsigned int>(insertionIndex);
            if (entry) {
                new (entry) ThreadEntry(request.first, request.second);
            }
        }
    }

    if (pOwner && (apThread == pOwner || apThread->CheckParent(pOwner))) {
        return true;
    }

    const RequestView entries(threads);
    if (entries[LastIndex(threads)].second == apThread) {
        if (pOwner) {
            if (!abInterrupt) {
                pOwner->Abort();
            } else {
                pOwner->Suspend();
                FUN_1410c2370(&InterruptedThreadStack, pOwner);
                return true;
            }
        } else {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410c5940
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
