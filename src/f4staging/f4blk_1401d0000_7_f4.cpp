// src/f4staging/f4blk_1401d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1401d7010
namespace f4m_1401d7010 {
// LipSynchAnimDB::Demand
// src: PC_PDB_2019 0x1401d7010


class LipSynchAnim;

template <class T, class HandlePolicy>
class BSTSmartPointer {
public:
    T* ptr;
    ~BSTSmartPointer() {
        HandlePolicy::ReleaseReader(ptr);
    }
};

namespace BSResource {

enum ErrorCode {
    kNone = 0,
    kNotExist = 1
};

struct FileID {
    uint32_t file;
    uint32_t ext;
    FileID(uint32_t aFile, uint32_t aExt);
};

struct ID : public FileID {
    uint32_t dir;
    ID(uint32_t aFile, uint32_t aExt, uint32_t aDir)
        : FileID(aFile, aExt), dir(aDir) {}
};

namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy {
    static void ReleaseReader(Cursor* apCursor);
};
BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
bool Exists(Cursor& arCursor, const ID& arID);
} // namespace SDirectory2

template <class EntryT>
struct CursorInitializer {
    BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy>& reader;
    explicit CursorInitializer(BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy>& arReader)
        : reader(arReader) {}
};

template <class DataT, class CArgsT>
class Entry;

template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    RHandleType& operator=(EntryT* apEntry);
};

template <class TraitsT>
class EntryDB;

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {};
};

} // namespace BSResource

namespace LipSynchAnimDB {

struct DBTraits {
    struct ArgsType {};
};

typedef BSResource::EntryDB<DBTraits> EntryDBType;
typedef BSResource::EntryDBTraits<DBTraits, EntryDBType> TraitsType;
typedef BSResource::Entry<LipSynchAnim*, TraitsType::CArgs> EntryType;
typedef BSResource::RHandleType<EntryType, EntryDBType> HandleType;

} // namespace LipSynchAnimDB

extern "C" {
extern uint8_t DAT_1436da0d8;
extern uint32_t DAT_1458dbb84;
extern uint32_t DAT_1458dbba4;
extern LipSynchAnimDB::EntryDBType* DAT_1458d0790;

LipSynchAnimDB::EntryType* FUN_1401d9580(void* apCache, const BSResource::ID& arID);
void FUN_141b715e0(BSResource::SDirectory2::Cursor* apCursor);
bool FUN_1401d7620(const BSResource::ID& arID);

// Cache primitives for the out-of-line REntryCache::Acquire template instantiation.
void EntryCache_Lock(void* apCache);
void EntryCache_Unlock(void* apCache);
LipSynchAnimDB::EntryType* EntryCache_FindBucket(void* apCache, const BSResource::ID& arID, uint32_t aBucket);
LipSynchAnimDB::EntryType* EntryCache_Allocate(void* apCache, const BSResource::ID& arID);
bool EntryCache_TryEvict(void* apCache, uint32_t aBucket);
void EntryCache_InitFromCursor(LipSynchAnimDB::EntryType* apEntry, BSResource::SDirectory2::Cursor* apCursor);
void EntryCache_Insert(void* apCache, LipSynchAnimDB::EntryType* apEntry, uint32_t aBucket);
void EntryCache_AddRef(LipSynchAnimDB::EntryType* apEntry);
void EntryCache_Rehash(void* apCache, uint32_t aNewSize);

// REntryCache::Acquire<CursorInitializer<Entry>> is a header-defined template whose
// out-of-line body lets the compiler prove arInit does not escape into the returned Entry*.
LipSynchAnimDB::EntryType* FUN_1401d7a80(
    void* apCache,
    const BSResource::ID& arID,
    const BSResource::CursorInitializer<LipSynchAnimDB::EntryType>& arInit)
{
    BSResource::SDirectory2::Cursor* pCursor = arInit.reader.ptr;
    uint32_t hash = arID.file ^ arID.ext ^ arID.dir;
    uint32_t bucket = hash & 0x3Fu;
    EntryCache_Lock(apCache);
    LipSynchAnimDB::EntryType* pEntry = EntryCache_FindBucket(apCache, arID, bucket);
    if (pEntry) {
        EntryCache_AddRef(pEntry);
        EntryCache_Unlock(apCache);
        return pEntry;
    }
    for (uint32_t probe = 0; probe < 64; ++probe) {
        uint32_t idx = (bucket + probe) & 0x3Fu;
        pEntry = EntryCache_FindBucket(apCache, arID, idx);
        if (pEntry) {
            EntryCache_AddRef(pEntry);
            EntryCache_Unlock(apCache);
            return pEntry;
        }
        if (EntryCache_TryEvict(apCache, idx)) {
            pEntry = EntryCache_Allocate(apCache, arID);
            if (pEntry) {
                EntryCache_InitFromCursor(pEntry, pCursor);
                EntryCache_Insert(apCache, pEntry, idx);
                EntryCache_AddRef(pEntry);
                EntryCache_Unlock(apCache);
                return pEntry;
            }
        }
    }
    EntryCache_Rehash(apCache, 128);
    pEntry = EntryCache_Allocate(apCache, arID);
    if (pEntry) {
        EntryCache_InitFromCursor(pEntry, pCursor);
        EntryCache_Insert(apCache, pEntry, bucket);
        EntryCache_AddRef(pEntry);
    }
    EntryCache_Unlock(apCache);
    return pEntry;
}
}

