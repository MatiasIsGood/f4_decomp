// src/f4staging/f4blk_141c90000_6_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x141c96760
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141c96760 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)
class NiTexture;

template <class TObjectType, class TPolicyType>
class BSTSmartPointer;

struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    class Stream;
}

// src: PDB 1.10.155 (the smart pointer: the member, the constructor, the destructor, the assignments and the conversions)
template <class TObjectType>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObjectType* apObject) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }

    NiPointer& operator=(TObjectType* apObject)
    {
        if (m_pObject != apObject)
        {
            TObjectType* pPrevious = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            TObjectType* pPrevious = m_pObject;
            TObjectType* pObject = arOther.m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    TObjectType* m_pObject;
};

// src: PDB 1.10.155 (the base and the layout up to the members used)
class NiTexture : public NiRefObject
{
};

namespace BSGraphics
{
    // src: PDB 1.10.155 (struct, members)
    struct TextureHeader
    {
        TextureHeader() : ui64(0) {}

        union
        {
            unsigned __int64 ui64;
            struct
            {
                unsigned short uiHeight;
                unsigned short uiWidth;
                unsigned char uiMipCount;
                unsigned char uiFormat;
                unsigned char uiFlags;
                unsigned char uiTilemode;
            };
        };
    };
}

namespace BSTextureDB
{
    // src: PDB 1.10.155 (struct, member and method names)
    struct DBTraits
    {
        class ArgsType
        {
        public:
            ArgsType() {}
            ArgsType(unsigned int auiLoadLevel, bool abIsCubeMap, bool abReplicateCubeMap, bool abIsDDX, bool abIsSRGB, bool aAllowDegrade)
                : uiLoadLevel(auiLoadLevel), bIsCubeMap(abIsCubeMap), bReplicateCubeMap(abReplicateCubeMap),
                  bIsDDX(abIsDDX), bIsSRGB(abIsSRGB), AllowDegrade(aAllowDegrade)
            {
            }
            ArgsType(const ArgsType& aRhs)
                : uiLoadLevel(aRhs.uiLoadLevel), bIsCubeMap(aRhs.bIsCubeMap), bReplicateCubeMap(aRhs.bReplicateCubeMap),
                  bIsDDX(aRhs.bIsDDX), bIsSRGB(aRhs.bIsSRGB), AllowDegrade(aRhs.AllowDegrade)
            {
            }

            unsigned int uiLoadLevel;
            bool bIsCubeMap;
            bool bReplicateCubeMap;
            bool bIsDDX;
            bool bIsSRGB;
            bool AllowDegrade;
        };

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, const char* apName, const ArgsType& arArgs, NiPointer<NiTexture>& arResult);
    };
}

namespace BSResource
{
    class Stream;
    class AsyncStream;
    class ICacheDriveOp;
    struct Info;
    struct BSEventFlag;
    struct Location;
    enum SeekMode {};

    // src: PDB 1.10.155 (enumeration and enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    // src: PDB 1.10.155 (struct, members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (the resource identifier: its members)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (the directory-and-path members used)
    struct DAP
    {
    };

    // src: PDB 1.10.155 (the atomic value: its volatile member)
    template <class TValueType>
    struct BSTAtomicValue
    {
        volatile TValueType Value;
    };

    // src: PDB 1.10.155 (class, virtual slots, members)
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info& arInfo);

        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    // src: PDB 1.10.155 (the stream base: its virtual slots to the tagged-read pair)
    class Stream : public StreamBase
    {
    public:
        virtual ~Stream();
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream) const = 0;
        virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 aui64Size, unsigned __int64& arRead) const = 0;
        virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 aui64Size, unsigned __int64 aui64Offset, unsigned __int64& arRead) const;
        virtual ErrorCode DoWrite(const void* apBuffer, unsigned __int64 aui64Size, unsigned __int64& arWritten) const = 0;
        virtual ErrorCode DoSeek(__int64 ai64Offset, SeekMode aeMode, unsigned __int64& arPosition) const = 0;
        virtual ErrorCode DoSetEndOfStream();
        virtual ErrorCode DoPrefetchAt(unsigned __int64 aui64Offset, unsigned __int64 aui64Size, unsigned int auiCount) const;
        virtual ErrorCode DoStartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 aui64Size, unsigned __int64 aui64Offset, unsigned int auiCount, volatile unsigned int* apEvent, unsigned int& arRead, BSEventFlag* apFlag) const;
        virtual ErrorCode DoWaitTags(volatile unsigned int* apEvent, unsigned int auiCount, BSEventFlag* apFlag) const;
        virtual ErrorCode DoPrefetchAll(unsigned int auiCount) const;
        virtual bool DoGetName(BSFixedString& arName) const;
        virtual ErrorCode DoCreateAsync(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& arStream) const;
        virtual bool DoQTaggedPrioritizedReadSupported() const;
        virtual ErrorCode DoCreateOp(BSTSmartPointer<ICacheDriveOp, BSTSmartPointerIntrusiveRefCount>& arOp, const char* apName) const;
        virtual bool DoGetIsFromArchive() const;
    };
}

