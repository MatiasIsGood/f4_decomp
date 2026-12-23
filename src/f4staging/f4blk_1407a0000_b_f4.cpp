// src/f4staging/f4blk_1407a0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x1407ab0e0
namespace f4m_1407ab0e0 {
// src: PC_PDB_2019 0x1407ab0e0

class BGSTerrainNode;
class NiTexture;

template <typename T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSTextureDB
{
struct DBTraits
{
};
} // namespace BSTextureDB

namespace BSResource
{
struct EntryBase
{

};

struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <typename T>
class EntryDB;

template <typename Traits, typename DB>
struct EntryDBTraits
{
    struct CArgs
    {
    };
};

template <typename Data, typename Args>
class Entry : public EntryBase
{
};

template <typename EntryType>
class EntryQueue
{
public:
    void Push(EntryType* apEntry);

    BSSpinLock lock;
    EntryType* first;
    EntryType** tail;
};

typedef Entry<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs>
    TextureEntry;

struct ReleaseQueue
{
    EntryQueue<TextureEntry> queues[64];
    uint32_t uiCurQueue;

    void Push(TextureEntry* apEntry)
    {
        const uint32_t& previous = uiCurQueue + 63;
        queues[previous & 0x3f].Push(apEntry);
    }
};

template <>
class EntryDB<BSTextureDB::DBTraits>
{
public:
    uint64_t databaseState[0x80 / sizeof(uint64_t)];
    uint64_t entryCache[0x80 / sizeof(uint64_t)];
    uint64_t entryStreamer[0x22600 / sizeof(uint64_t)];
    ReleaseQueue releaseQueue;

    void Release(TextureEntry* apEntry)
    {
        if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
        {
            releaseQueue.Push(apEntry);
        }
    }
};

template <typename EntryType, typename DBType>
struct RHandleType
{
    EntryType* pEntry;

    ~RHandleType();
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource
{
template <>
inline RHandleType<TextureEntry, EntryDB<BSTextureDB::DBTraits> >::~RHandleType()
{
    if (pEntry)
    {
        DAT_1458d0800->Release(pEntry);
    }
}
} // namespace BSResource

namespace BGSBtoDB
{
namespace DBTraits
{
class ArgsType
{
public:
    ~ArgsType();

    BGSTerrainNode* pNode;
    int iCellX;
    int iCellY;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Diffuse;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Normal;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Specular;
};
} // namespace DBTraits
} // namespace BGSBtoDB


BGSBtoDB::DBTraits::ArgsType::~ArgsType()
{
}
}   // namespace f4m_1407ab0e0
