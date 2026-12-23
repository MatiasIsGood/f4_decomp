// src/f4staging/f4blk_141c80000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141c8a150
namespace f4m_141c8a150 {
namespace BSStaticTriShapeDB { struct DBTraits; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void FUN_140005140(ReleaseQueue* queue, BSResource::EntryBase* entry);
struct ReleaseState {
    unsigned char precedingState[0x240700];
    struct {
        ReleaseQueue Buckets[512];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 511;
            FUN_140005140(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern ReleaseState* DAT_1438ccfd8;
bool FUN_141b6e100(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    ReleaseState* state = DAT_1438ccfd8;
                    if (FUN_141b6e100(released))
                        state->ReleaseQueueData.Push(released, 511);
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

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>::HandleEntry StaticTriShapeHandleEntry;

template <>
// src: PC_PDB_2019 0x141c8a150
void BSTArray<StaticTriShapeHandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    StaticTriShapeHandleEntry* items = static_cast<StaticTriShapeHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    StaticTriShapeHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~StaticTriShapeHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace f4m_141c8a150

// @f4 0x141c8a7c0
namespace f4m_141c8a7c0 {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

struct BSStaticTriShapeDB { struct CpuBuffer; struct DBTraits {}; };

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        uint8_t unk00[0x18];
        BSFixedString name;
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<BSStaticTriShapeDB::CpuBuffer*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BSStaticTriShapeDB::DBTraits>>, 16384> streamer;
    uint8_t unk101[2360832 - 0x101];
    EntryBucketQueue<EntryT, 512> loadQueue;

    void EmptyLoadQueue_141c8a7c0();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>>>::EmptyLoadQueue_141c8a7c0() {
    typedef EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace f4m_141c8a7c0

// @f4 0x141c8ac90
namespace f4m_141c8ac90 {
namespace BSResource {
struct FileID {
    uint32_t uiFile, uiExt;
    uint64_t GetFileID() const { return (uint64_t(uiExt) << 32) | uiFile; }
    void SetFileID(uint64_t value) { uiFile = uint32_t(value); uiExt = uint32_t(value >> 32); }
};
struct ID : FileID {
    uint32_t uiDir;
    void Set(const ID& id) { uiDir = id.uiDir; SetFileID(id.GetFileID()); }
};
}

namespace BSResource { class Stream; }
namespace BSStaticTriShapeDB { namespace Index {
struct Entry {
    BSResource::ID NameID;
    unsigned BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    unsigned VertexCount, IndexCount;
    Entry(const Entry&);
};
} }

namespace BSBTreeFile {
template<class Entry, class Key, unsigned PageBytes>
struct PGFSEDL {
    enum { Half = (PageBytes - sizeof(uint32_t)) / sizeof(Entry) / 2 };
    struct LeafNode {
        Entry EntryA[2 * Half];
        void SetCount(unsigned count) {
            reinterpret_cast<uint32_t*>(this)[PageBytes / sizeof(uint32_t) - 1] = 0x80000000u | count;
        }
    };
    static void CopyEntries(Entry* dest, const Entry* src, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memcpy_s(dest, bytes, src, bytes);
        }
    }
    static void InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const Entry& entry, unsigned pos, Key& split);
};

typedef BSStaticTriShapeDB::Index::Entry TriShapeEntry;
// src: PC_PDB_2019 0x141c8ac90
template<>
void PGFSEDL<TriShapeEntry, BSResource::ID, 4096>::InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const TriShapeEntry& entry, unsigned pos, BSResource::ID& split)
{
    if (pos < Half) {
        CopyEntries(dest->EntryA, src->EntryA + Half, Half);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(TriShapeEntry));
            TriShapeEntry* first = src->EntryA + pos;
            memmove_s(first + 1, bytes, first, bytes);
        }
        new (src->EntryA + pos) TriShapeEntry(entry);
        src->SetCount(Half + 1);
        dest->SetCount(Half);
        split.Set(src->EntryA[Half].NameID);
    } else {
        pos -= Half;
        CopyEntries(dest->EntryA, src->EntryA + Half, pos);
        new (dest->EntryA + pos) TriShapeEntry(entry);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(TriShapeEntry));
            const TriShapeEntry* first = src->EntryA + (pos + Half);
            memcpy_s(dest->EntryA + (pos + 1), bytes, first, bytes);
        }
        src->SetCount(Half);
        dest->SetCount(Half + 1);
        split.Set(src->EntryA[Half - 1].NameID);
    }
}
}
}   // namespace f4m_141c8ac90
