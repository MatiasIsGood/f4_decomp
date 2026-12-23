// src/f4staging/f4blk_140300000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x1403009e0
namespace f4m_1403009e0 {

class NiNode : public NiRefObject {
};

class BSFadeNode : public NiNode {
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr) {
        return operator=(arPtr.m_pObject);
    }
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase {
        uint8_t pad00[0x20];
    };

    struct EntryDBBaseUtil {
        enum RequestAction {
            kAction_None = 0,
            kAction_Create = 1
        };

        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    template <class TTraits>
    class EntryDB {};

    template <class TTraits, class TDB>
    struct EntryDBTraits {
        struct CArgs {};
    };

    template <class TData, class TArgs>
    class Entry : public EntryBase {
    public:
        TData data;
    };

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        TEntry* pEntry;
    };
}

struct BGSStaticCollectionCreateModel;

class BGSStaticCollection {
protected:
    BSFadeNode* Build3D(bool abArg1, bool abArg2) const;

    friend struct BGSStaticCollectionCreateModel;
};

struct BGSStaticCollectionCreateModel {
    const BGSStaticCollection* pThis;
    bool bArg2;
    bool bArg1;

    void operator()(NiPointer<NiNode>& arObject) const {
        arObject = pThis->Build3D(bArg1, bArg2);
    }
};

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
typedef BSResource::Entry<
    NiPointer<NiNode>,
    BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelEntryDB>::CArgs
> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelEntryDB> ModelHandle;

// src: PC_PDB_2019 0x1403009e0
bool FUN_1403009e0(
    ModelEntryDB*,
    const ModelHandle& arHandle,
    const BGSStaticCollectionCreateModel& arCreate) {
    bool bResult = false;
    if (arHandle.pEntry) {
        if (BSResource::EntryDBBaseUtil::DemandUserCreateAction(arHandle.pEntry) ==
            BSResource::EntryDBBaseUtil::kAction_Create) {
            NiPointer<NiNode> spObject;
            arCreate(spObject);
            arHandle.pEntry->data = spObject;
            BSResource::EntryDBBaseUtil::PostDemandEntryAction(arHandle.pEntry);
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1403009e0
