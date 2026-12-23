// src/f4staging/f4blk_140730000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140736450
namespace f4m_140736450 {
// addr: 0x140736450
// src: PC_PDB_2019 0x140736450
// src: public symbol name, PC_PDB_2019 0x140736450

// BSResource::Entry
struct Entry_140736450
{
    uint8_t pad00[0xC];
    long iRefCount;
};

bool FUN_141b6e100(Entry_140736450* apEntry) throw();
void FUN_14000e6f0(void* apThis, Entry_140736450* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_140736450
{
    void* pItems[3];
    void Push(Entry_140736450* apEntry) { FUN_14000e6f0(this, apEntry); }
};

// BSResource::EntryDB for models
struct EntryDB_140736450
{
    uint8_t pad00[0x88700];
    EntryQueue_140736450 kQueues[512];
    volatile uint32_t uiQueueIndex;
    EntryQueue_140736450& GetQueue(uint32_t auiOffset)
    {
        uint32_t i = uiQueueIndex + auiOffset; return kQueues[i % 512];
    }
    void Release(Entry_140736450* apEntry)
    {
        if (FUN_141b6e100(apEntry))
        {
            GetQueue(511).Push(apEntry);
        }
    }
};

extern EntryDB_140736450* DAT_1458cd0a0;

// BSResource::RHandleType
class RHandle_140736450
{
public:
    RHandle_140736450() : pEntry(0) {}
    RHandle_140736450(Entry_140736450* apEntry)
    {
        _InterlockedIncrement(&apEntry->iRefCount);
        pEntry = apEntry;
    }
    ~RHandle_140736450()
    {
        if (pEntry)
        {
            DAT_1458cd0a0->Release(pEntry);
        }
    }
    void Swap(RHandle_140736450& arRhs)
    {
        Entry_140736450* pLhs = pEntry;
        Entry_140736450* pRhs = arRhs.pEntry;
        if (pLhs != pRhs)
        {
            arRhs.pEntry = pLhs;
            pEntry = pRhs;
        }
    }
    Entry_140736450* pEntry;
};

// BSResource
namespace BSResource_140736450
{
    // Replicate
    void FUN_140736450(RHandle_140736450& arDest, const RHandle_140736450& arSource);
}

void BSResource_140736450::FUN_140736450(RHandle_140736450& arDest, const RHandle_140736450& arSource)
{
    (arSource.pEntry ? RHandle_140736450(arSource.pEntry) : RHandle_140736450()).Swap(arDest);
}
}   // namespace f4m_140736450

// @f4 0x1407368e0
namespace f4m_1407368e0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;

    void DecRefCount() {
        uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }
};

class NiNode;
class NiAVObject : public NiRefObject {};

template <class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

namespace BSModelDB {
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

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk00000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" ModelDB* DAT_1458cd0a0;

namespace BSResource {
    template <>
    inline RHandleType<ModelEntry, ModelDB>::~RHandleType() {
        ModelEntry* pEntry = this->pEntry;
        if (pEntry) {
            ModelDB* pDB = DAT_1458cd0a0;
            if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry)) {
                // The ring slot before the current one; kept as add/and like the shipped code.
                const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
                pDB->aQueues[ruiPrev & 511].Push(pEntry);
            }
        }
    }
}

class IOTask {
public:
    virtual ~IOTask();
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class BGSParticleObjectCloneTask : public IOTask {
public:
    virtual ~BGSParticleObjectCloneTask();

    BSResource::RHandleType<ModelEntry, ModelDB> ModelHandle;  // +0x40
    uint32_t uiFlags;                                          // +0x48
    NiPointer<NiAVObject> spClone;                             // +0x50
    uint32_t uiAdded;                                          // +0x58
};

// src: PC_PDB_2019 0x1407368e0
BGSParticleObjectCloneTask::~BGSParticleObjectCloneTask() {
}
}   // namespace f4m_1407368e0
