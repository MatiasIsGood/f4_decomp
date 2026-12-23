// src/f4staging/f4blk_1407c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <type_traits>

// @f4 0x1407ca040
namespace f4m_1407ca040 {
struct TerrainResource;

bool FUN_141b6e100(TerrainResource* resource);

struct ReleaseQueue
{
    void* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;

    void FUN_14010b3d0(TerrainResource* resource);
};

struct ReleaseQueues
{
    ReleaseQueue queues[128];
    uint32_t frame;
};

struct TerrainManager
{
    ReleaseQueues& GetReleaseQueues() { return *reinterpret_cast<ReleaseQueues*>(reinterpret_cast<uint8_t*>(this) + 0x14700); }
};

extern TerrainManager* DAT_145a077c8;
extern const void* DAT_142d01de8[];

struct QueuedTerrainUpdate
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    TerrainResource* resources[4];

    void FUN_1407ca040();
};

// Releases the four held resources (last first), then restores the base vtable.
void QueuedTerrainUpdate::FUN_1407ca040()
{
    TerrainResource** slot = resources + 4;
    int remaining = 3;
    do
    {
        --slot;
        TerrainResource* resource = *slot;
        if (resource)
        {
            TerrainManager* manager = DAT_145a077c8;
            if (FUN_141b6e100(resource))
            {
                // Defer the release to the previous frame's queue.
                ReleaseQueues& release = manager->GetReleaseQueues();
                uint32_t previous = release.frame + 127;
                const uint32_t* index = &previous;
                release.queues[*index & 127].FUN_14010b3d0(resource);
            }
        }
    } while (--remaining >= 0);
    vtable = DAT_142d01de8;
}
}   // namespace f4m_1407ca040

// @f4 0x1407ca0e0
namespace f4m_1407ca0e0 {
// src: PC_PDB_2019 0x1407ca0e0
extern "C" bool FUN_141b6e100(void* entry);
extern "C" void FUN_14010b510(void* queue, void* entry);
extern "C" void* DAT_145a40070;
extern "C" uint8_t DAT_142d01de8[];
struct Mgr {
    uint8_t pad[0x14300];
    volatile uint32_t count;
};
struct Obj { void* vtable; uint8_t pad[0x10]; void* entry; };
void FUN_1407ca0e0(Obj* self)
{
    void* e = self->entry;
    if (e) {
        Mgr* m = (Mgr*)DAT_145a40070;
        if (FUN_141b6e100(e)) {
            uint32_t idx = m->count + 0x7f;
            idx &= 0x7f;
            uint64_t k = (uint64_t)idx;
            void* queue = (uint8_t*)m + (k + 0x26e0 + k * 2) * 8;
            FUN_14010b510(queue, e);
        }
    }
    self->vtable = DAT_142d01de8;
}
}   // namespace f4m_1407ca0e0

// @f4 0x1407ca160
namespace f4m_1407ca160 {
// src: PC_PDB_2019 0x1407ca160
extern "C" bool FUN_141b6e100(void* entry);
extern "C" void FUN_14010b510(void* queue, void* entry);
extern "C" void* DAT_145a40070;
extern "C" uint8_t DAT_142d01de8[];
struct Mgr {
    uint8_t pad[0x14300];
    volatile uint32_t count;
};
struct Obj { void* vtable; uint8_t pad[0x10]; void* entry; };
void FUN_1407ca160(Obj* self)
{
    void* e = self->entry;
    if (e) {
        Mgr* m = (Mgr*)DAT_145a40070;
        if (FUN_141b6e100(e)) {
            uint32_t idx = m->count + 0x7f;
            idx &= 0x7f;
            uint64_t k = (uint64_t)idx;
            void* queue = (uint8_t*)m + (k + 0x26e0 + k * 2) * 8;
            FUN_14010b510(queue, e);
        }
    }
    self->vtable = DAT_142d01de8;
}
}   // namespace f4m_1407ca160

// @f4 0x1407ca1f0
namespace f4m_1407ca1f0 {
class BGSTerrainChunk;
class BGSTerrainNode;

namespace BGSBtrDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
        void* unk00;
    };

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* apEntry);

        void* unk00;
        void* unk08;
        void* unk10;
    };

    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<BGSTerrainChunk*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;

        // Entries released this frame are queued for deferred cleanup in a 128-slot ring.
        struct ReleaseQueues
        {
            EntryQueue<EntryType> queues[128];
            uint32_t frame;
        };

        ReleaseQueues& GetReleaseQueues() { return *reinterpret_cast<ReleaseQueues*>(reinterpret_cast<uint8_t*>(this) + 0x13700); }
    };

}

