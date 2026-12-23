// src/f4staging/f4blk_140cb0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"

// @f4 0x140cb3ce0
namespace f4m_140cb3ce0 {

extern unsigned int DAT_143788d50;

template <class T>
class NiPointer {
public:
    T* pObject;

    NiPointer() : pObject(0) {}

    NiPointer(T* apObject) : pObject(apObject) {
        if (pObject) {
            pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& arPtr) : pObject(arPtr.pObject) {
        if (pObject) {
            pObject->IncRefCount();
        }
    }

    ~NiPointer() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& arPtr) {
        T* pOld = pObject;
        if (pOld != arPtr.pObject) {
            if (arPtr.pObject) {
                arPtr.pObject->IncRefCount();
            }
            pObject = arPtr.pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
};

class NiTexture : public NiRefObject {
};

namespace BSTextureArray {
    class StaticTextureIndexed : public NiTexture {
    public:
        StaticTextureIndexed(unsigned int auiSize, unsigned int auiCount, bool abFlag);

        static void* operator new(size_t auiSize) {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }

        uint8_t pad10[0x78 - sizeof(NiTexture)];
    };
}

namespace BSTextureDB {
    struct DBTraits {
    };
}

namespace BSResource {
    struct EntryBase {
        uint8_t pad00[0x20];
    };

    struct EntryDBBaseUtil {
        enum RequestAction {
            kRequestAction_None = 0,
            kRequestAction_Create = 1
        };

        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    template <class TData, class TCArgs>
    class Entry : public EntryBase {
    public:
        TData data;
    };

    template <class TTraits>
    class EntryDB {
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits {
        struct CArgs {
        };
    };

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        TEntry* pEntry;
    };
}

struct CreateStaticTextureLambda {
    int iType;

    BSTextureArray::StaticTextureIndexed* operator()() const {
        return new BSTextureArray::StaticTextureIndexed(DAT_143788d50, 1, iType == 1);
    }
};

// src: PC_PDB_2019 0x140cb3ce0
bool FUN_140cb3ce0(
    BSResource::EntryDB<BSTextureDB::DBTraits>*,
    const BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiTexture>,
            BSResource::EntryDBTraits<
                BSTextureDB::DBTraits,
                BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSTextureDB::DBTraits> >& arHandle,
    const CreateStaticTextureLambda& arCreate)
{
    bool bResult = false;
    if (arHandle.pEntry) {
        if (BSResource::EntryDBBaseUtil::DemandUserCreateAction(arHandle.pEntry) ==
            BSResource::EntryDBBaseUtil::kRequestAction_Create) {
            NiPointer<NiTexture> spData;
            spData = new BSTextureArray::StaticTextureIndexed(DAT_143788d50, 1, arCreate.iType == 1);
            arHandle.pEntry->data = spData;
            BSResource::EntryDBBaseUtil::PostDemandEntryAction(arHandle.pEntry);
            bResult = true;
        }
    }
    return bResult;
}

}   // namespace f4m_140cb3ce0
