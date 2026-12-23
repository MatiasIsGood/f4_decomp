// src/f4staging/f4blk_141c90000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x141c9c0c0
namespace f4m_141c9c0c0 {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    BSStringPool::Entry* pData;
};

class NiTexture;
template<class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSTextureDB {
    struct DBTraits {
        struct ArgsType {
            ArgsType(const ArgsType& arOther)
                : uiUnknown00(arOther.uiUnknown00), bUnknown04(arOther.bUnknown04), bUnknown05(arOther.bUnknown05),
                  bUnknown06(arOther.bUnknown06), bUnknown07(arOther.bUnknown07), bUnknown08(arOther.bUnknown08) {}

            unsigned int uiUnknown00;   // meaning unknown
            bool bUnknown04;            // meaning unknown
            bool bUnknown05;            // meaning unknown
            bool bUnknown06;            // meaning unknown
            bool bUnknown07;            // meaning unknown
            bool bUnknown08;            // meaning unknown
        };
    };
}

class FileStream {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual unsigned long long GetSize();     // guess
};

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;

    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > TextureTraits;

    template<class Value>
    class Entry<Value, TextureTraits::CArgs> {
    public:
        Value pValue;                      // meaning unknown
        unsigned long long uiUnknown08;    // meaning unknown
        FileStream* pStream;
    };

    template<class EntryType, class DB> class RHandleType {};
}

namespace BSResource {
    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            void* pEntry;
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown

        T* Next();
        void Add(T* apItem);
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {};
}

namespace BSResource {
    typedef RHandleType<Entry<NiPointer<NiTexture>, TextureTraits::CArgs>, EntryDB<BSTextureDB::DBTraits> > TextureHandle;

    template<>
    class __declspec(align(128)) Streamer<TextureHandle, 1024> {
    public:
        typedef StreamerTraits<TextureHandle, 1024>::StreamRequest StreamRequest;
        typedef TextureTraits::CArgs CArgs;

