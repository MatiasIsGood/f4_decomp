// src/f4staging/f4blk_140670000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x14067d160
namespace f4m_14067d160 {
class NiTexture;

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTexture)
class NiTexture : public NiRefObject
{
};

namespace BSTextureDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
    };

    // src: PC_PDB_2019 (BSResource::EntryDBBaseUtil::ReleaseEntryAction)
    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs;
    };

    // src: PC_PDB_2019 (BSResource::Entry<T, Args>)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    };

    // src: PC_PDB_2019 (BSResource::EntryQueue<E>::Push)
    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* apEntry);

        char cQueueData[0x18];
    };

    typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;

    // The texture database: entries released while in use wait in one of 64 queues.
    // src: PC_PDB_2019 (BSResource::EntryDB<BSTextureDB::DBTraits>); queue offsets from the game code
    template <>
    class EntryDB<BSTextureDB::DBTraits>
    {
    public:
        char cDBData[0x22700];
        EntryQueue<TextureEntry> kReleaseQueues[64];   // 0x22700
        volatile unsigned int uiCurrentQueue;                   // 0x22d00
    };
}

extern BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;   // the texture database

// A counted handle to a texture database entry.
class TextureDBHandle
{
public:
    ~TextureDBHandle()
    {
        BSResource::TextureEntry* pEntry = pTextureEntry;
        if (pEntry)
        {
            BSResource::EntryDB<BSTextureDB::DBTraits>* pDB = DAT_1458d0800;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
                { unsigned int uiQueue = pDB->uiCurrentQueue + 63; pDB->kReleaseQueues[uiQueue & 63].Push(pEntry); }
        }
    }

    BSResource::TextureEntry* pTextureEntry;
};

namespace BSFaceGenUtils
{
    // src: PC_PDB_2019 (BSFaceGenUtils::FaceGenData)
    class FaceGenData
    {
    public:
        ~FaceGenData();

        void* pUnknown00;
        NiPointer<NiTexture> spTextures[4];   // 0x08
        TextureDBHandle kTextureHandle;       // 0x28
    };

    // src: PC_PDB_2019 (BSFaceGenUtils::FaceGenData::~FaceGenData)
    FaceGenData::~FaceGenData()
    {
    }
}
}   // namespace f4m_14067d160

// @f4 0x14067dbc0
namespace f4m_14067dbc0 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer { public: T* pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSFaceGenDB { namespace TRI { struct DBTraits {}; class TriData; } }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSFaceGenDB::TRI::DBTraits> > TargetHandle;
template <>
class EntryDB<BSFaceGenDB::TRI::DBTraits> {
public:
    uint8_t unk00[0x11700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* DAT_1458d08a0;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d08a0;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk04;
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        return bLocal ? static_cast<void*>(aLocal) : pHeap;
    }
};
template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
    };
};
template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    void Clear(bool abDeallocate);
};
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x14067dbc0
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<48> >::Clear(bool abDeallocate) {
    if (GetData()) {
        uint32_t uiCount = uiSize;
        TargetHE* pData = static_cast<TargetHE*>(GetData());
        for (uint32_t i = 0; i < uiCount; ++i) {
            pData[i].~TargetHE();
        }
        if (abDeallocate) {
            Deallocate();
        }
        uiSize = 0;
    }
}
}   // namespace f4m_14067dbc0

// @f4 0x14067de70
namespace f4m_14067de70 {
namespace BSFaceGenDB { namespace TRI { struct DBTraits; }}
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct FaceGenTRIReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void FUN_1400f0620(FaceGenTRIReleaseQueue* queue, BSResource::EntryBase* entry);
struct FaceGenTRIReleaseState {
    unsigned char precedingState[0x11700];
    struct {
        FaceGenTRIReleaseQueue Buckets[32];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 31;
            FUN_1400f0620(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern FaceGenTRIReleaseState* DAT_1458d08a0;
bool FUN_141b6e100(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection;

template <unsigned int Count>
class BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, Count> {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    FaceGenTRIReleaseState* state = DAT_1458d08a0;
                    if (FUN_141b6e100(released))
                        state->ReleaseQueueData.Push(released, 31);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::HandleEntry FaceGenTRIHandleEntry;

template <>
// src: PC_PDB_2019 0x14067de70
void BSTArray<FaceGenTRIHandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    FaceGenTRIHandleEntry* items = static_cast<FaceGenTRIHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    FaceGenTRIHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~FaceGenTRIHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace f4m_14067de70
