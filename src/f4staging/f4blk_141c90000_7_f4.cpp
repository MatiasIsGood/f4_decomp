// src/f4staging/f4blk_141c90000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c97ef0
namespace f4m_141c97ef0 {
// src: PC_PDB_2019 0x141c97ef0

class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };

class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* apStr);
    BSFixedString(BSFixedString&& arOther);
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
enum ErrorCode {
    E_ERROR_NONE = 0,
    E_ERROR_BUSY = 6
};
struct EntryBase {
    uint64_t aHeader;
};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};
template <class TraitsT>
class EntryDB;
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {};
};
template <class EntryT>
class EntryQueue {
public:
    uint64_t aLinks[3];
    void Push(EntryT* apEntry);
};
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline RHandleType() : pEntry(0) {}
    __forceinline RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) {
        arOther.pEntry = 0;
    }
    __forceinline ~RHandleType();
};

typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;

template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint64_t aStorage[0x22700 / 8];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d0800;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

namespace BSTextureDB {
BSResource::ErrorCode Request(const char* apName, BSResource::TargetHandle& arHandle, bool ab1, bool ab2, uint32_t aui3, uint32_t auiPriority, bool ab4, bool ab5, bool ab6);
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacityAndFlags;
    uint32_t uiPad04;
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        if (uiCapacityAndFlags & 0x80000000u) {
            return aLocal;
        }
        return pHeap;
    }
};

template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    uint32_t Add(T&& arVal);
};

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t uiPad14;

        __forceinline HandleEntry(BSResource::TargetHandle&& amHandle, BSFixedString&& amName)
            : hEntry(static_cast<BSResource::TargetHandle&&>(amHandle))
            , kName(static_cast<BSFixedString&&>(amName))
            , iNextBusy(-1)
        {}
    };

    uint64_t uiBase00;
    uint32_t uiBase08;
    uint16_t usBase0c;
    uint8_t ucBase0e;
    uint8_t ucPriority;
    uint64_t aBase10[(0x78 - 0x10) / 8];
    uint32_t uiBusyCount;
    uint32_t aPreArray[3];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48> > aEntries;
    int32_t iFirstBusy;

    __forceinline void Add(BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName) {
        if (!amHandle.pEntry) {
            return;
        }
        uint32_t uiIdx = aEntries.Add(HandleEntry(static_cast<BSResource::TargetHandle&&>(amHandle), static_cast<BSFixedString&&>(amName)));
        if (abBusy) {
            ++uiBusyCount;
            static_cast<HandleEntry*>(aEntries.GetData())[uiIdx].iNextBusy = iFirstBusy;
            iFirstBusy = static_cast<int32_t>(uiIdx);
        }
    }
};

namespace BSTextureDB {
class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2> {
public:
    void AddRequest(const char* apName, bool ab1, bool ab2, uint32_t aui3, bool ab4, bool ab5, bool ab6);
};
}

void BSTextureDB::QueuedHandles::AddRequest(const char* apName, bool ab1, bool ab2, uint32_t aui3, bool ab4, bool ab5, bool ab6) {
    BSResource::TargetHandle hEntry;
    BSResource::ErrorCode eErr = BSTextureDB::Request(apName, hEntry, ab1, ab2, aui3, ucPriority, ab4, ab5, ab6);
    switch (eErr) {
    case BSResource::E_ERROR_NONE:
        Add(static_cast<BSResource::TargetHandle&&>(hEntry), false, BSFixedString(apName));
        break;
    case BSResource::E_ERROR_BUSY:
        Add(static_cast<BSResource::TargetHandle&&>(hEntry), true, BSFixedString(apName));
        break;
    default:
        break;
    }
}
}   // namespace f4m_141c97ef0
