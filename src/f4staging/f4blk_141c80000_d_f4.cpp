// src/f4staging/f4blk_141c80000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "BSNonReentrantSpinLock.h"

// @f4 0x141c8d220
namespace f4m_141c8d220 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
    T* pointer;
};

namespace BSResource {
class Stream;
struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
};
}

namespace BSStaticTriShapeDB {
class Index {
public:
    struct Entry {
        Entry(const Entry& entry);

        BSResource::ID id;
        uint32_t flags;
        BSTSmartPointer<BSResource::Stream> stream;
        uint64_t offset;
        uint32_t dataSize;
        uint32_t unpackedSize;
    };
};
}

namespace BSBTreeFile {
template <class Entry, class Key, unsigned PageSize> struct PGFSEDL {
    enum { kLeafBit = 0x80000000u, kCapacity = (PageSize - sizeof(uint32_t)) / sizeof(Entry) };
    struct LeafNode {
        Entry* Entries() { return reinterpret_cast<Entry*>(this); }

        uint32_t& CountAndFlags() {
            return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + PageSize - sizeof(uint32_t));
        }
    };

    static bool TryInsertAt(LeafNode* leaf, const Entry& entry, uint32_t index);
};

typedef BSStaticTriShapeDB::Index::Entry TriShapeEntry;
typedef PGFSEDL<TriShapeEntry, BSResource::ID, 4096> TriShapePageFormat;
static_assert(sizeof(TriShapeEntry) == 0x28, "static tri-shape leaf entry stride");

// src: PC_PDB_2019 0x141c8d220
template <>
bool TriShapePageFormat::TryInsertAt(LeafNode* leaf, const TriShapeEntry& entry, uint32_t index)
{
    const uint32_t count = leaf->CountAndFlags() & ~kLeafBit;
    if (count < kCapacity) {
        const uint32_t entriesToMove = count - index;
        if (entriesToMove) {
            const uint32_t bytesToMove = entriesToMove * sizeof(TriShapeEntry);
            memmove_s(leaf->Entries() + index + 1, bytesToMove, leaf->Entries() + index, bytesToMove);
        }
        new (leaf->Entries() + index) TriShapeEntry(entry);
        leaf->CountAndFlags() = (count + 1) | kLeafBit;
        return true;
    }
    return false;
}
}
}   // namespace f4m_141c8d220

// @f4 0x141c8df60
namespace f4m_141c8df60 {
// Layouts: PC_PDB_2019 class facts (credit mathisto), names and offsets as the PDB gives them.

// the thread's memory-context word (.tls offset 0x9c0); the symbol map has no name for it
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// sets the thread's memory context for a scope and puts the old one back at exit
struct MemoryContextScope {   // src: reasoned (save/set/restore of the context word)
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;   // src: reasoned
};

template <class T>
class BSTAtomicValue {
public:
    T Value;   // 0x0
};

template <class T> class NiPointer;
class NiNode;

namespace BSResource {
    class Location;
    struct DAP;
    enum ErrorCode {};
    class Stream;

    struct FileID {
        unsigned int uiFile;   // 0x0
        unsigned int uiExt;    // 0x4
    };
    struct ID : public FileID {
        unsigned int uiDir;    // 0x8
        ID(const char* apNameText);   // src: map (exe symbol name)
    };

    template <class S, class C>
    class Entry;

    struct EntryDBBaseUtil {
        Location* pRootLocation;           // 0x0
        unsigned int ResourcePriorityBase; // 0x8
        bool bAllowDeadLoadSkipping;       // 0xc
    };

    template <class Traits, class DB>
    struct EntryDBTraits {
        struct CArgs {
            typename Traits::ArgsType UserArgs;   // 0x00
            BSFixedString NameText;               // 0x10
        };
    };

    template <class Traits> class EntryDB;

    template <class E>
    class EntryQueue {
    public:
        BSNonReentrantSpinLock Lock;   // 0x00
        E* pHead;                      // 0x08
        E** ppTail;                    // 0x10
    };

