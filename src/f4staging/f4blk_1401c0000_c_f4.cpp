// src/f4staging/f4blk_1401c0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401cc5b0
namespace f4m_1401cc5b0 {

namespace BSModelDB { struct DBTraits {}; }

class NiNode;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;

    void DecRefCount() {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }
};

class NiNode : public NiRefObject {};

template <class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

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
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType() {
            T* e = pEntry;
            if (e) {
                DB* pDB = DAT_1458cd0a0;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)e)) {
                    // The ring slot before the current one; kept as add/and like the shipped code.
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
                    pDB->aQueues[ruiPrev & 511].Push(e);
                }
            }
        }
    };
}

class BSMagicShaderParticles {
public:
    ~BSMagicShaderParticles();
    void Remove();

    BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > spProtoSystem;
    NiPointer<NiNode> spParticlesRoot;
    bool bHasData;
    bool bAttached;
    bool bStopped;
    bool bUseSizeAdjustments;
    void* pFilter;
};

// src: PC_PDB_2019 0x1401cc5b0
BSMagicShaderParticles::~BSMagicShaderParticles() {
    if (bAttached)
        Remove();
    spParticlesRoot = 0;
}
}   // namespace f4m_1401cc5b0