// src: PDB 1.10.155 (the intrusive smart pointer over its reference-count policy)
template <class TObjectType, class TPolicyType>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { TPolicyType::Release(pPtr); }

    TObjectType* operator->() const { return pPtr; }
    TObjectType& operator*() const { return *pPtr; }

    TObjectType* pPtr;
};

// src: PDB 1.10.155 (the intrusive reference-count policy)
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(BSResource::Stream* pStream)
    {
        if (pStream)
        {
            unsigned int uiCount = pStream->uiFlags;
            unsigned int uiNewCount;
            unsigned int uiExpectedCount;
            do
            {
                uiExpectedCount = uiCount;
                uiNewCount = uiCount - 0x1000;
                uiCount = _InterlockedCompareExchange(reinterpret_cast<long*>(&pStream->uiFlags), uiNewCount, uiExpectedCount);
            } while (uiCount != uiExpectedCount);
            if ((uiNewCount & 0xfffff000) == 0)
                delete pStream;
        }
    }
};

namespace BSResource
{
    // src: PDB 1.10.155 (struct, members)
    struct EntryBase
    {
        ID NameID;
        BSTAtomicValue<unsigned int volatile> Ctrl;
        BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> pStream;
    };

    // src: PDB 1.10.155 (the entry base fields and the data member)
    template <class TValueType, class TArgsType>
    class Entry : public EntryBase
    {
    public:
        Entry* pNext;
        TValueType Data;
        unsigned int UserFlags;
    };

    // src: PDB 1.10.155 (the entry database traits)
    template <class TDBTraits, class TEntryDBType>
    struct EntryDBTraits
    {
        struct CArgs
        {
            typename TDBTraits::ArgsType UserArgs;
            BSFixedString NameText;
        };
    };

    template <class TTraitsType>
    class EntryDB;

    // src: PDB 1.10.155 (the release queue and its bucket push)
    template <class TEntryType>
    class EntryQueue
    {
    public:
        void Push(TEntryType* pEntry);

        unsigned char unknown000[0x8];
        TEntryType* pHead;
        TEntryType** ppTail;
    };

    // src: PDB 1.10.155 (struct, members)
    template <class TEntryType, unsigned int kBucketCount>
    class EntryBucketQueue
    {
    public:
        void Push(TEntryType* apEntry, unsigned int auiOffset)
        {
            unsigned int uiBucket = auiOffset;
            uiBucket += uiStep;
            Buckets[uiBucket % kBucketCount].Push(apEntry);
        }

        EntryQueue<TEntryType> Buckets[kBucketCount];
        volatile unsigned int uiStep;
    };

    // src: PDB 1.10.155 (the database base helper: the bucket step)
    struct EntryDBBaseUtil
    {
        Location* pRootLocation;
        unsigned int ResourcePriorityBase;
        bool bAllowDeadLoadSkipping;

        enum RequestAction
        {
            RA_NONE = 0,
            RA_LOAD = 1
        };

        ErrorCode DemandEntryAction(const char* apName, EntryBase* pEntry, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream, RequestAction& arAction, bool abFlag) const;
        static void PostDemandEntryAction(EntryBase* pEntry);
        static bool ReleaseEntryAction(EntryBase* pEntry);
        static ErrorCode RequestUserCreateAction(EntryBase* pEntry);
        static ErrorCode RequestUserCreateAction(EntryBase* pEntry, const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream);
    };

    namespace SDirectory2
    {
        class Cursor;

        // src: PDB 1.10.155 (the handle policy: its release)
        struct HandlePolicy
        {
            static void ReleaseReader(Cursor* pCursor);
        };

        // src: PDB 1.10.155 (the reader handle policy)
        struct ReaderHandlePolicy : HandlePolicy
        {
            static void Release(Cursor* pCursor) { HandlePolicy::ReleaseReader(pCursor); }
        };

        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
        bool Exists(Cursor& arCursor, const ID& arID);
    }

    typedef EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > TextureTraits;
    typedef Entry<NiPointer<NiTexture>, TextureTraits::CArgs> TextureEntry;

    // src: PDB 1.10.155 (the cache traits)
    template <class TValueType, class TArgsType, class TDAPType, unsigned int kCacheSize>
    struct EntryCacheTraits
    {
    };

    typedef EntryCacheTraits<NiPointer<NiTexture>, TextureTraits::CArgs, DAP, 64> TextureCacheTraits;

