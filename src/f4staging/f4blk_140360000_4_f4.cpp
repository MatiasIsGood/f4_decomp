// src/f4staging/f4blk_140360000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <new>

// @f4 0x1403640e0
namespace f4m_1403640e0 {
class ExtraCombinedRefs;
class BSGeometry;
class BSFadeNode;
class QueuedFile;
enum IO_TASK_PRIORITY : int;

namespace BGSCombinedCellGeometryDB {
class Data;
struct DBTraits;
namespace ModelDB {
struct DBTraits;
}
}

namespace BSResource {
class IEntryDB {
public:
    class PostFlushNotify {
    public:
        virtual ~PostFlushNotify();
        virtual void PostFlush();
    };
};

template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
    struct CArgs;
};
template <class T, class Args> class Entry;

template <class T, class DB> class RHandleType {
public:
    RHandleType() : entry(nullptr) {}
    RHandleType(RHandleType&& other) : entry(other.entry) { other.entry = nullptr; }
    ~RHandleType();

private:
    T* entry;
};
}

class QueuedFile {
public:
    virtual ~QueuedFile();

private:
    unsigned char queuedFileFields[0x58];
};

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY priority, QueuedFile* parent, bool startSuspended);
    virtual ~BSQueuedResourceCollectionBase();

protected:
    virtual void DoClearHandles();

private:
    unsigned char queuedCollectionFields[0x20];
};

extern "C" void FUN_141b10d00(BSTArrayBase* array);

struct QueuedHandleArray {
    uint32_t capacity;
    uint32_t alignmentPadding;
    unsigned char inlineStorage[0x30];
    BSTArrayBase count;

    QueuedHandleArray() : capacity(0x80000000) { FUN_141b10d00(&count); }
};

template <class EntryDB, unsigned int policy> class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    explicit BSQueuedResourceCollection(IO_TASK_PRIORITY priority)
        : BSQueuedResourceCollectionBase(priority, nullptr, false), loadIndex(-1) {}
    virtual ~BSQueuedResourceCollection();
    virtual void PostFlush();

private:
    QueuedHandleArray handles;
    uint32_t handleState;
    int loadIndex;
    unsigned char queueTail[0xc];
};

extern const unsigned char DAT_1436e7aac[];

struct ClonedGeometryMap {
    uint32_t tableState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const void* sentinel;
    uint64_t allocatorState;
    void* entries;

    ClonedGeometryMap() : capacity(0), freeCount(0), freeIndex(0), sentinel(DAT_1436e7aac), entries(nullptr) {}
    ~ClonedGeometryMap();
};

class Unknown140362210 {
public:
    Unknown140362210(const Unknown140362210& other);
    ~Unknown140362210();

private:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

typedef Unknown140362210 CombinedRefIDs;

class ExtraCombinedRefs {
public:
    unsigned char extraDataFields[0x48];
    CombinedRefIDs combinedRefIDs;
};

namespace BGSCombinedCellGeometryDB {
typedef BSResource::EntryDB<DBTraits> GeometryDB;
typedef BSResource::Entry<Data*, BSResource::EntryDBTraits<DBTraits, GeometryDB>::CArgs> GeometryEntry;
typedef BSResource::RHandleType<GeometryEntry, GeometryDB> GeometryHandle;
typedef BSQueuedResourceCollection<BSResource::EntryDB<ModelDB::DBTraits>, 2> ModelCollection;

class LoadTask : public ModelCollection {
public:
    LoadTask(GeometryHandle&& entry, unsigned int cellID, const ExtraCombinedRefs* refs, IO_TASK_PRIORITY priority);
    virtual ~LoadTask();

protected:
    virtual void DoClearHandles();

private:
    ClonedGeometryMap clones;
    CombinedRefIDs combinedRefIDs;
    GeometryHandle geometry;
    void* visibility;
    void* loadContext;
    unsigned int loadedCount;
    unsigned int cellID;
    int requestIndex;
};

// src: PC_PDB_2019 0x1403640e0
LoadTask::LoadTask(GeometryHandle&& entry, unsigned int cellID, const ExtraCombinedRefs* refs, IO_TASK_PRIORITY priority)
    : ModelCollection(priority), combinedRefIDs(refs->combinedRefIDs), geometry(static_cast<GeometryHandle&&>(entry)),
      visibility(nullptr), loadContext(nullptr), loadedCount(0), cellID(cellID), requestIndex(-1) {}
}
}   // namespace f4m_1403640e0

// @f4 0x1403641f0
namespace f4m_1403641f0 {
// src: PC_PDB_2019 0x1403641f0

extern void FUN_141b10fd0(BSTArrayHeapAllocator* p);
extern void FUN_141b10d00(BSTArrayBase* p);

template <class T, class TAlloc>
class BSTArray {
public:
    BSTArray()
    {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
    TAlloc alloc;
    BSTArrayBase base;
};

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_0 = 0
};

class QueuedFile {
public:
    virtual ~QueuedFile();
    uint64_t unk08;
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
};

namespace BSResource {
    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
        };
    };

    template <class TTraits>
    class EntryDB {};

    template <class TData, class TCArgs>
    class Entry {};

    template <class TTraits, class TDB>
    struct EntryDBTraits {
        struct CArgs {};
    };

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        RHandleType() : ptr(0) {}
        RHandleType(RHandleType&& other) : ptr(other.ptr) { other.ptr = 0; }
        TEntry* ptr;
    };
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

