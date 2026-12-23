// src/f4staging/f4blk_1407b0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1407b8e10
namespace f4m_1407b8e10 {
class BGSTerrainNode;
class BGSTerrainChunk;
class NiTexture;

template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSTextureDB {
    struct DBTraits {};
}

namespace BGSBtrDB {
    struct DBTraits;
}

namespace BSResource {
    enum ErrorCode { ERR_NONE = 0, ERR_PENDING = 6 };

    struct EntryBase;

    struct ID {
        uint32_t file;
        uint32_t ext;
        uint32_t dir;
        uint32_t unk00c;
        ID(const char* apName);
    };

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

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType& operator=(T* apEntry);
    };

    template <class T> class EntryDBBase;
}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > TextureHandle;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<TextureEntry> aQueues[64];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BGSBtrDB {
    typedef BSResource::Entry<BGSTerrainChunk*, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs> ChunkEntry;
    typedef BSResource::RHandleType<ChunkEntry, BSResource::EntryDB<BGSBtrDB::DBTraits> > ChunkHandle;

    struct DBTraits {
        class ArgsType {
        public:
            BGSTerrainNode* pNode;
            int iLevel;
            short sCellX;
            short sCellY;
            TextureHandle DiffuseHandle;
            TextureHandle NormalHandle;

            ArgsType(BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY);
            ~ArgsType() {
                ReleaseHandle(NormalHandle);
                ReleaseHandle(DiffuseHandle);
            }
            static void ReleaseHandle(TextureHandle& arHandle) {
                TextureEntry* pEntry = arHandle.pEntry;
                if (pEntry) {
                    BSResource::EntryDB<BSTextureDB::DBTraits>* pDB = DAT_1458d0800;
                    if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry))
                    {
                        const uint32_t& ruiPrev = pDB->uiQueueIndex + 63;
                        pDB->aQueues[ruiPrev & 63].Push(pEntry);
                    }
                }
            }
        };
    };
}

namespace BGSBtrDB {
    BSResource::ErrorCode Request(ChunkHandle& arResult, BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY);
}

namespace BSResource {
    template <> class EntryDBBase<EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> > > {
        friend ErrorCode BGSBtrDB::Request(BGSBtrDB::ChunkHandle& arResult, BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY);
        ErrorCode Request(const char* apName, const ID& arID, BGSBtrDB::ChunkHandle& arResult, bool abFlag, uint32_t auiFlags, const BGSBtrDB::DBTraits::ArgsType& arArgs);
    };

    struct EntryDBHeader {
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unka0;
        uint64_t unka8;
        uint64_t unkb0;
        uint64_t unkb8;
        uint64_t unkc0;
        uint64_t unkc8;
        uint64_t unkd0;
        uint64_t unkd8;
        uint64_t unke0;
        uint64_t unke8;
        uint64_t unkf0;
        uint64_t unkf8;
    };

    template <> class EntryDB<BGSBtrDB::DBTraits> : public EntryDBHeader, public EntryDBBase<EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> > > {};
}

extern "C" BSResource::EntryDB<BGSBtrDB::DBTraits>* DAT_145a40070;
extern "C" void (*DAT_1436d8c38)();

class TESWorldSpace {
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual const char* GetEditorName();
};

class BGSTerrainManager {
public:
    void* unk000;
    TESWorldSpace* pWorldSpace;
};

class BGSTerrainNode {
public:
    BGSTerrainManager* pManager;
};

namespace BGSTerrainUtils {
    // Not bound in the symbol map yet.
    void FUN_1407caae0(char* apBuf, uint32_t auiBufLen, const char* apWorldName, short asCellOriginX, short asCellOriginY, uint32_t auiDimension);
}

namespace BGSBtrDB {
    BSResource::ErrorCode Request(ChunkHandle& arResult, BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY);
}

// src: PC_PDB_2019 0x1407b8e10
BSResource::ErrorCode BGSBtrDB::Request(BGSBtrDB::ChunkHandle& arResult, BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY) {
    char name[0x104];
    BGSTerrainUtils::FUN_1407caae0(name, 0x104, apNode->pManager->pWorldSpace->GetEditorName(), asCellX, asCellY, aiLevel);
    BSResource::EntryDB<BGSBtrDB::DBTraits>* pDB = DAT_145a40070;
    BSResource::ErrorCode err;
    (err = pDB->Request(name + 5, BSResource::ID(name + 5), arResult, false, 0, BGSBtrDB::DBTraits::ArgsType(apNode, aiLevel, asCellX, asCellY))) == BSResource::ERR_PENDING ? DAT_1436d8c38() : (void)0;
    if (err != BSResource::ERR_NONE && err != BSResource::ERR_PENDING)
        arResult = nullptr;
    return err;
}
}   // namespace f4m_1407b8e10
