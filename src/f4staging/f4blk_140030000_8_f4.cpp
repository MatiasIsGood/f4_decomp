// src/f4staging/f4blk_140030000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x1400382a0
namespace f4m_1400382a0 {
// FUN_1400382a0: fills a run of slots of an array of string pairs with copies of one pair, building each copy in
// place. BSFixedString's copy constructor is bound by name; the pair and the array are private stand-ins in own
// words.

class BSFixedString  // src: symbol map
{
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

struct StringPair
{
    BSFixedString first;
    BSFixedString second;
};

struct StringPairArray
{
    void FUN_1400382a0(uint32_t start, uint32_t count, const StringPair& value);

    StringPair* entries;
};

void StringPairArray::FUN_1400382a0(uint32_t start, uint32_t count, const StringPair& value)
{
    StringPair* slot = entries + start;
    for (uint32_t i = 0; i < count; ++i)
        new (&slot[i]) StringPair(value);
}
}   // namespace f4m_1400382a0

// @f4 0x140038300
namespace f4m_140038300 {
// src: PC_PDB_2019 0x140038300
// BSResource::EntryDBBase<EntryDBTraits<BShkbHkxDB::DBTraits,EntryDB<BShkbHkxDB::DBTraits>>>::DirectoryForEachStream,
// instantiated with the DynamicIdleDataSingleton.cpp lambda that loads every animation-data file of a directory
// except one and adds its names to the lookup (the functor below stands in for that lambda).

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1
    };

    class FileID
    {
    public:
        FileID() : uiFile(0), uiExt(0) {}
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        ID() : uiDir(0) {}
        ID(unsigned int auiFile, unsigned int auiExt, unsigned int auiDir) : FileID(auiFile, auiExt), uiDir(auiDir) {}

        unsigned int uiDir;
    };

    class Stream
    {
    public:
        virtual ~Stream();

        unsigned int uiPad08;
        unsigned int uiFlags;  // reference count lives in the bits above 0xFFF
    };

    namespace SDirectory2
    {
        class Cursor;
        struct ReaderHandlePolicy;
    }
}

void FUN_141b715e0(BSResource::SDirectory2::Cursor* apCursor);  // SDirectory2 reader policy release

template <>
class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        BSResource::Stream* pStream = pObject;
        if (pStream)
        {
            unsigned int uiCur = pStream->uiFlags;
            unsigned int uiExpected;
            unsigned int uiNew;
            do
            {
                uiExpected = uiCur;
                uiNew = uiCur - 0x1000;
                uiCur = (unsigned int)_InterlockedCompareExchange((long*)&pStream->uiFlags, (long)uiNew, (long)uiExpected);
            } while (uiCur != uiExpected);
            if (!(uiNew & 0xFFFFF000))
                delete pStream;
        }
    }

    BSResource::Stream* pObject;
};

template <>
class BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>
{
public:
    ~BSTSmartPointer() { FUN_141b715e0(pObject); }

    BSResource::SDirectory2::Cursor* pObject;
};

namespace BSResource
{
    namespace SDirectory2
    {
        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
        bool Goto(Cursor& arCursor, const ID& arID);
        bool Next(Cursor& arCursor, ID& arID, BSTSmartPointer<Stream>& arStream);
    }
}

class BSFixedString;
struct BSTObjectArenaScrapAlloc;

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena;

template <>
class BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> : public BSTObjectArenaScrapAllocBase
{
public:
    struct Page;

    BSTObjectArena() :
        pHead(0), ppTail(&pHead), pFreePages(0), pBegin(0), pEnd(0), pCurrentPage(0), uiSize(0)
    {
    }
    ~BSTObjectArena();

    Page* pHead;
    Page** ppTail;
    Page* pFreePages;
    BSFixedString* pBegin;
    BSFixedString* pEnd;
    Page* pCurrentPage;
    unsigned int uiSize;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> FixedStringArena;

class DynamicIdleDataSingletonHelper
{
public:
    void AddFilesToLookup(const FixedStringArena& arFiles);
};

// `anonymous namespace'::LoadDataFromFile
bool FUN_140037a80(BSTSmartPointer<BSResource::Stream>& arStream, FixedStringArena& arFiles);

struct AddIdleFilesFunctor
{
    void operator()(const BSResource::ID& arID, BSTSmartPointer<BSResource::Stream>& arStream) const
    {
        if (((unsigned long long)arID.uiExt << 32 | arID.uiFile) !=
            ((unsigned long long)pSkipFile->uiExt << 32 | pSkipFile->uiFile))
        {
            FixedStringArena files;
            FUN_140037a80(arStream, files);
            pHelper->AddFilesToLookup(files);
        }
    }