extern BSResource::EntryDB<BGSBtrDB::DBTraits>* DAT_145a40070;

namespace BSResource
{
    template <class E, class DB>
    class RHandleType
    {
    public:
        ~RHandleType()
        {
            E* entry = pEntry;
            if (entry)
            {
                DB* db = DAT_145a40070;
                if (EntryDBBaseUtil::ReleaseEntryAction(entry))
                {
                    typename DB::ReleaseQueues& release = db->GetReleaseQueues();
                    uint32_t previous = release.frame + 127;
                    const uint32_t* index = &previous;
                    release.queues[*index & 127].Push(entry);
                }
            }
        }

        E* pEntry;
    };
}

typedef BSResource::EntryDB<BGSBtrDB::DBTraits> BtrEntryDB;

extern const void* DAT_142d01de8[];

class BGSQueuedTerrainUpgrade
{
public:
    void FUN_1407ca1f0();

    const void* const* vtable;
    BGSTerrainNode* pNode;
    uint32_t uiState;
    bool bDone;
    BSResource::RHandleType<BtrEntryDB::EntryType, BtrEntryDB> NewChunks[4];
};

// Destroys the chunk handles in reverse order, then falls back to the base class vtable.
void BGSQueuedTerrainUpgrade::FUN_1407ca1f0()
{
    BSResource::RHandleType<BtrEntryDB::EntryType, BtrEntryDB>* handle = NewChunks + 4;
    int remaining = 3;
    do
    {
        --handle;
        handle->~RHandleType();
    } while (--remaining >= 0);
    vtable = DAT_142d01de8;
}
}   // namespace f4m_1407ca1f0