        bool Request(Entry<NiPointer<NiTexture>, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[2048];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 1024, 0> Queue;
        CArgs CArgsA[1024];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };
}

// src: PC_PDB_2019 0x141c9c0c0
bool BSResource::Streamer<BSResource::TextureHandle, 1024>::Request(Entry<NiPointer<NiTexture>, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
{
    StreamRequest* pRequest = Queue.kUsed.Next();
    bool bResult = false;
    if (pRequest) {
        new (&CArgsA[static_cast<unsigned int>(pRequest - Queue.aEntries)]) CArgs(arArgs);

        unsigned int uiID = _InterlockedIncrement(&IDGen);
        unsigned long long uiSize = apEntry->pStream ? apEntry->pStream->GetSize() : 0;

        pRequest->pEntry = apEntry;
        pRequest->uiUnknown30 = 0;
        pRequest->iUnknown00 = (static_cast<unsigned long long>(aPriority) << 32) | (uiSize >> 32);
        pRequest->iUnknown08 = (uiSize << 32) | uiID;
        Queue.kFree.Add(pRequest);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_141c9c0c0

// @f4 0x141c9c950
namespace f4m_141c9c950 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

namespace BSResource {
class Stream {
public:
    virtual ~Stream();
    unsigned totalSize;
};
}
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T* ptr;
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
class BSIOStreamTraits {
public:
    StreamPtr spStream;
    bool bValid;
    BSFixedString FileName;
    unsigned Read(void* apDest, unsigned auiBytes);
};
class BSIStream {
public:
    BSIStream(const StreamPtr&, bool);
    virtual ~BSIStream();
    BSIOStreamTraits traits;
};
namespace BSStreamer {
class ScrapAllocator {
protected:
    void Allocate();
    void Free();
public:
    char* pBuffer;
    unsigned uiSize;
};
class ScrapStreamer : public ScrapAllocator {
public:
    char* pCursor;
    unsigned short usVersion;
    explicit ScrapStreamer(unsigned size) {
        uiSize = size;
        Allocate();
        pCursor = pBuffer;
        usVersion = 0;
    }
    ~ScrapStreamer() { Free(); }
};
}
namespace BSShaderManager {
enum ShaderEnum { Effect = 0, Lighting = 8 };
}
extern void* FUN_1400030d0(size_t);
class BSShaderData {
    unsigned char materialData[0x1e0];
public:
    static void* operator new(size_t size) throw() { return FUN_1400030d0(size); }
    BSShaderData();
    bool LoadFromJSONStream(const char*, BSShaderManager::ShaderEnum);
    void LoadBinary(const BSStreamer::ScrapStreamer&, BSShaderManager::ShaderEnum);
};
namespace BSMaterialDB {
struct DBTraits {
    struct ArgsType { bool effectMaterial; };
    static void Create(StreamPtr&, const char*, const ArgsType&, BSShaderData*&);
};
}
// src: PC_PDB_2019 0x141c9c950
void BSMaterialDB::DBTraits::Create(StreamPtr& arspStream, const char*, const ArgsType& arArgs, BSShaderData*& arpResult) {
    MemoryContextScope context(15);
    if (!arspStream.ptr->totalSize)
        return;
    BSIStream instream(arspStream, true);
    if (!instream.traits.bValid || !instream.traits.spStream.ptr)
        return;
    const unsigned size = instream.traits.spStream.ptr->totalSize;
    if (!size)
        return;
    char firstCharacter = 0;
    instream.traits.Read(&firstCharacter, 1);
    arpResult = new BSShaderData;
    if (firstCharacter == '{') {
        MemoryManager::AutoScrapBuffer buffer(size + 1, 8);
        char* text = static_cast<char*>(buffer.pPtr);
        text[0] = firstCharacter;
        instream.traits.Read(text + 1, size - 1);
        text[size] = 0;
        for (unsigned i = 0; i < size; ++i) {
            if (text[i] == '\\' && text[i + 1] != '\\')
                text[i] = '/';
        }
        arpResult->LoadFromJSONStream(text, arArgs.effectMaterial ? BSShaderManager::Effect : BSShaderManager::Lighting);
    } else {
        BSStreamer::ScrapStreamer streamer(size);
        char* data = streamer.pBuffer;
        data[0] = firstCharacter;
        instream.traits.Read(data + 1, size - 1);
        arpResult->LoadBinary(streamer, arArgs.effectMaterial ? BSShaderManager::Effect : BSShaderManager::Lighting);
    }
}
}   // namespace f4m_141c9c950

// @f4 0x141c9cbf0
namespace f4m_141c9cbf0 {
// BSMaterialDB::InitSDM, ported from the InitSDM twins 0x1427b6750 and 0x1407cbd30 (registers two extensions)

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct Scope141c9cbf0 {
    Scope141c9cbf0(uint32_t a_type) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_type; }
    ~Scope141c9cbf0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct EntryDB141c9cbf0 {
    void* vtbl;
    uint8_t pad8[0xf8];
    void* root;
};

extern EntryDB141c9cbf0* DAT_1458cf070;
extern uint32_t DAT_145efe564;
extern uint32_t DAT_145efe574;
extern char DAT_145efe580[];
EntryDB141c9cbf0* FUN_141c9e710(void*);
void FUN_141b7d160(void** out, bool flag);
void FUN_141b7d350(uint32_t id, EntryDB141c9cbf0* db);

static inline void Help_1()
{
    if (!DAT_1458cf070)
        DAT_1458cf070 = FUN_141c9e710(DAT_145efe580);
}

void FUN_141c9cbf0()
{
    Scope141c9cbf0 scope(9);
    void* root = 0;
    Help_1();
    FUN_141b7d160(&root, false);
    DAT_1458cf070->root = root;
    FUN_141b7d350(DAT_145efe564, DAT_1458cf070);
    FUN_141b7d350(DAT_145efe574, DAT_1458cf070);
}
}   // namespace f4m_141c9cbf0
