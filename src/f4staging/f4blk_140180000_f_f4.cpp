// src/f4staging/f4blk_140180000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14018f8e0
namespace f4m_14018f8e0 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(BSFixedString&&);
    ~BSFixedString();

    const char* pData;
};

class NiNode;

template <class T>
class NiPointer
{
public:
    T* pObject;
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()      { Policy::ReleaseReader(pObject); }
    T& operator*() const    { return *pObject; }

    T* pObject;
};

namespace BSModelDB
{
    enum ENUM_LOD_MULT
    {
        LOD_MULT_FULL
    };

    struct DBTraits
    {
        struct ArgsType
        {
            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        ERROR_NONE = 0,
        ERROR_NOT_FOUND = 1,
        ERROR_INVALID = 2,
        ERROR_MEMORY = 3,
        ERROR_IO = 4,
        ERROR_BAD_SIZE = 5,
        ERROR_BUSY = 6
    };

    struct FileID
    {
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        ID(const char* apName);
        ID(unsigned int auiFile, unsigned int auiExt, unsigned int auiDir)
            : FileID(auiFile, auiExt), uiDir(auiDir) { }

        unsigned int uiDir;
    };

    const char* PrepareName(char* apBuffer, unsigned int auiLength,
        const char* apName, const char* apPrefix);

    struct EntryBase
    {
        unsigned long long unk00;
        unsigned long long unk08;
        unsigned long long unk10;
    };

    struct EntryDBBaseUtil
    {
        enum RequestAction
        {
            REQUEST_NONE = 0,
            REQUEST_QUEUE = 1
        };

        ErrorCode RequestEntryAction(EntryBase* apEntry, RequestAction& areAction,
            unsigned int auiFlags) const;
        static bool ReleaseEntryAction(EntryBase* apEntry);

        struct Location* pRootLocation;
        unsigned int ResourcePriorityBase;
        bool bAllowDeadLoadSkipping;
    };

    template <class Traits> class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
            unsigned long long unk00;
        };
    };

    template <class DataT, class ArgsT>
    class Entry : public EntryBase
    {
    public:
        Entry<DataT, ArgsT>* pNext;
        DataT Data;
        unsigned int UserFlags;
    };

    template <class EntryT>
    struct EntryQueue
    {
        void Push(EntryT* apEntry);

        unsigned int Lock;
        EntryT* pHead;
        EntryT** ppTail;
    };

    template <class EntryT, unsigned int BUCKETS>
    struct EntryBucketQueue
    {
        void Push(EntryT* apEntry)
        {
            unsigned int index = uiStep + (BUCKETS / 2U);
            index += (BUCKETS / 2U - 1U);
            index &= (BUCKETS - 1U);
            Buckets[index].Push(apEntry);
        }

        EntryQueue<EntryT> Buckets[BUCKETS];
        volatile unsigned int uiStep;
        unsigned long long unkTail[15];
    };

    struct DAP
    {
        unsigned long long unk00;
    };

    template <class DataT, class ArgsT, class PolicyT, unsigned int BUCKETS>
    struct EntryCacheTraits
    {
        unsigned long long unk00;
    };

    template <class CacheTraits>
    class REntryCache
    {
    public:
        typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits,
            EntryDB<BSModelDB::DBTraits> >::CArgs> EntryType;

        EntryType* AcquireIfExist(ID const& arID);
        template <class FunctorT>
        EntryType* Acquire(ID const& arID, FunctorT const& arFunctor);

        unsigned int Ctrl;
        EntryType** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        unsigned int unk24;
        unsigned long long unk28[11];
    };

    template <class EntryT, class DB>
    class RHandleType;

    template <class Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits,
            EntryDB<BSModelDB::DBTraits> >::CArgs> EntryType;

        ErrorCode QueueToStreamer(const char* apName, EntryType* apEntry,
            unsigned int auiFlags,
            BSModelDB::DBTraits::ArgsType const& arArgs);

        unsigned long long unkTraits[14];
        REntryCache<EntryCacheTraits<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits,
            EntryDB<BSModelDB::DBTraits> >::CArgs, DAP, 64> > ECache;
        unsigned long long unkStreamer[69792];
        EntryBucketQueue<EntryType, 512> ReleaseQueue;
    };

    template <class Traits>
    class EntryDB
    {
    public:
        unsigned long long unkIEntryDB[32];
        EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > > Base;
    };

    namespace SDirectory2
    {
        class Cursor;

        class HandlePolicy
        {
        public:
            static void ReleaseReader(Cursor* apCursor);
        };

        struct ReaderHandlePolicy : public HandlePolicy
        {
        };

        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
        bool Exists(Cursor& arCursor, ID const& arID);
    }
}