// @f4 0x1407ca290
namespace f4m_1407ca290 {
// addr: 0x1407ca290
// src: PC_PDB_2019 0x1407ca290
// src: public symbol name, PC_PDB_2019 0x1407ca290

// BSResource::EntryBase
struct EntryBase_1407ca290;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool FUN_141b6e100(EntryBase_1407ca290* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_1407ca290
{
    EntryBase_1407ca290* pHead;
    EntryBase_1407ca290* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void FUN_14010b3d0(EntryBase_1407ca290* apEntry) throw();
};

// BSResource::EntryDB for distant object blocks
struct EntryDB_1407ca290
{
    uint8_t pad00000[0x14700];
    EntryQueue_1407ca290 queues[128];
    uint32_t uiQueueIndex;
};

extern EntryDB_1407ca290* DAT_145a077c8;

// BSResource::RHandleType
struct RHandle_1407ca290
{
    EntryBase_1407ca290* pEntry;

    // operator=
    RHandle_1407ca290* FUN_1407ca290(RHandle_1407ca290* apRhs);
};

RHandle_1407ca290* RHandle_1407ca290::FUN_1407ca290(RHandle_1407ca290* apRhs)
{
    EntryBase_1407ca290* pNew = apRhs->pEntry;
    EntryBase_1407ca290* pOld = pEntry;
    if (pNew != pOld)
    {
        apRhs->pEntry = 0;
        pEntry = pNew;
        if (pOld)
        {
            EntryDB_1407ca290* pDB = DAT_145a077c8;
            if (FUN_141b6e100(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 127;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~127u);
                ((EntryQueue_1407ca290*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->FUN_14010b3d0(pOld);
            }
        }
    }
    return this;
}
}   // namespace f4m_1407ca290

// @f4 0x1407ca320
namespace f4m_1407ca320 {
// src: PC_PDB_2019 0x1407ca320

class BGSTerrainChunk;
namespace BGSBtrDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BGSTerrainChunk*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[4960];
    EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSBtrDB::DBTraits>* DAT_145a40070;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtrDB::DBTraits>
>& RHandleType<
    Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtrDB::DBTraits>
>::operator=(const RHandleType& arRhs) {
    typedef Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs> EntryT;
    EntryT* rhs = arRhs.pEntry;
    EntryT* old = pEntry;
    if (rhs != old) {
        arRhs.pEntry = nullptr;
        pEntry = rhs;
        if (old) {
            EntryDB<BGSBtrDB::DBTraits>* db = DAT_145a40070;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_1407ca320

// @f4 0x1407ca3c0
namespace f4m_1407ca3c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407c9f40(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407ca3c0(void* apArg1, int apArg2)
{
    FUN_1407c9f40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407ca3c0

// @f4 0x1407ca420
namespace f4m_1407ca420 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407c9fc0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407ca420(void* apArg1, int apArg2)
{
    FUN_1407c9fc0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407ca420

// @f4 0x1407ca480
namespace f4m_1407ca480 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407ca040(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407ca480(void* apArg1, int apArg2)
{
    FUN_1407ca040(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407ca480

// @f4 0x1407ca4e0
namespace f4m_1407ca4e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407ca0e0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407ca4e0(void* apArg1, int apArg2)
{
    FUN_1407ca0e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407ca4e0

// @f4 0x1407ca540
namespace f4m_1407ca540 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407ca160(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407ca540(void* apArg1, int apArg2)
{
    FUN_1407ca160(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407ca540

// @f4 0x1407ca5a0
namespace f4m_1407ca5a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d01de8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407ca5a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d01de8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407ca5a0

// @f4 0x1407ca5f0
namespace f4m_1407ca5f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407ca1f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407ca5f0(void* apArg1, int apArg2)
{
    FUN_1407ca1f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407ca5f0

// @f4 0x1407ca650
namespace f4m_1407ca650 {
struct BGSQueuedTerrainUpdate;  // BGSQueuedTerrainUpdate

// BSTArray<BGSQueuedTerrainUpdate*, BSTArrayHeapAllocator>
struct BGSQueuedTerrainUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSQueuedTerrainUpdatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSQueuedTerrainUpdate*));
}
}   // namespace f4m_1407ca650

// @f4 0x1407ca690
namespace f4m_1407ca690 {
void FUN_1407ab230(unsigned __int64, unsigned int);

void FUN_1407ca690(unsigned __int64 auiArg0)
{
	FUN_1407ab230(auiArg0 + 0x18, 0);
}
}   // namespace f4m_1407ca690

// @f4 0x1407ca6a0
namespace f4m_1407ca6a0 {
void FUN_1407bcdb0(unsigned __int64, unsigned int);

void FUN_1407ca6a0(unsigned __int64 auiArg0)
{
	FUN_1407bcdb0(auiArg0 + 0x18, 0);
}
}   // namespace f4m_1407ca6a0

// @f4 0x1407ca6b0
namespace f4m_1407ca6b0 {
struct Object;
struct Type1_8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
	char pad10[0x4];
	unsigned char u14;
};

struct Type1_8
{
	char pad00[0x40];
	unsigned int u40;
};



unsigned char FUN_1407ca6b0(Object* apThis)
{
	Type1_8* v0 = apThis->p8;
	if (((unsigned char)(apThis->p8->u40 >> 6) & 1))
	{
	if (!apThis->u14)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1407ca6b0

// @f4 0x1407ca6d0
namespace f4m_1407ca6d0 {
class BGSTerrainManager;
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }

namespace BSResource {
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class Resource, class Args> class Entry;
template <class EntryType, class DB> class RHandleType {
    EntryType* entry;
};
}

template <class Resource, class Traits> struct TerrainResource {
    typedef BSResource::EntryDB<Traits> DB;
    typedef typename BSResource::EntryDBTraits<Traits, DB>::CArgs Args;
    typedef BSResource::RHandleType<BSResource::Entry<Resource*, Args>, DB> Handle;
};
typedef TerrainResource<BGSTerrainChunk, BGSBtrDB::DBTraits>::Handle TerrainHandle;
typedef TerrainResource<BGSDistantObjectBlock, BGSBtoDB::DBTraits>::Handle ObjectHandle;
typedef TerrainResource<BGSDistantTreeBlock, BGSBttDB::DBTraits>::Handle TreeHandle;

class BGSTerrainNode {
public:
    enum NodeState {
        TerrainUnloaded = 0x2, TerrainAttached = 0x4,
        ObjectsUnloaded = 0x20, ObjectsAttached = 0x80, ObjectsMapOnly = 0x100
    };

    BGSTerrainManager* manager;
    TerrainHandle terrain;
    ObjectHandle objects;
    TreeHandle trees;
    TerrainHandle mapTerrain;
    ObjectHandle mapObjects;
    BGSTerrainNode* children;
    BGSTerrainNode* parent;
    unsigned int state;
    unsigned int visibilityIndex;
    short cellX;
    short cellY;
    float fade;

    BGSTerrainNode* GetChild(unsigned int index) const {
        return children ? &children[index] : 0;
    }
    bool HasState(NodeState flag) const { return (state & flag) != 0; }
};

class BGSQueuedTerrainUpdate {
public:
    virtual ~BGSQueuedTerrainUpdate();
    virtual bool QReady() = 0;
    virtual void Perform() = 0;
    virtual bool CheckValid() = 0;
    virtual void Cancel() = 0;
protected:
    BGSTerrainNode* node;
    unsigned int contentType;
    bool cancelled;
};

class BGSQueuedObjectInitialLoad : public BGSQueuedTerrainUpdate {
public:
    virtual bool CheckValid();
private:
    ObjectHandle request;
};

// src: PC_PDB_2019 0x1407ca6d0
bool BGSQueuedObjectInitialLoad::CheckValid() {
    if (node->parent && node->parent->HasState(BGSTerrainNode::ObjectsAttached))
        return false;
    for (unsigned int i = 0; i < 4; ++i) {
        BGSTerrainNode* child = node->GetChild(i);
        if (child && !child->HasState(BGSTerrainNode::ObjectsUnloaded) && !child->HasState(BGSTerrainNode::ObjectsMapOnly))
            return false;
    }
    return true;
}
}   // namespace f4m_1407ca6d0

// @f4 0x1407ca730
namespace f4m_1407ca730 {
// Stand-in for the per-block record held by the update manager.
struct QueuedBlock {
    uint8_t reserved[0x40];
    unsigned int unused0_4 : 5;
    unsigned int bNear : 1;
    unsigned int unused6_7 : 2;
    unsigned int bFar : 1;
    unsigned int unused9_31 : 23;
    uint8_t reserved2[0xc];
};

// Stand-in for the manager reached through the queued upgrade.
struct TerrainUpdateManager {
    uint8_t reserved0[0x30];
    QueuedBlock* blocks;
    uint8_t reserved1[8];
    unsigned int unused0_6 : 7;
    unsigned int bReady : 1;
    unsigned int unused8_31 : 24;
};

class BGSQueuedObjectUpgrade {
public:
    virtual bool CheckValid();

private:
    TerrainUpdateManager* manager;
    uint8_t reserved[4];
    bool bInvalid;
};

// src: PC_PDB_2019 0x1407ca730
bool BGSQueuedObjectUpgrade::CheckValid() {
    TerrainUpdateManager* mgr = manager;
    bool ready = mgr->bReady;
    if (ready) {
        QueuedBlock* blocks = mgr->blocks;
        for (uint32_t i = 0; i < 4; ++i) {
            QueuedBlock* block = blocks ? (blocks + i) : nullptr;
            bool near = block->bNear;
            bool far = block->bFar;
            if (!(near || far)) {
                return false;
            }
        }

        if (!bInvalid) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1407ca730

// @f4 0x1407ca790
namespace f4m_1407ca790 {
struct Object;
struct Type1_8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
	char pad10[0x4];
	unsigned char u14;
};

struct Type1_8
{
	char pad00[0x40];
	unsigned int u40;
};



unsigned char FUN_1407ca790(Object* apThis)
{
	Type1_8* v0 = apThis->p8;
	if (((unsigned char)(apThis->p8->u40 >> 3) & 1))
	{
	if (!apThis->u14)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1407ca790

// @f4 0x1407ca7b0
namespace f4m_1407ca7b0 {
class BGSTerrainManager;
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }

namespace BSResource {
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class Resource, class Args> class Entry;
template <class EntryType, class DB> class RHandleType {
    EntryType* entry;
};
}

template <class Resource, class Traits> struct TerrainResource {
    typedef BSResource::EntryDB<Traits> DB;
    typedef typename BSResource::EntryDBTraits<Traits, DB>::CArgs Args;
    typedef BSResource::RHandleType<BSResource::Entry<Resource*, Args>, DB> Handle;
};
typedef TerrainResource<BGSTerrainChunk, BGSBtrDB::DBTraits>::Handle TerrainHandle;
typedef TerrainResource<BGSDistantObjectBlock, BGSBtoDB::DBTraits>::Handle ObjectHandle;
typedef TerrainResource<BGSDistantTreeBlock, BGSBttDB::DBTraits>::Handle TreeHandle;

class BGSTerrainNode {
public:
    enum NodeState {
        TerrainUnloaded = 0x2, TerrainAttached = 0x4,
        ObjectsUnloaded = 0x20, ObjectsAttached = 0x80, ObjectsMapOnly = 0x100
    };

    BGSTerrainManager* manager;
    TerrainHandle terrain;
    ObjectHandle objects;
    TreeHandle trees;
    TerrainHandle mapTerrain;
    ObjectHandle mapObjects;
    BGSTerrainNode* children;
    BGSTerrainNode* parent;
    unsigned int state;
    unsigned int visibilityIndex;
    short cellX;
    short cellY;
    float fade;

    BGSTerrainNode* GetChild(unsigned int index) const {
        return children ? &children[index] : 0;
    }
    bool HasState(NodeState flag) const { return (state & flag) != 0; }
};

class BGSQueuedTerrainUpdate {
public:
    virtual ~BGSQueuedTerrainUpdate();
    virtual bool QReady() = 0;
    virtual void Perform() = 0;
    virtual bool CheckValid() = 0;
    virtual void Cancel() = 0;
protected:
    BGSTerrainNode* node;
    unsigned int contentType;
    bool cancelled;
};

class BGSQueuedTerrainInitialLoad : public BGSQueuedTerrainUpdate {
public:
    virtual bool CheckValid();
private:
    TerrainHandle request;
};

// src: PC_PDB_2019 0x1407ca7b0
bool BGSQueuedTerrainInitialLoad::CheckValid() {
    if (node->parent->HasState(BGSTerrainNode::TerrainAttached))
        return false;
    for (unsigned int i = 0; i < 4; ++i) {
        BGSTerrainNode* child = node->GetChild(i);
        if (child && !child->HasState(BGSTerrainNode::TerrainUnloaded))
            return false;
    }
    return true;
}
}   // namespace f4m_1407ca7b0

// @f4 0x1407ca800
namespace f4m_1407ca800 {
struct CellNode
{
    std::aligned_storage<0x30, 8>::type nodeData;
    CellNode* children;
    CellNode* parent;
    uint32_t flags;
    uint32_t childCount;
    void* payload;

    bool HasChildren() const { return (flags >> 2) & 1; }
    bool IsReady() const { return (flags >> 1) & 1; }
};

struct CellQuery
{
    void* context;
    const CellNode* node;
    uint32_t queryId;
    bool cancelled;
};

bool FUN_1407ca800(const CellQuery* query)
{
    const CellNode* node = query->node;
    const CellNode* children;
    if (!node->HasChildren())
    {
        goto notReady;
    }

    children = node->children;
    for (uint32_t index = 0; index < 4; ++index)
    {
        const CellNode* child = children ? children + index : 0;
        if (!child->IsReady())
        {
            goto notReady;
        }
    }

    if (!query->cancelled)
    {
        return true;
    }

notReady:
    return false;
}
}   // namespace f4m_1407ca800

// @f4 0x1407ca850
namespace f4m_1407ca850 {
struct BGSQueuedTerrainUpdate;  // BGSQueuedTerrainUpdate

// BSTArray<BGSQueuedTerrainUpdate*, BSTArrayHeapAllocator>
struct BGSQueuedTerrainUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSQueuedTerrainUpdatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSQueuedTerrainUpdate*));
}
}   // namespace f4m_1407ca850

// @f4 0x1407ca8d0
namespace f4m_1407ca8d0 {
// src: RTTI .?AVBGSQueuedObjectDowngrade@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedObjectDowngrade {
public:
    virtual uint32_t FUN_1407ca8d0();  // vtable slot 5
};

// Returns the constant 4 for this class.
uint32_t BGSQueuedObjectDowngrade::FUN_1407ca8d0()
{
    return 4;
}
}   // namespace f4m_1407ca8d0

// @f4 0x1407ca8e0
namespace f4m_1407ca8e0 {
// src: RTTI .?AVBGSQueuedObjectInitialLoad@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedObjectInitialLoad {
public:
    virtual uint32_t FUN_1407ca8e0();  // vtable slot 5
};

// Returns the constant 5 for this class.
uint32_t BGSQueuedObjectInitialLoad::FUN_1407ca8e0()
{
    return 5;
}
}   // namespace f4m_1407ca8e0

// @f4 0x1407ca8f0
namespace f4m_1407ca8f0 {
// src: RTTI .?AVBGSQueuedObjectUpgrade@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedObjectUpgrade {
public:
    virtual uint32_t FUN_1407ca8f0();  // vtable slot 5
};

// Returns the constant 3 for this class.
uint32_t BGSQueuedObjectUpgrade::FUN_1407ca8f0()
{
    return 3;
}
}   // namespace f4m_1407ca8f0

// @f4 0x1407ca900
namespace f4m_1407ca900 {
// src: RTTI .?AVBGSQueuedTerrainDowngrade@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedTerrainDowngrade {
public:
    virtual uint32_t FUN_1407ca900();  // vtable slot 5
};

// Returns the constant 1 for this class.
uint32_t BGSQueuedTerrainDowngrade::FUN_1407ca900()
{
    return 1;
}
}   // namespace f4m_1407ca900

// @f4 0x1407ca910
namespace f4m_1407ca910 {
// src: RTTI .?AVBGSQueuedTerrainInitialLoad@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedTerrainInitialLoad {
public:
    virtual uint32_t FUN_1407ca910();  // vtable slot 5
};

// Returns the constant 2 for this class.
uint32_t BGSQueuedTerrainInitialLoad::FUN_1407ca910()
{
    return 2;
}
}   // namespace f4m_1407ca910

// @f4 0x1407ca920
namespace f4m_1407ca920 {
class BGSQueuedTerrainUpgrade;

int FUN_1407ca920(const BGSQueuedTerrainUpgrade*)
{
    return 0;
}
}   // namespace f4m_1407ca920

// @f4 0x1407ca930
namespace f4m_1407ca930 {
void FUN_1407ca930(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1407ca930

// @f4 0x1407caaa0
namespace f4m_1407caaa0 {
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);

int FUN_1407caaa0(char* buffer, uint32_t size, const char* name,
                  int16_t a4, int16_t a5, int a6)
{
    return FUN_1400431d0(buffer, size,
        "Data\\Meshes\\Terrain\\Scratch\\%s.TMP.%u.%i,%i.HEM",
        name, a6, a4, a5);
}
}   // namespace f4m_1407caaa0

// @f4 0x1407caae0
namespace f4m_1407caae0 {
int FUN_1400431d0(char* buffer, uint64_t bufferSize, const char* format, ...);

int FUN_1407caae0(char* buffer, uint32_t size, const char* name, int16_t first, int16_t second, uint32_t count)
{
    return FUN_1400431d0(buffer, size, "Data\\Meshes\\Terrain\\%s\\%s.%u.%i.%i.BTR", name, name, count, first, second);
}
}   // namespace f4m_1407caae0

// @f4 0x1407cab20
namespace f4m_1407cab20 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainTexturePath_1407cab20(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "Data\\Textures\\Terrain\\%s\\%s.%u.%i.%i.DDS", name, name, lod, x, y); }
}   // namespace f4m_1407cab20

// @f4 0x1407cab60
namespace f4m_1407cab60 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainNormalMapPath_1407cab60(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "Data\\Textures\\Terrain\\%s\\%s.%u.%i.%i_msn.DDS", name, name, lod, x, y); }
}   // namespace f4m_1407cab60

// @f4 0x1407caba0
namespace f4m_1407caba0 {
// src: reasoned name

extern unsigned char DAT_142d01f70[];

void* FUN_1407caba0()
{
    return DAT_142d01f70;
}
}   // namespace f4m_1407caba0

// @f4 0x1407cabb0
namespace f4m_1407cabb0 {
// src: reasoned name

extern unsigned char DAT_142d01f90[];

void* FUN_1407cabb0()
{
    return DAT_142d01f90;
}
}   // namespace f4m_1407cabb0

// @f4 0x1407cabc0
namespace f4m_1407cabc0 {
uint32_t FUN_1407cabc0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    if (!(value1 == 4)) {
        if (!(value1 == 8)) {
            if (!(value1 == 16)) {
                return (value1 != 0x20) ? 0 : 3;
            }
            return 2;
        }
        return 1;
    }
    return 0;
}
}   // namespace f4m_1407cabc0

// @f4 0x1407cac00
namespace f4m_1407cac00 {
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

extern const char DAT_142d020a0[];

void FUN_1407cac00(char* buffer, uint32_t bufferSize, const char* name, int16_t first, int16_t second)
{
    FormatTextBuffer(buffer, bufferSize, DAT_142d020a0, name, name, first, second);
}
}   // namespace f4m_1407cac00

// @f4 0x1407cac40
namespace f4m_1407cac40 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

int FUN_1407cac40(char* buffer, uint32_t size, const char* worldName, int16_t x, int16_t y, uint32_t level)
{
    return FormatTextBuffer(buffer, size, "Data\\Meshes\\Terrain\\%s\\Objects\\%s.%u.%i.%i.BTO", worldName, worldName, level, x, y);
}
}   // namespace f4m_1407cac40

// @f4 0x1407cac80
namespace f4m_1407cac80 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD texture path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Objects\%s.Objects.DDS"
int FUN_1407cac80(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects.DDS", worldSpace, worldSpace);
}
}   // namespace f4m_1407cac80

// @f4 0x1407cacb0
namespace f4m_1407cacb0 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD normal map path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Objects\%s.Objects_n.DDS"
int FUN_1407cacb0(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects_n.DDS", worldSpace, worldSpace);
}
}   // namespace f4m_1407cacb0

// @f4 0x1407cace0
namespace f4m_1407cace0 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD specular map path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Objects\%s.Objects_s.DDS"
int FUN_1407cace0(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects_s.DDS", worldSpace, worldSpace);
}
}   // namespace f4m_1407cace0

// @f4 0x1407cad10
namespace f4m_1407cad10 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainTreePath_1407cad10(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "Data\\Meshes\\Terrain\\%s\\Trees\\%s.%u.%i.%i.BTT", name, name, lod, x, y); }
}   // namespace f4m_1407cad10

// @f4 0x1407cad50
namespace f4m_1407cad50 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the tree LOD texture path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Trees\%sTreeLOD.DDS"
int FUN_1407cad50(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Textures\\Terrain\\%s\\Trees\\%sTreeLOD.DDS", worldSpace, worldSpace);
}
}   // namespace f4m_1407cad50

// @f4 0x1407cad80
namespace f4m_1407cad80 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the tree list path of a worldspace.  src: STRING "Data\Meshes\Terrain\%s\Trees\%s.LST"
int FUN_1407cad80(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Meshes\\Terrain\\%s\\Trees\\%s.LST", worldSpace, worldSpace);
}
}   // namespace f4m_1407cad80