    template <class E, unsigned int N>
    class EntryBucketQueue {
    public:
        EntryQueue<E> Buckets[N];      // 0x00
        volatile unsigned int uiStep;  // src: PC_PDB_2019 EntryBucketQueue::uiStep volatile
    };

    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
            unsigned int State;           // 0x08
            PostFlushNotify* pNext;       // 0x10
        };
        virtual ~IEntryDB();
        EntryBucketQueue<PostFlushNotify, 8> PostFlushNotifyQueue;   // 0x08
    };

    template <class S, class C, class P, unsigned int N>
    struct EntryCacheTraits;

    template <class T>
    class REntryCache;

    template <class S, class C, class P, unsigned int N>
    class __declspec(align(128)) REntryCache<EntryCacheTraits<S, C, P, N> > {
    public:
        BSTAtomicValue<unsigned int> Ctrl;   // PDB: BSTAtomicValue<unsigned int volatile>   // 0x00
        Entry<S, C>** ppTable;                        // 0x08
        unsigned int TableSize;                       // 0x10
        unsigned int TombstoneCount;                  // 0x14
        unsigned int Active;                          // 0x18
        unsigned int MaxActive;                       // 0x1c
        unsigned int Misses;                          // 0x20
    };

    template <class E, class DB>
    class RHandleType;

    template <class H, unsigned int N>
    struct StreamerTraits;

    template <class E, class DB, unsigned int N>
    struct StreamerTraits<RHandleType<E, DB>, N> {
        struct __declspec(align(64)) StreamRequest {
            unsigned __int64 KeyHigh;        // 0x00
            unsigned __int64 KeyLow;         // 0x08
            StreamRequest* pLeft;            // 0x10
            StreamRequest* pRight;           // 0x18
            StreamRequest** ppRoot;          // 0x20
            unsigned __int64 ParentAndBlack; // 0x28
            StreamRequest** ppTableSlot;     // 0x30
            E* pEntry;                       // 0x38
        };
    };
}

namespace BSTLocklessQueue {
    template <class T, unsigned int N, unsigned int F>
    struct PtrMultiProdCons {
        T* QueueA[N];
        __declspec(align(128)) volatile unsigned int uiQueueStart;
        __declspec(align(128)) volatile unsigned int uiQueueFetched;
        __declspec(align(128)) volatile unsigned int uiQueueEnd;
        __declspec(align(128)) volatile unsigned int uiQueueAlloced;
    };

    template <class Q, class T, unsigned int N, unsigned int F>
    struct ObjQueueBase {
        T ObjectA[N];
        Q Queued;
        Q Free;
    };

    template <class T, unsigned int N, unsigned int F>
    struct ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, N * 2, F>, T, N, F> {};
}

namespace BSResource {
    template <class H, unsigned int N>
    class Streamer;

    template <class S, class C, class DB, unsigned int N>
    class Streamer<RHandleType<Entry<S, C>, DB>, N> {
    public:
        typedef typename StreamerTraits<RHandleType<Entry<S, C>, DB>, N>::StreamRequest StreamRequest;
        StreamRequest* pTableA[N * 2];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, N, 0> Queue;
        C CArgsA[N];
        BSNonReentrantSpinLock SchedProtect;
        StreamRequest RescheduleSearchRequest;
        BSTAtomicValue<unsigned int> IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };

    template <class Traits>
    struct EntryDBBase;
}

enum ENUM_LOD_MULT {};