extern BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;
extern unsigned int DAT_1458d4728;
extern void (*DAT_1436d8c38)();

namespace BSResource
{
    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        RHandleType(EntryT* apEntry) : pEntry(apEntry) { }
        RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) { arOther.pEntry = 0; }
        ~RHandleType()
        {
            if (pEntry != 0)
            {
                EntryDB<BSModelDB::DBTraits>* pDB = DAT_1458cd0a0;
                if (EntryDBBaseUtil::ReleaseEntryAction(pEntry))
                {
                    pDB->Base.ReleaseQueue.Push(pEntry);
                }
            }
        }

        EntryT* pEntry;
    };
}

class QueuedFile
{
};

class BSQueuedResourceCollectionBase : public QueuedFile
{
};

template <class T, class Alloc>
class BSTArray
{
public:
    unsigned int Add(T&& arElem);
    unsigned int uiFlags;
    unsigned int pad04;
    T* pData;
    unsigned int pad10[10];
};

template <unsigned int BYTES>
class BSTSmallArrayHeapAllocator
{
};

template <class DB, unsigned int SLOTS>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef BSResource::Entry<NiPointer<NiNode>,
        typename BSResource::EntryDBTraits<BSModelDB::DBTraits, DB>::CArgs> EntryType;

    struct HandleEntry
    {
        HandleEntry(BSResource::RHandleType<EntryType, DB>&& arHandle, BSFixedString&& arName)
            : Handle(static_cast<BSResource::RHandleType<EntryType, DB>&&>(arHandle))
            , Name(static_cast<BSFixedString&&>(arName))
            , iNext(-1)
        {}

        BSResource::RHandleType<EntryType, DB> Handle;
        BSFixedString Name;
        int iNext;
    };

    void Add(BSResource::RHandleType<EntryType, DB>&& arHandle, bool abBusy,
        BSFixedString&& arName);

    uint8_t unk00[0x78];
    unsigned int uiBusyCount;
    uint8_t unk7c[0x0c];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<0x30> > Entries;
    int iFirstBusy;
};

class TESModel
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual const char* GetModel();

    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

class TESBoundObject
{
public:
    virtual void Unk000();

    unsigned long long unk008[12];
};

class TESGrass : public TESBoundObject, public TESModel
{
public:
    unsigned long long unk070[4];
    unsigned long long Data[4];
};

namespace TESModelDB
{
    void QueueTextureSet(TESModel* apModel, QueuedFile* apQueuedFile,
        unsigned int auiLoadLevel);
}

class lambda_94f3b8e40301ab4a3ff1ae6b97e1f822
{
public:
    lambda_94f3b8e40301ab4a3ff1ae6b97e1f822(
        BSTSmartPointer<BSResource::SDirectory2::Cursor,
            BSResource::SDirectory2::ReaderHandlePolicy>& arReader)
        : pReader(&arReader) { }

    BSTSmartPointer<BSResource::SDirectory2::Cursor,
        BSResource::SDirectory2::ReaderHandlePolicy>* pReader;
};

