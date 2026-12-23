// src/f4staging/f4blk_1414a0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x1414a5e80
namespace f4m_1414a5e80 {
namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();
    virtual unsigned int DoOpen() throw();
    virtual void DoClose() throw();

    void IncRef()
    {
        long count = flags;
        long previous;
        do {
            previous = count;
            count = _InterlockedCompareExchange(&flags, previous + 0x1000, previous);
        } while (count != previous);
    }

    void DecRef()
    {
        long count = flags;
        long previous;
        long next;
        do {
            previous = count;
            next = previous - 0x1000;
            count = _InterlockedCompareExchange(&flags, next, previous);
        } while (count != previous);

        if ((next & 0xfffff000) == 0) {
            delete this;
        }
    }

    void Open()
    {
        long previous;
        do {
            previous = flags;
        } while (_InterlockedCompareExchange(&flags, previous | 0xe, previous) != previous);
        DoOpen();
    }

    void Close()
    {
        long previous;
        do {
            previous = flags;
        } while (_InterlockedCompareExchange(&flags, previous & ~0xe, previous) != previous);
        DoClose();
    }

private:
    unsigned int totalSize;
    long flags;
};
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }

    template <class T>
    static void Release(T* object) { object->DecRef(); }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr) {
            RefManager::Acquire(pPtr);
        }
    }

    ~BSTSmartPointer()
    {
        if (pPtr) {
            RefManager::Release(pPtr);
        }
    }

    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;

class hkBool;
class hkSeekableStreamReader;

class hkStreamReader : public hkReferencedObject
{
public:
    virtual ~hkStreamReader() {}
    virtual hkBool isOk() const;
    virtual int read(void* buffer, int bytes);
};

class hkBufferedStreamReader : public hkStreamReader
{
public:
    hkBufferedStreamReader(hkStreamReader* stream, int bufferSize) throw(); // Q14: the constructor has no exception cleanup here.
    virtual ~hkBufferedStreamReader();

private:
    unsigned char bufferState[48];
};

class hkRootLevelContainer;
class hkTypeInfoRegistry;

class hkLoader : public hkReferencedObject
{
public:
    virtual hkRootLevelContainer* load(hkStreamReader*) throw(); // Q14: loading does not require an exception cleanup here.
    virtual void* load(const char*, const hkClass&);
    virtual void* load(hkStreamReader*, const hkClass&);
    virtual void* load(const char*, const hkClass&, hkTypeInfoRegistry*);
    virtual void* load(hkStreamReader*, const hkClass&, hkTypeInfoRegistry*);
    virtual hkRootLevelContainer* load(const char*);
    virtual hkRootLevelContainer* load(const void*, int);

private:
    void* resources;
    int numResources;
    int resourceCapacity;
};

class BSFixedString;

class BSAnimationDBData
{
public:
    virtual ~BSAnimationDBData();

protected:
    virtual const BSFixedString& GetDBDataTypeImpl() const = 0;
    virtual bool LoadImpl(const char*, StreamPtr&) = 0;
};

class BShkbHkxDB
{
    class StreamAdaptor : public hkStreamReader
    {
    public:
        explicit StreamAdaptor(const StreamPtr& stream) : stream(stream), position(0)
        {
            this->stream->Open();
        }

        virtual ~StreamAdaptor() { stream->Close(); }

        virtual hkBool isOk() const;
        virtual int read(void* buffer, int bytes);

    private:
        StreamPtr stream;
        uint64_t position;
    };

    class hkxDBData : public hkLoader, public BSAnimationDBData
    {
    protected:
        virtual bool LoadImpl(const char*, StreamPtr& arpStream);

        void Load(hkStreamReader& reader) { pContainer = load(&reader); }

    private:
        hkRootLevelContainer* pContainer;
    };
};

// src: PC_PDB_2019 0x1414a5e80
bool BShkbHkxDB::hkxDBData::LoadImpl(const char*, StreamPtr& arpStream)
{
    StreamAdaptor adaptor(arpStream);
    hkBufferedStreamReader reader(&adaptor, 0x400);
    Load(reader);
    return pContainer != 0;
}
}   // namespace f4m_1414a5e80

// @f4 0x1414a5fd0
namespace f4m_1414a5fd0 {
// src: PC_PDB_2019 0x1414a5fd0
// BShkbHkxDB::DBTraits::Create — create a Havok animation database from a stream.

namespace BSResource {
class Stream {
public:
    virtual ~Stream() {}
};
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

struct BSFixedString {
    const char* pStr;
};

class BSAnimationDBData {
public:
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual bool Load(char const* apAssetName,
                      BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream) = 0;
};

class IBSTCreator {
public:
    virtual void reserved0() = 0;
    virtual BSAnimationDBData* Create() = 0;
    virtual void Destroy(BSAnimationDBData* apData) = 0;
};

extern const char* DAT_145adfad8;   // BSFixedString hkxDBDataName
extern const char* DAT_145adfae0;   // BSFixedString ProjecthkxDBDataName
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void* FUN_1414ac700(void* apManager, const BSFixedString& arKey);
extern "C" void* FUN_1414ad010();

struct BShkbHkxDB {
    struct DBTraits {
        class ArgsType {
        public:
            bool* pLoadedToken;
            BSFixedString DBDataType;
        };

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream,
                           char const* apAssetName, ArgsType const& arArgs,
                           BSAnimationDBData*& arpResult, unsigned int& aruiFlags);
    };
};

void BShkbHkxDB::DBTraits::Create(
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream,
    char const* apAssetName, ArgsType const& arArgs,
    BSAnimationDBData*& arpResult, unsigned int& aruiFlags)
{
    const uint32_t isHkx = (arArgs.DBDataType.pStr == DAT_145adfad8 ||
                            arArgs.DBDataType.pStr == DAT_145adfae0);

    // Scoped thread context: only the low byte of the selector is significant.
    struct ContextGuard {
        uint32_t old;
        ContextGuard(uint32_t v) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
        ~ContextGuard() { DAT_146a8c9c0 = old; }
    } guard((isHkx & 0xffu) ? 0x73 : 0x79);

    arpResult = NULL;

    IBSTCreator* pCreator = (IBSTCreator*)FUN_1414ac700(FUN_1414ad010(), arArgs.DBDataType);
    if (pCreator) {
        BSAnimationDBData* pData = pCreator->Create();
        if (pData) {
            if (pData->Load(apAssetName, arpStream)) {
                arpResult = pData;
                aruiFlags = 0;
            } else {
                IBSTCreator* pCreator2 = (IBSTCreator*)FUN_1414ac700(FUN_1414ad010(), arArgs.DBDataType);
                if (pCreator2) pCreator2->Destroy(pData);
            }
        }
    }

}
}   // namespace f4m_1414a5fd0