template <class TEntryDB, int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority)
        : BSQueuedResourceCollectionBase(aePriority, 0, false)
        , unk88(0x80000000)
    {
        FUN_141b10d00(&unkC0);
        unkC8 = -1;
    }

    uint32_t unk88; // +0x88
    uint32_t unk8C;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    BSTArrayBase unkC0; // +0xc0
    uint32_t unkC4; // +0xc4
    int32_t unkC8; // +0xc8
};

class BSGeometry;
class BSFadeNode;
template <class T> class NiPointer { public: T* m_pObject; };
struct BSTDefaultScatterTable {};

extern "C" const uint32_t DAT_1436e7aac;

template <class K, class V, class Table>
class BSTHashMap {
public:
    BSTHashMap()
        : unk0C(0)
        , unk10(0)
        , unk14(0)
        , sentinel(&DAT_1436e7aac)
        , unk28(0)
    {
    }
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0C; // +0x0c (+0xdc)
    uint32_t unk10; // +0x10 (+0xe0)
    uint32_t unk14; // +0x14 (+0xe4)
    const uint32_t* sentinel; // +0x18 (+0xe8)
    uint64_t unk20;
    uint64_t unk28; // +0x28 (+0xf8)
};

namespace BSPrecomputedVisibility {
    class CellVisibilityData;
    struct BSVisDB { struct DBTraits {}; };
}
template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer {};

// src: PC_PDB_2019 0x1403641f0
namespace BGSCombinedCellGeometryDB {
    class Data;
    struct DBTraits {};
    namespace ModelDB {
        struct DBTraits {};
        typedef BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2> QueuedHandles;
    }

    typedef BSResource::RHandleType<BSResource::Entry<Data*, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > DataHandle;
    typedef BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount<BSPrecomputedVisibility::CellVisibilityData> >, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > VisHandle;

    class LoadTask : public ModelDB::QueuedHandles {
    public:
        LoadTask(DataHandle&& amHandle, unsigned int aCellID, IO_TASK_PRIORITY aePriority);

        BSTHashMap<BSGeometry*, NiPointer<BSFadeNode>, BSTDefaultScatterTable> CloneMap; // +0xd0
        BSTArray<unsigned int, BSTArrayHeapAllocator> KeyA; // +0x100
        DataHandle hData; // +0x118
        VisHandle hVis; // +0x120
        uint32_t CloneMapLock; // +0x128
        uint32_t QueuedTasks; // +0x12c
        uint32_t CompletedTasks; // +0x130
        unsigned int CellID; // +0x134
        unsigned int PhysicsHandleIndex; // +0x138
        uint32_t unk13C;
    };

    // src: PC_PDB_2019 0x1403641f0
    LoadTask::LoadTask(DataHandle&& amHandle, unsigned int aCellID, IO_TASK_PRIORITY aePriority)
        : ModelDB::QueuedHandles(aePriority)
        , hData(static_cast<DataHandle&&>(amHandle))
        , hVis()
        , CloneMapLock(0)
        , QueuedTasks(0)
        , CompletedTasks(0)
        , CellID(aCellID)
        , PhysicsHandleIndex(0xffffffff)
    {
    }
}
}   // namespace f4m_1403641f0

// @f4 0x140364600
namespace f4m_140364600 {
extern const void* DAT_142c827e0[];
void FUN_140363210(void*);
struct QueueStorage { QueueStorage() { FUN_140363210(this); } char storage[394240]; };
struct StaticMessageQueueABI {
    const void* const* vtable;
    __declspec(align(128)) char QueueBuffer[394240];
    QueueStorage* pLLQueue;
    StaticMessageQueueABI():vtable(DAT_142c827e0) { pLLQueue=new(QueueBuffer) QueueStorage; }
};
class BSSemaphore {
public:
    HANDLE handle;
    BSSemaphore(long initial,long maximum):handle(CreateSemaphoreA(0,initial,maximum,0)) {}
};
class BSEventFlag {
public:
    HANDLE handle;
    BSEventFlag():handle(CreateEventA(0,TRUE,FALSE,0)) {}
};
class BSCriticalSection {
public:
    CRITICAL_SECTION section;
    BSCriticalSection() { InitializeCriticalSection(&section); }
};
template<class T> class BSTAtomicValue {
public:
    T Value;
    BSTAtomicValue(T value=0) { Value=value; }
};
namespace BGSCombinedCellGeometryDB { namespace Unpacker {
struct ThreadData {
    StaticMessageQueueABI Queue;
    BSSemaphore TaskSema,AvailSema;
    BSEventFlag InternalWorkersPaused,InternalWorkersResumed;
    BSCriticalSection PauseProt;
    BSTAtomicValue<volatile unsigned int> ActiveCount,WorkingCount,ExternalWorkersActive;
    volatile bool bPauseSignal,bExit;
    ThreadData();
};
// src: PC_PDB_2019 0x140364600
ThreadData::ThreadData():TaskSema(0,0x40000000),AvailSema(8192,8192),bPauseSignal(false),bExit(false) {}
} }
}   // namespace f4m_140364600