inline void BSResource::SDirectory2::ReaderHandlePolicy::ReleaseReader(Cursor* apCursor) {
    FUN_141b715e0(apCursor);
}

namespace BSResource {

template <class TraitsT>
class EntryDBBase {
protected:
    ErrorCode DemandEntry(
        const char* apName,
        LipSynchAnimDB::EntryType* apEntry,
        LipSynchAnimDB::HandleType& arHandle,
        const LipSynchAnimDB::DBTraits::ArgsType& arArgs,
        bool abAsync);

public:
    uint8_t basePad[0x80];
    uint8_t cache[0x80];

    LipSynchAnimDB::EntryType* AcquireEntry(const ID& arID) {
        LipSynchAnimDB::EntryType* pEntry = FUN_1401d9580(cache, arID);
        if (!pEntry) {
            BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy> reader = SDirectory2::GetReader();
            if (SDirectory2::Exists(*reader.ptr, arID)) {
                pEntry = FUN_1401d7a80(cache, arID, CursorInitializer<LipSynchAnimDB::EntryType>(reader));
            }
        }
        return pEntry;
    }

    ErrorCode Demand(const ID& arID, LipSynchAnimDB::HandleType& arHandle) {
        ErrorCode err = kNotExist;
        LipSynchAnimDB::EntryType* pEntry = AcquireEntry(arID);
        if (pEntry) {
            if (arHandle.pEntry == pEntry) {
                arHandle = 0;
            }
            LipSynchAnimDB::DBTraits::ArgsType args;
            err = DemandEntry(0, pEntry, arHandle, args, false);
        }
        return err;
    }
};

struct IEntryDB {
    uint8_t pad00[0x100];
};

template <>
class EntryDB<LipSynchAnimDB::DBTraits> : public IEntryDB, public EntryDBBase<LipSynchAnimDB::TraitsType> {
};

} // namespace BSResource

namespace LipSynchAnimDB {

// src: PC_PDB_2019 0x1401d7010
BSResource::ErrorCode Demand(const BSResource::ID& arID, HandleType& arHandle) {
    BSResource::ErrorCode err = BSResource::kNotExist;
    if (DAT_1436da0d8) {
        BSResource::ID id(arID.file, DAT_1458dbb84, arID.dir);
        err = DAT_1458d0790->Demand(id, arHandle);
    }
    bool bTryLip = (err == BSResource::kNotExist) ? !FUN_1401d7620(arID) : false;
    if (bTryLip) {
        BSResource::ID id(arID.file, DAT_1458dbba4, arID.dir);
        return DAT_1458d0790->Demand(id, arHandle);
    }
    return err;
}

} // namespace LipSynchAnimDB
}   // namespace f4m_1401d7010

// @f4 0x1401d7270
namespace f4m_1401d7270 {
class LipSynchAnim;

namespace BSExternalAudioIO {

struct BSIntrusiveRefCounted {
    uint32_t uiRefCount;

    uint32_t IncRef() {
        return static_cast<uint32_t>(_InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)));
    }
};

struct ExternalLoad : public BSIntrusiveRefCounted {
    uint32_t uiBufferSize;
    uint32_t uiSourceSize;
    uint32_t uiStreamOffset;
    void* pBuffer;
};

class ExternalIOInterface {
public:
    virtual ~ExternalIOInterface();
    virtual int Request(const void* arNameID, ExternalLoad*& apPayload) const = 0;
};

} // namespace BSExternalAudioIO

class LipSynchAnim {
public:
    uint32_t uiNumFrames;
    uint32_t uiSampleRate;
    uint32_t uiDataSize;
    uint32_t uiFlags;
    void* pPhonemeData;
    void* pIntensityData;
    void* pLipData;
    bool bIsDataReady;
    BSExternalAudioIO::ExternalLoad externalLoad;
};

namespace LipSynchAnimDB {

struct DBTraits {
    struct ArgsType {
        uint64_t uiUserArgs;
    };
    struct UDBTraits {
        void* pTraitsData[32];
    };
};

} // namespace LipSynchAnimDB