namespace
{
    struct NameContext
    {
        NameContext(const char* apName)
        {
            pFullName = BSResource::PrepareName(cName,
                static_cast<unsigned int>(sizeof(cName)), apName, "meshes\\");
        }

        char cName[260];
        const char* pFullName;
    };
}

class BGSQueuedGrassModelHandles :
    public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>
{
public:
    void AddRequest(TESGrass* apGrass, BSModelDB::DBTraits::ArgsType const& arArgs);
};


// @f4-second-body 0x1401961c0
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::Add(
    BSResource::RHandleType<EntryType, BSResource::EntryDB<BSModelDB::DBTraits> >&& arHandle,
    bool abBusy,
    BSFixedString&& arName)
{
    if (arHandle.pEntry != 0)
    {
        HandleEntry entry(static_cast<BSResource::RHandleType<EntryType, BSResource::EntryDB<BSModelDB::DBTraits> >&&>(arHandle),
            static_cast<BSFixedString&&>(arName));
        unsigned int uiIdx = Entries.Add(static_cast<HandleEntry&&>(entry));
        if (abBusy)
        {
            ++uiBusyCount;
            HandleEntry* pData = (Entries.uiFlags & 0x80000000) ? reinterpret_cast<HandleEntry*>(&Entries.pData) : Entries.pData;
            pData[uiIdx].iNext = iFirstBusy;
            iFirstBusy = static_cast<int>(uiIdx);
        }
    }
}

// src: PC_PDB_2019 0x14018f8e0
void BGSQueuedGrassModelHandles::AddRequest(TESGrass* apGrass,
    BSModelDB::DBTraits::ArgsType const& arArgs)
{
    typedef BSResource::Entry<NiPointer<NiNode>,
        BSResource::EntryDBTraits<BSModelDB::DBTraits,
            BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> EntryType;
    typedef BSResource::RHandleType<EntryType,
        BSResource::EntryDB<BSModelDB::DBTraits> > HandleType;

    TESModelDB::QueueTextureSet(apGrass, this, arArgs.uiLoadLevel);

    NameContext ctx(apGrass->GetModel());
    BSResource::ID grassID(ctx.pFullName);
    BSResource::ID cellGrassID(grassID.uiFile, grassID.uiExt, DAT_1458d4728);

    BSResource::EntryDB<BSModelDB::DBTraits>* pDB = DAT_1458cd0a0;
    EntryType* pEntry = pDB->Base.ECache.AcquireIfExist(cellGrassID);
    if (pEntry == 0)
    {
        BSTSmartPointer<BSResource::SDirectory2::Cursor,
            BSResource::SDirectory2::ReaderHandlePolicy> reader =
            BSResource::SDirectory2::GetReader();
        if (BSResource::SDirectory2::Exists(*reader, cellGrassID))
        {
            pEntry = pDB->Base.ECache.Acquire(cellGrassID,
                lambda_94f3b8e40301ab4a3ff1ae6b97e1f822(reader));
        }
    }

    if (pEntry != 0)
    {
        BSResource::EntryDBBaseUtil::RequestAction action =
            BSResource::EntryDBBaseUtil::REQUEST_NONE;
        BSResource::ErrorCode eError = pDB->Base.RequestEntryAction(pEntry, action, 1);
        HandleType handle(pEntry);
        if (action == BSResource::EntryDBBaseUtil::REQUEST_QUEUE)
        {
            eError = pDB->Base.QueueToStreamer(0, pEntry, 1, arArgs);
        }

        if (eError == BSResource::ERROR_BUSY)
        {
            (*DAT_1436d8c38)();
        }

        switch (eError)
        {
        case BSResource::ERROR_NONE:
        case BSResource::ERROR_BUSY:
            Add(static_cast<HandleType&&>(handle), eError == BSResource::ERROR_BUSY,
                BSFixedString());
            break;

        default:
            break;
        }
    }
}
}   // namespace f4m_14018f8e0
