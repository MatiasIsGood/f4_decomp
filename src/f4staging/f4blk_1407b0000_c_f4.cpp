// src/f4staging/f4blk_1407b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1407bcc70
namespace f4m_1407bcc70 {
class NiTexture;
class BGSTerrainNode;

template <class T> class NiPointer {
public:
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
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };
}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<TextureEntry> aQueues[64];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType() {
            T* pEntry = this->pEntry;
            if (pEntry) {
                DB* pDB = DAT_1458d0800;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry)) {
                    // The ring slot before the current one; kept as add/and like the shipped code.
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 63;
                    pDB->aQueues[ruiPrev & 63].Push(pEntry);
                }
            }
        }
    };
}

namespace BGSBtrDB {
    struct DBTraits {
        class ArgsType {
        public:
            BGSTerrainNode* pNode;
            int32_t iCellX;
            int32_t iCellY;
            BSResource::RHandleType<TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Diffuse;
            BSResource::RHandleType<TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Normal;
            ~ArgsType();
        };
    };
}

// src: PC_PDB_2019 0x1407bcc70
BGSBtrDB::DBTraits::ArgsType::~ArgsType() {
}
}   // namespace f4m_1407bcc70
