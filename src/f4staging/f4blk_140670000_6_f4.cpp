// src/f4staging/f4blk_140670000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1406768c0
namespace f4m_1406768c0 {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager> class BSTSmartPointer {
public:
    T* pObject;
};

namespace BSFaceGenDB {
    namespace TRI {
        class TriData;
        struct DBTraits {
            // Field names are guesses; the layout comes from the copy in the request function.
            class ArgsType {
            public:
                BSFixedString FileName;    // meaning unknown
                unsigned int uiUnknown08;  // meaning unknown
                bool bUnknown0C;           // meaning unknown
                bool bUnknown0D;           // meaning unknown
                bool bUnknown0E;           // meaning unknown
            };
        };
    }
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

    typedef EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> > TriTraits;

    template<class Value>
    class Entry<Value, TriTraits::CArgs> {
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
    typedef RHandleType<Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, TriTraits::CArgs>, EntryDB<BSFaceGenDB::TRI::DBTraits> > TriHandle;

    template<>
    class __declspec(align(128)) Streamer<TriHandle, 512> {
    public:
        typedef StreamerTraits<TriHandle, 512>::StreamRequest StreamRequest;
        typedef TriTraits::CArgs CArgs;

        bool Request(Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[1024];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 512, 0> Queue;
        CArgs CArgsA[512];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
    };
}

// src: PC_PDB_2019 0x1406768c0
bool BSResource::Streamer<BSResource::TriHandle, 512>::Request(Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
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
}   // namespace f4m_1406768c0
