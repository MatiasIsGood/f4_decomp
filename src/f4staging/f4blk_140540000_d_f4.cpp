// src/f4staging/f4blk_140540000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14054dfb0
namespace f4m_14054dfb0 {

class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

class BSAnimationDBData;

namespace BShkbHkxDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint32_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> HkxDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, HkxDB>::CArgs> HkxEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
    };
}

extern "C" HkxDB* DAT_1438ccfd0;

template <>
inline BSResource::RHandleType<HkxEntry, HkxDB>::~RHandleType() {
    HkxEntry* pEntry = this->pEntry;
    if (pEntry) {
        HkxDB* pDB = DAT_1438ccfd0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry))
            pDB->ReleaseQueue.Push(pEntry);
    }
}

template <class DB, int N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::RHandleType<HkxEntry, DB> spHandle;
        BSFixedString strName;
        uint64_t uiData;
    };
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    enum { LOCAL_FLAG = 0x80000000 };

    uint32_t uiCapacity;
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool IsLocal() const { return (uiCapacity >> 31) != 0; }
    void* GetBuffer() { return IsLocal() ? static_cast<void*>(Data.cBuffer) : Data.pHeap; }

    union {
        void* pHeap;
        char cBuffer[SIZE];
    } Data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear(bool abFreeMemory);
};

typedef BSQueuedResourceCollection<HkxDB, 2>::HandleEntry HkxHandleEntry;

// src: PC_PDB_2019 0x14054dfb0
template <>
void BSTArray<HkxHandleEntry, BSTSmallArrayHeapAllocator<48> >::Clear(bool abFreeMemory) {
    if (this->GetBuffer()) {
        const uint32_t uiSize = size;
        HkxHandleEntry* pEntry = static_cast<HkxHandleEntry*>(this->GetBuffer());
        for (uint32_t i = 0; i < uiSize; ++i)
            pEntry[i].~HkxHandleEntry();
        if (abFreeMemory)
            this->Deallocate();
        size = 0;
    }
}
}   // namespace f4m_14054dfb0