// @f4 0x1407cadb0
namespace f4m_1407cadb0 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainSourceTexturePath_1407cadb0(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "..\\Source\\TGATextures\\Terrain\\%s\\%s.%u.%i.%i.tga", name, name, lod, x, y); }
}   // namespace f4m_1407cadb0

// @f4 0x1407cadf0
namespace f4m_1407cadf0 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainSourceNormalMapPath_1407cadf0(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "..\\Source\\TGATextures\\Terrain\\%s\\%s.%u.%i.%i_msn.tga", name, name, lod, x, y); }
}   // namespace f4m_1407cadf0

// @f4 0x1407cae30
namespace f4m_1407cae30 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD source texture path of a worldspace.  src: STRING "..\Source\TGATextures\Terrain\%s\Objects\%s.Objects.tga"
int FUN_1407cae30(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects.tga", worldSpace, worldSpace);
}
}   // namespace f4m_1407cae30

// @f4 0x1407cae60
namespace f4m_1407cae60 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD source normal map path of a worldspace.  src: STRING "..\Source\TGATextures\Terrain\%s\Objects\%s.Objects_n.tga"
int FUN_1407cae60(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects_n.tga", worldSpace, worldSpace);
}
}   // namespace f4m_1407cae60

// @f4 0x1407cae90
namespace f4m_1407cae90 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD source specular map path of a worldspace.  src: STRING "..\Source\TGATextures\Terrain\%s\Objects\%s.Objects_s.tga"
int FUN_1407cae90(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects_s.tga", worldSpace, worldSpace);
}
}   // namespace f4m_1407cae90

// @f4 0x1407caec0
namespace f4m_1407caec0 {
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

extern const char DAT_142d02350[];

void FUN_1407caec0(char* buffer, uint32_t bufferSize, const char* name, int16_t first, int16_t second)
{
    FormatTextBuffer(buffer, bufferSize, DAT_142d02350, name, name, first, second);
}
}   // namespace f4m_1407caec0
