// src/f4staging/f4blk_1402f0000_0_f4_mnirefobject.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x1402f0760
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace f4m_1402f0760 {
#define NIREFOBJECT_SPECIAL_MEMBERS

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

class NiTexture : public NiRefObject {};

template <class T> class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

namespace BSTextureDB {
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
        void Push(T* apEntry);

        void* pHead;
        void* pTail;
        uint64_t uiCount;
    };

    template <class T, class DB> class RHandleType {
    public:
        ~RHandleType();

        T* pEntry;
    };
}

typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;

extern TextureDB* DAT_1458d0800;   // the texture database

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t pad0[0x22700];
        EntryQueue<TextureEntry> kQueues[64];   // 0x22700
        volatile uint32_t uiQueueIndex;         // 0x22d00
    };

    template <>
    inline RHandleType<TextureEntry, TextureDB>::~RHandleType()
    {
        TextureEntry* pEntry = this->pEntry;
        if (pEntry)
        {
            TextureDB* pDB = DAT_1458d0800;
            if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry))
            {
                // the queue slot before the current one
                unsigned int i = pDB->uiQueueIndex + 0x3f;
                pDB->kQueues[i & 0x3f].Push(pEntry);
            }
        }
    }
}

struct BSLensFlareSpriteData {
    uint8_t pad[0x28];
};

class __declspec(novtable) BSLensFlareSpriteRenderData : public NiRefObject {
public:
    virtual ~BSLensFlareSpriteRenderData();

    BSLensFlareSpriteData Data;   // 0x10
    BSFixedString TextureName;    // 0x38
    BSResource::RHandleType<TextureEntry, TextureDB> hTexture;   // 0x40
    NiPointer<NiTexture> spLoadedTexture;   // 0x48
};

// src: PC_PDB_2019 0x1402f0760
BSLensFlareSpriteRenderData::~BSLensFlareSpriteRenderData()
{
}
}   // namespace f4m_1402f0760
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
