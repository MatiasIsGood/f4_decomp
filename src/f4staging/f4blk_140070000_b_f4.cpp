// src/f4staging/f4blk_140070000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14007b0c0
namespace f4m_14007b0c0 {
namespace BSModelDB { struct DBTraits; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void FUN_14000e6f0(ReleaseQueue* queue, BSResource::EntryBase* entry);
struct ReleaseState {
    unsigned char precedingState[0x88700];
    struct {
        ReleaseQueue Buckets[512];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 511;
            FUN_14000e6f0(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern ReleaseState* DAT_1458cd0a0;
bool FUN_141b6e100(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    ReleaseState* state = DAT_1458cd0a0;
                    if (FUN_141b6e100(released))
                        state->ReleaseQueueData.Push(released, 511);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry ModelHandleEntry;

template <>
// src: PC_PDB_2019 0x14007b0c0
void BSTArray<ModelHandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    ModelHandleEntry* items = static_cast<ModelHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    ModelHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~ModelHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace f4m_14007b0c0