class LipSynchAnimObjQueueBase {
public:
    void* pQueueStorage[896];
};

namespace BSResource {

enum ErrorCode {
    kNone = 0,
};

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    uint32_t uiDir;
};

struct EntryBase {
    ID nameID;
    volatile uint32_t uiFlags;  // state bits 28-30, changed by the loader threads
    uint64_t stateData[2];

    bool IsLoaded() const {
        uint32_t state = uiFlags & 0x70000000u;
        return state == 0x30000000u || state == 0x40000000u;
    }
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t uiResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};

template <class TraitsT>
class EntryDB;

template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
    typedef typename TraitsT::UDBTraits UDBTraits;
};

template <class EntryT>
class EntryQueue {
public:
    uint32_t uiLock;
    EntryT* pHead;
    EntryT** ppTail;

    void Push(EntryT* apEntry);
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint64_t s = static_cast<uint64_t>(uiStep + (BUCKETS - 1U));
        Buckets[s % BUCKETS].Push(apEntry);
    }
};

template <class EntryT, class DBT>
class RHandleType;

typedef Entry<
    LipSynchAnim*,
    EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs
> TargetEntry;

typedef RHandleType<TargetEntry, EntryDB<LipSynchAnimDB::DBTraits> > TargetHandle;

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };
};

template <class HandleT, uint32_t N>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, N>::StreamRequest ReqT;
    typedef EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs ArgsT;

    ReqT* pTableA[N * 2];
    LipSynchAnimObjQueueBase Queue;
    ArgsT CArgsA[N];
    uint32_t uiSchedProtect;
    uint32_t uiSchedFlags[15];
    ReqT RescheduleSearchRequest;
    volatile uint32_t uiIDGen;
    uint32_t uiReserved;
    ReqT* pRoot;
    ReqT* pLowest;
    ReqT* pTombstone;
    uint32_t uiTableActive;
    void* pStreamerTail[7];
};

template <class TraitsT, class EntryT>
struct REntryCache {
    uint32_t uiCacheSize;
    void* pCacheTable;
    uint64_t uiMask;
    uint32_t uiCount;
    uint32_t uiEntryCount;
    void* pCacheAux[12];
};

struct IEntryDB {
    virtual ~IEntryDB();
    void* pInterfaceState[3];
};

template <class Traits, class EntryT>
struct EntryDBBase : public IEntryDB, public EntryDBBaseUtil, public Traits::UDBTraits {
    void* pBaseReserved[14];
    REntryCache<Traits, EntryT> Cache;
    Streamer<TargetHandle, 64> Stream;
    EntryBucketQueue<EntryT, 2> ReleaseQueue;
};

template <>
class EntryDB<LipSynchAnimDB::DBTraits>
    : public EntryDBBase<
          EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >,
          TargetEntry> {
};

} // namespace BSResource

extern "C" BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;

namespace BSResource {

template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;

    RHandleType() : pEntry(nullptr) {}
    ~RHandleType() {
        if (pEntry) {
            DBT* db = DAT_1458d0790;
            if (EntryDBBaseUtil::ReleaseEntryAction(pEntry)) {
                db->ReleaseQueue.Push(pEntry);
            }
        }
    }

    operator bool() const { return pEntry != nullptr; }
    EntryT* operator->() const { return pEntry; }
};

} // namespace BSResource

namespace LipSynchAnimDB {

BSResource::ErrorCode Request(const BSResource::ID& arNameID, BSResource::TargetHandle& arHandle);

class LipAudioInterface : public BSExternalAudioIO::ExternalIOInterface {
public:
    virtual ~LipAudioInterface();
    virtual BSResource::ErrorCode Request(const BSResource::ID& arNameID, BSExternalAudioIO::ExternalLoad*& apPayload) const;
};

} // namespace LipSynchAnimDB

// src: PC_PDB_2019 0x1401d7270
BSResource::ErrorCode LipSynchAnimDB::LipAudioInterface::Request(
    const BSResource::ID& arNameID,
    BSExternalAudioIO::ExternalLoad*& apPayload) const
{
    BSResource::TargetHandle hlipAnim;
    BSResource::ErrorCode err = LipSynchAnimDB::Request(arNameID, hlipAnim);
    if (err == BSResource::kNone && hlipAnim && hlipAnim->IsLoaded()) {
        BSResource::TargetEntry* pEntry = hlipAnim.pEntry;
        if (pEntry->data) {
            pEntry->data->externalLoad.IncRef();
            apPayload = &pEntry->data->externalLoad;
        }
    }
    return err;
}
}   // namespace f4m_1401d7270