namespace BSModelDB {
    // src: PC_PDB_2019 BSModelDB::DBTraits
    struct DBTraits {
        // src: PC_PDB_2019 BSModelDB::DBTraits::ArgsType
        struct ArgsType {
            ENUM_LOD_MULT eLODFadeMult;   // 0x0
            unsigned int uiLoadLevel;     // 0x4
            bool bPrepareAfterLoad : 1;   // 0x8
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
    BSResource::ErrorCode Demand(const char* apNameText, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> >& arResult, const DBTraits::ArgsType& arArgs);
}

namespace BSResource {
    // src: PC_PDB_2019 EntryDBBase<EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > >
    template <>
    struct EntryDBBase<EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > >
        : public EntryDBBaseUtil, public BSModelDB::DBTraits {
        typedef EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs CArgs;
        typedef Entry<NiPointer<NiNode>, CArgs> EntryType;
        REntryCache<EntryCacheTraits<NiPointer<NiNode>, CArgs, DAP, 64> > ECache;                   // 0x80
        Streamer<RHandleType<EntryType, EntryDB<BSModelDB::DBTraits> >, 4096> EStreamer;             // 0x100
        EntryBucketQueue<EntryType, 512> ReleaseQueue;                                              // 0x88600
    private:
        friend class EntryDB<BSModelDB::DBTraits>;
        friend ErrorCode BSModelDB::Demand(const char* apNameText, RHandleType<EntryType, EntryDB<BSModelDB::DBTraits> >& arResult, const BSModelDB::DBTraits::ArgsType& arArgs);
        ErrorCode Demand(const char* apNameText, const ID& arID, RHandleType<EntryType, EntryDB<BSModelDB::DBTraits> >& arResult, bool abForceReload, const BSModelDB::DBTraits::ArgsType& arArgs);   // src: map (exe symbol name); parameter names src: reasoned
    };

    // src: PC_PDB_2019 EntryDB<BSModelDB::DBTraits> (first two bases; the singleton base after them is not used here)
    template <>
    class EntryDB<BSModelDB::DBTraits>
        : public IEntryDB, public EntryDBBase<EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > > {
    public:
        typedef EntryDBBase<EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > > Base;
        // the kept copy is 0x141c90e60: the name's ID, then the base's Demand
        // NOT QUEUEABLE: __forceinline only because VS2012 /O2 will not inline this wrapper in a one-file build
        __forceinline ErrorCode Demand(const char* apNameText, RHandleType<Base::EntryType, EntryDB<BSModelDB::DBTraits> >& arResult, bool abForceReload, const BSModelDB::DBTraits::ArgsType& arArgs)
        {
            return Base::Demand(apNameText, ID(apNameText), arResult, abForceReload, arArgs);
        }

    };

    const char* PrepareName(char* apBuffer, unsigned int auiSize, const char* apNameText, const char* apPrefix);   // src: map (exe symbol name); parameter names src: reasoned
}

extern BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;   // the model database instance
inline BSResource::EntryDB<BSModelDB::DBTraits>* QModelDB() { return DAT_1458cd0a0; }   // src: reasoned (singleton accessor)
extern bool DAT_145e4fcb0;   // src: reasoned (switch: pass the name and force a reload)

namespace BSModelDB {
    typedef BSResource::EntryDBBase<BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> > >::EntryType EntryType;   // src: reasoned
    typedef BSResource::RHandleType<EntryType, BSResource::EntryDB<DBTraits> > HandleType;   // src: reasoned

    // src: PC_PDB_2019 (BSModelDB::NameContext; constructor 0x141c8d6b0, empty destructor 0x141c8d6f0); member names reasoned
    class NameContext {
    public:
        NameContext(const char* apNameText) { pName = BSResource::PrepareName(acBuffer, sizeof(acBuffer), apNameText, "meshes\\"); }
        ~NameContext() {}

        char acBuffer[260];      // 0x000
        const char* pName;       // 0x108
    };

    void Prepare(HandleType& arHandle, const DBTraits::ArgsType& arArgs);   // src: map (exe symbol name); parameter names src: reasoned

    // src: PC_PDB_2019 0x141c8df60
    BSResource::ErrorCode Demand(const char* apNameText, HandleType& arResult, const DBTraits::ArgsType& arArgs)
    {
        MemoryContextScope kContext(0x10);
        BSResource::ErrorCode eError = BSResource::ErrorCode(1);
        if (apNameText && *apNameText) {
            NameContext ctx(apNameText);
            BSResource::ID id(ctx.pName);
            bool bForce = DAT_145e4fcb0;
            if (bForce)
                eError = QModelDB()->Demand(ctx.pName, arResult, bForce, arArgs);

            else
                eError = QModelDB()->Base::Demand(0, id, arResult, false, arArgs);
            if (eError == 0)
                Prepare(arResult, arArgs);
        }
        return eError;
    }
}
}   // namespace f4m_141c8df60
