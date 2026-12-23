// src/f4staging/f4blk_140540000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14054ae10
namespace f4m_14054ae10 {

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* data;
};

class BSAnimationDBData;

namespace BShkbHkxDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry {};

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

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;
typedef BSResource::RHandleType<HkxEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<HkxEntry> aQueues[32];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;

template <class T, int N> class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        HkxHandle Handle;
        BSFixedString Name;
        uint32_t NextBusy;
        ~HandleEntry();
    };
};

template <>
BSResource::RHandleType<HkxEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::~RHandleType() {
    HkxEntry* pEntry = this->pEntry;
    if (pEntry) {
        BSResource::EntryDB<BShkbHkxDB::DBTraits>* pDB = DAT_1438ccfd0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 31;
            pDB->aQueues[ruiPrev & 31].Push(pEntry);
        }
    }
}

// src: PC_PDB_2019 0x14054ae10
template <>
BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2>::HandleEntry::~HandleEntry() {
}
}   // namespace f4m_14054ae10