    const BSResource::FileID* pSkipFile;
    DynamicIdleDataSingletonHelper* pHelper;
};

class HkxEntryDBBase
{
public:
    BSResource::ErrorCode FUN_140038300(unsigned int auiDirectoryID, const AddIdleFilesFunctor& arFunctor);
};

BSResource::ErrorCode HkxEntryDBBase::FUN_140038300(unsigned int auiDirectoryID, const AddIdleFilesFunctor& arFunctor)
{
    BSResource::ID id;
    BSTSmartPointer<BSResource::Stream> spstream;
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> reader = BSResource::SDirectory2::GetReader();
    BSResource::ErrorCode hr = BSResource::EC_NOT_EXIST;
    BSResource::ID dir(0, 0, auiDirectoryID);
    BSResource::SDirectory2::Goto(*reader.pObject, dir);
    while (BSResource::SDirectory2::Next(*reader.pObject, id, spstream) && id.uiDir == auiDirectoryID)
    {
        arFunctor(id, spstream);
        hr = BSResource::EC_NONE;
    }
    return hr;
}
}   // namespace f4m_140038300

// @f4 0x140038db0
namespace f4m_140038db0 {
class DynamicIdleDataSingletonHelper;
extern DynamicIdleDataSingletonHelper* DAT_1458cede0;
template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Op> struct BSTSDMTraits {typedef T Object;typedef Op Allocator;};
template<class Traits> struct BSTSingletonSDMBase : public Traits, public Traits::Allocator { BSTSingletonSDMBase() { DAT_1458cede0=static_cast<typename Traits::Object*>(this); } };
template<class T,template<class> class Operation> struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T,Operation<T> > > {};
struct AnimationDataSetupEvent; struct AnimationDataCleanupEvent;
template<class T> class BSTEventSink {public: virtual ~BSTEventSink();};
template<class T> class BSTEventSource {public: void RegisterSink(BSTEventSink<T>*);};
namespace BSTGlobalEvent {
template<class T> struct EventSource {unsigned char lifetimeState[16];BSTEventSource<T> Source;};
}
extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* DAT_1458cec78;
extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* DAT_1458cec80;
extern char* DAT_1458cec18;
extern char DAT_1458cec90,DAT_1458ced00;
BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* FUN_14002d510(void*,void*);
BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* FUN_14002d460(void*,void*);
extern char DAT_1436cdb7c[];
class IdleDirectoryMap {
public:
    IdleDirectoryMap():uiSize(0),uiFree(0),uiLastFree(0),pTerminator(DAT_1436cdb7c),pTable(0){}
    unsigned char traits[12];
    unsigned int uiSize,uiFree,uiLastFree;
    const void* pTerminator;
    void* allocator;
    void* pTable;
};
class BSReadWriteLock {public: BSReadWriteLock(); unsigned int uiWriterThread;volatile unsigned int uiLock;};
class DynamicIdleDataSingletonHelper : public BSTSingletonSDM<DynamicIdleDataSingletonHelper,BSTSingletonSDMOpStaticBuffer>,public BSTEventSink<AnimationDataSetupEvent>,public BSTEventSink<AnimationDataCleanupEvent> {
public:
    DynamicIdleDataSingletonHelper();
    virtual ~DynamicIdleDataSingletonHelper();
    IdleDirectoryMap DirectoryToFileLookup;
    BSReadWriteLock DataLock;
};
// src: PC_PDB_2019 0x140038db0
DynamicIdleDataSingletonHelper::DynamicIdleDataSingletonHelper():DataLock() {
    if(!DAT_1458cec78) DAT_1458cec78=FUN_14002d510(&DAT_1458cec90,DAT_1458cec18+16);
    DAT_1458cec78->Source.RegisterSink(this);
    if(!DAT_1458cec80) DAT_1458cec80=FUN_14002d460(&DAT_1458ced00,DAT_1458cec18+16);
    DAT_1458cec80->Source.RegisterSink(this);
}


}   // namespace f4m_140038db0