    // src: PDB 1.10.155 (the cache: its control word and lookups)
    template <class TTraitsType>
    class REntryCache
    {
    public:
        template <class TFunctorType>
        TextureEntry* Acquire(const ID& arID, const TFunctorType& arFunctor);
        TextureEntry* AcquireIfExist(const ID& arID);

        BSTAtomicValue<unsigned int volatile> Ctrl;
        TextureEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        unsigned char unknown024[0x5c];
    };

    typedef REntryCache<TextureCacheTraits> TextureCache;

    template <class TEntryType, class TEntryDBType>
    class RHandleType;

    typedef RHandleType<TextureEntry, EntryDB<BSTextureDB::DBTraits> > TextureHandle;

    template <class TTraitsType>
    struct EntryDBBase;

    // src: PDB 1.10.155 (the database base for the texture traits: the demand entry points)
    template <>
    struct EntryDBBase<EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > > : public EntryDBBaseUtil
    {
        void Release(TextureEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
                ReleaseQueue.Push(apEntry, 63);
        }

        ErrorCode DemandEntry(const char* apNameText, TextureEntry* apEntry, TextureHandle& arResult, const BSTextureDB::DBTraits::ArgsType& arUserArgs, bool abSearchIfNoStream);
        ErrorCode Demand(const char* apNameText, const ID& arNameID, TextureHandle& arResult, bool abCreateIfNotExist, const BSTextureDB::DBTraits::ArgsType& arUserArgs);

        unsigned char unknown010[0x70];
        TextureCache ECache;
        unsigned char unknown100[0x22500];
        EntryBucketQueue<TextureEntry, 64> ReleaseQueue;
        unsigned char unknown22c08[0x78];
    };

    // src: PDB 1.10.155 (class, bases, virtual slots)
    class IEntryDB
    {
    public:
        struct NotifyLoadDone;

        virtual ~IEntryDB();
        virtual void CancelLoads() = 0;
        virtual void FlushReleases() = 0;
        virtual bool DoLoadIfSameOrBetter(unsigned int auiPriority) = 0;
        virtual void DoMergeLoadsFromTo(unsigned int auiFrom, unsigned int auiTo) = 0;
        virtual unsigned int UserFlush(NotifyLoadDone* apNotify, unsigned int auiCount) = 0;

        unsigned char unknown008[0xf8];
    };

    extern EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

    // src: PDB 1.10.155 (the database: its layout up to the members used)
    template <class TDBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<TDBTraits, EntryDB<TDBTraits> > >
    {
    public:
        unsigned char unknown22d80[0x80];
    };
}

extern BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource
{
    // src: PDB 1.10.155 (the resource handle type: its entry member, release and assignment)
    template <class TEntryType, class TEntryDBType>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        ~RHandleType() { Release(pEntry); }

        static void Release(TEntryType* apEntry)
        {
            if (apEntry)
                DAT_1458d0800->Release(apEntry);
        }

        RHandleType& operator=(TEntryType* apEntry)
        {
            TEntryType* pOldEntry = pEntry;
            if (apEntry != pOldEntry)
            {
                pEntry = apEntry;
                Release(pOldEntry);
            }
            return *this;
        }

        bool operator==(TEntryType* apEntry) { return pEntry == apEntry; }
        TEntryType* operator->() const { return pEntry; }

        TEntryType* pEntry;
    };
}

namespace BSTextureStreamer
{
    // src: PDB 1.10.155 (struct, members, methods)
    struct TextureDescHeader
    {
        TextureDescHeader(unsigned short ausChunkOffset);
        ~TextureDescHeader();

        BSResource::ID ID;
        unsigned char ucDataFileIndex;
        unsigned char ucChunkCount;
        unsigned short usChunkOffset;
    };

    // src: PDB 1.10.155 (the chunk description)
    struct ChunkDesc
    {
        ChunkDesc();
        ~ChunkDesc();

        unsigned __int64 uiDataFileOffset;
        unsigned int uiSize;
        unsigned int uiUncompressedSize;
        unsigned short usMipFirst;
        unsigned short usMipLast;
        unsigned int uiPadding;
    };

    // src: PDB 1.10.155 (the streamed texture description and its constructor)
    template <class TNativeType>
    struct NativeDesc : public TextureDescHeader
    {
        NativeDesc() : TextureDescHeader(0), Info() { usChunkOffset = 0x18; }

        BSGraphics::TextureHeader Info;
        ChunkDesc ChunkA[4];
        BSFixedString StreamName;
    };

    bool GetDesc(const BSResource::ID& arID, NativeDesc<BSGraphics::TextureHeader>& arDesc);
    bool DemandLoadForHandle(const BSResource::TextureHandle& arHandle, const char* apName, const NativeDesc<BSGraphics::TextureHeader>& arDesc, bool abIsSRGB, unsigned int auiLoadLevel, bool abAllowDegrade);
}

