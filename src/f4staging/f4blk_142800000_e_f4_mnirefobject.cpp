// src/f4staging/f4blk_142800000_e_f4_mnirefobject.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x14280e4d0
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace f4m_14280e4d0 {
#define NIREFOBJECT_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14280e4d0
// BSDeferredDecal::BSDFDecal::~BSDFDecal (BSShader/ShadowSceneNode.cpp)
//
// Deletes the multibound, then the members go in reverse order: the dynamic
// object reference and the ten texture handles, and last the NiRefObject base
// (the inline form of its destructor, enabled by the define above).

// Reference-counted pointer to a NiRefObject-derived object.
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;   // 0x0
};

namespace BSResource
{
    struct EntryBase;

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// One of the queues the texture database parks released entries in.
struct TextureEntryQueue
{
    void* pHead;   // 0x00
    void* pTail;   // 0x08
    void* pLock;   // 0x10
};

void FUN_1400f06c0(TextureEntryQueue* apQueue, BSResource::EntryBase* apEntry);   // BSResource::EntryQueue<...>::Push

// The database's ring of release queues and the index of the one in use.
struct TextureEntryQueueRing
{
    enum { QUEUE_COUNT = 64 };

    // A released entry goes on the queue before the current one.
    void PushReleased(BSResource::EntryBase* apEntry)
    {
        // Q14: the un-wrapped index is given a second use (the range hint), which
        // keeps the add and the wrap as two separate steps.
        unsigned int uiIndex = uiCurrentQueue + (QUEUE_COUNT - 1);
        __assume(uiIndex < 2 * QUEUE_COUNT);
        FUN_1400f06c0(&aQueues[uiIndex % QUEUE_COUNT], apEntry);
    }

    TextureEntryQueue aQueues[QUEUE_COUNT];   // 0x000
    unsigned int      uiCurrentQueue;         // 0x600
};

// BSResource::EntryDB<BSTextureDB::DBTraits>, as far as this function uses it.
struct TextureEntryDB
{
    unsigned char         pad_00000[0x22700];
    TextureEntryQueueRing kReleaseQueues;     // 0x22700
};

extern TextureEntryDB* DAT_1458d0800;   // BSResource::EntryDB<BSTextureDB::DBTraits> instance pointer

// BSResource::RHandleType<Entry<NiPointer<NiTexture>>, EntryDB<BSTextureDB::DBTraits>>:
// a counted reference to a texture database entry.
class TextureHandle
{
public:
    ~TextureHandle()
    {
        if (pEntry)
            Release(pEntry);
    }

    static void Release(BSResource::EntryBase* apEntry)
    {
        TextureEntryDB* pDB = DAT_1458d0800;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            pDB->kReleaseQueues.PushReleased(apEntry);
    }

    BSResource::EntryBase* pEntry;   // 0x0
};

class BSMultiBound
{
public:
    virtual ~BSMultiBound();
};

namespace BSDeferredDecal
{
    class BSDFDecal : public NiRefObject
    {
    public:
        virtual ~BSDFDecal();

        TextureHandle          hTextureHandles[10];   // 0x10
        NiPointer<NiRefObject> spDynamicObject;       // 0x60 NiPointer<NiAVObject>
        BSMultiBound*          pMultibound;           // 0x68
    };
}

BSDeferredDecal::BSDFDecal::~BSDFDecal()
{
    if (pMultibound)
    {
        delete pMultibound;
        pMultibound = 0;
    }
}
}   // namespace f4m_14280e4d0
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
