// src/f4staging/f4blk_141c80000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c8e250
namespace f4m_141c8e250 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount() {
        uint32_t newRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;
};

class NiNode : public NiRefObject {};

template <class T> class NiPointer {
public:
    NiPointer& operator=(const NiPointer& arRHS) {
        T* pOld = m_pObject;
        T* pNew = arRHS.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry {
    public:
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        T data;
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

    template <class T, class DB> class RHandleType {
    public:
        RHandleType() : pEntry(0) {}
        ~RHandleType();
        T* pEntry;
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelDB> ModelHandle;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" ModelDB* DAT_1458cd0a0;

template <>
inline ModelHandle::~RHandleType() {
    if (pEntry) {
        ModelDB* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}

namespace BSModelDB {
    bool GetCached(const char* apNameText, ModelHandle& arHandle);
    bool FindModel(const char* apNameText, NiPointer<NiNode>& arResult);
}

// src: PC_PDB_2019 0x141c8e250
bool BSModelDB::FindModel(const char* apNameText, NiPointer<NiNode>& arResult) {
    ModelHandle handle;
    bool bFound = GetCached(apNameText, handle);
    if (bFound)
        arResult = handle.pEntry->data;
    return bFound;
}
}   // namespace f4m_141c8e250