void FUN_140cb9e00(const BSResource::TextureEntry& arEntry); // src: PDB 1.10.155 0x140cb9e00
BSResource::ErrorCode FUN_141caef40(const BSResource::TextureHandle& arHandle); // src: PDB 1.10.155 0x141caef40, BSTextureStreamer::WaitForStreamedHandle

// src: PDB 1.10.155 (the lookup closure's reader-pointer member and call operator; its own name is the compiler's)
class lambda_e172693833dabca52a34d69e587c0514
{
public:
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>* pReader;
};

// src: PDB 1.10.155 (DemandEntry of the texture database base)
inline BSResource::ErrorCode BSResource::EntryDBBase<BSResource::TextureTraits>::DemandEntry(const char* apNameText, BSResource::TextureEntry* apEntry, BSResource::TextureHandle& arResult, const BSTextureDB::DBTraits::ArgsType& arUserArgs, bool abSearchIfNoStream)
{
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> pcurr;
    BSResource::EntryDBBaseUtil::RequestAction eaction = BSResource::EntryDBBaseUtil::RA_NONE;
    BSResource::ErrorCode eResult = DemandEntryAction(apNameText, apEntry, pcurr, eaction, abSearchIfNoStream);
    arResult = apEntry;
    if (eaction == BSResource::EntryDBBaseUtil::RA_LOAD)
    {
        const char* pcName = apNameText;
        BSFixedString streamName;
        if (!pcName || !*pcName)
        {
            if (pcurr->DoGetName(streamName))
                pcName = streamName.QString();
        }
        BSTextureDB::DBTraits::Create(pcurr, pcName, arUserArgs, apEntry->Data);
        BSResource::EntryDBBaseUtil::PostDemandEntryAction(apEntry);
    }
    return eResult;
}

// src: PDB 1.10.155 (Demand of the texture database base)
inline BSResource::ErrorCode BSResource::EntryDBBase<BSResource::TextureTraits>::Demand(const char* apNameText, const BSResource::ID& arNameID, BSResource::TextureHandle& arResult, bool abCreateIfNotExist, const BSTextureDB::DBTraits::ArgsType& arUserArgs)
{
    BSResource::ErrorCode eResult = BSResource::EC_NOT_EXIST;
    BSResource::TextureEntry* pEntry = nullptr;
    if (abCreateIfNotExist)
    {
        pEntry = ECache.Acquire(arNameID, f4m_141c96760::FUN_140cb9e00);
    }
    else
    {
        pEntry = ECache.AcquireIfExist(arNameID);
        if (!pEntry)
        {
            BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> reader = BSResource::SDirectory2::GetReader();
            if (BSResource::SDirectory2::Exists(*reader, arNameID))
            {
                lambda_e172693833dabca52a34d69e587c0514 aReader;
                aReader.pReader = &reader;
                pEntry = ECache.Acquire(arNameID, aReader);
            }
        }
    }
    if (pEntry)
    {
        if (arResult == pEntry)
            arResult = nullptr;
        eResult = DemandEntry(apNameText, pEntry, arResult, arUserArgs, abCreateIfNotExist);
    }
    return eResult;
}

namespace BSTextureDB
{
    // src: PC_PDB_2019 0x141c96760
    BSResource::ErrorCode Demand(const BSResource::ID& arID, NiPointer<NiTexture>& arResult, bool abIsCubeMap, unsigned int auiLoadLevel, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade)
    {
        BSResource::TextureHandle handle;
        arResult = 0;

        BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> desc;

        BSResource::ErrorCode eResult;
        if (BSTextureStreamer::GetDesc(arID, desc))
        {
            eResult = BSResource::EC_UNSUPPORTED;
            BSResource::TextureEntry* pEntry = DAT_1458d0800->ECache.Acquire(arID, FUN_140cb9e00);
            if (pEntry)
            {
                if (handle == pEntry)
                    handle = nullptr;
                eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pEntry);
            }
            handle = pEntry;
            if (eResult == BSResource::EC_NOT_EXIST)
            {
                if (BSTextureStreamer::DemandLoadForHandle(handle, 0, desc, abIsSRGB, auiLoadLevel, aAllowDegrade))
                    eResult = BSResource::EC_NONE;
                else
                    eResult = BSResource::EC_FILE_ERROR;
            }
            else if (eResult == BSResource::EC_BUSY)
            {
                eResult = FUN_141caef40(handle);
            }
        }
        else
        {
            eResult = DAT_1458d0800->Demand(0, arID, handle, false, DBTraits::ArgsType(auiLoadLevel, abIsCubeMap, abReplicateCubeMap, false, abIsSRGB, aAllowDegrade));
        }

        if (eResult == BSResource::EC_NONE)
            arResult = handle->Data;

        return eResult;
    }
}
}   // namespace f4m_141c96760
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
