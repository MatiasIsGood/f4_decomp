// src/f4staging/f4blk_1414a0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1414ad1e0
namespace f4m_1414ad1e0 {
// src: PC_PDB_2019 0x1414ad1e0

class BSFixedString {
public:
    BSFixedString(char const* text);
    BSFixedString(BSFixedString const& other);
    ~BSFixedString();

    void* value;
};

extern "C" bool FUN_1414ad9e0(void* self, void* entry, unsigned int priority, void const* args);
extern "C" bool FUN_1414acb90(void* self, unsigned int priority, bool exact);
extern "C" bool FUN_140004ab0(void* self, void* entry, void* args, bool flag);

namespace BShkbHkxDB {

struct DBTraits {
    struct ArgsType {
        bool* pLoadedToken;
        BSFixedString DBDataType;
    };
};

} // namespace BShkbHkxDB

namespace BSResource {

enum ErrorCode : int {
    kNone = 0,
    kLoad = 1,
    kStreamed = 6,
};

struct Entry {
    unsigned char gap[0xc];
    unsigned int flags;
};

struct Streamer {};

struct CArgs {
    bool* pLoadedToken;
    BSFixedString DBDataType;
    BSFixedString Name;

    CArgs(BShkbHkxDB::DBTraits::ArgsType const& args, BSFixedString const& name)
        : pLoadedToken(args.pLoadedToken), DBDataType(args.DBDataType), Name(name) {}
};

struct EntryDBBase {
    unsigned char gap[0x100];
    Streamer EStreamer;

    ErrorCode QueueToStreamer(char const* apNameText, Entry* apEntry, unsigned int aPriority,
                              BShkbHkxDB::DBTraits::ArgsType const& arUserArgs);
};

ErrorCode EntryDBBase::QueueToStreamer(char const* apNameText, Entry* apEntry, unsigned int aPriority,
                                       BShkbHkxDB::DBTraits::ArgsType const& arUserArgs)
{
    Streamer& streamer = EStreamer;
    CArgs cargs(arUserArgs, BSFixedString(apNameText));
    const unsigned int lowerPriority = aPriority ? aPriority - 1 : 0;
    ErrorCode result = kStreamed;

    if (!FUN_1414ad9e0(&streamer, apEntry, aPriority, &cargs)) {
        for (;;) {
            if (!FUN_1414acb90(this, lowerPriority, true)) {
                FUN_140004ab0(this, apEntry, &cargs, false);
                result = (apEntry->flags & 0x70000000) != 0x30000000 ? kLoad : kNone;
                break;
            }
            if (!FUN_1414ad9e0(&streamer, apEntry, aPriority, &cargs))
                continue;
            break;
        }
    }
    return result;
}

} // namespace BSResource
}   // namespace f4m_1414ad1e0

// @f4 0x1414ad9e0
namespace f4m_1414ad9e0 {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    BSStringPool::Entry* pData;
};

class BSAnimationDBData;

namespace BShkbHkxDB {
    struct DBTraits {
        // src: PC_PDB_2019 (BShkbHkxDB::DBTraits::ArgsType, 16 bytes)
        class ArgsType {
        public:
            bool* pLoadedToken;
            BSFixedString DBDataType;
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
            CArgs() {}
            CArgs(const CArgs& arOther) : Args(arOther.Args), Name(arOther.Name) {}

            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> > HkxTraits;

    template<class Value>
    class Entry<Value, HkxTraits::CArgs> {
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
    typedef RHandleType<Entry<BSAnimationDBData*, HkxTraits::CArgs>, EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;

    template<>
    class __declspec(align(128)) Streamer<HkxHandle, 1024> {
    public:
        typedef StreamerTraits<HkxHandle, 1024>::StreamRequest StreamRequest;
        typedef HkxTraits::CArgs CArgs;

        bool Request(Entry<BSAnimationDBData*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[2048];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 1024, 0> Queue;
        CArgs CArgsA[1024];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
    };
}

// src: PC_PDB_2019 0x1414ad9e0
bool BSResource::Streamer<BSResource::HkxHandle, 1024>::Request(Entry<BSAnimationDBData*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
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
}   // namespace f4m_1414ad9e0
