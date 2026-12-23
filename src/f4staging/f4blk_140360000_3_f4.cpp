// src/f4staging/f4blk_140360000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140363b00
namespace f4m_140363b00 {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

template<class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

namespace BGSCombinedCellGeometryDB {
    class LoadTask;

namespace ModelDB {
    struct DBTraits {
        struct StorageType;

        // Field names are guesses; the layout comes from the copy constructor (0x14035c070).
        struct ArgsType {
            ArgsType() : uiUnknown00(0), uiUnknown04(0), bFlag0(1), bFlag1(0), bFlag2(1), bFlag3(1), bFlag4(0), bFlag5(1) {}

            unsigned int uiUnknown00;   // meaning unknown
            unsigned int uiUnknown04;   // meaning unknown
            bool bFlag0 : 1;            // meaning unknown
            bool bFlag1 : 1;            // meaning unknown
            bool bFlag2 : 1;            // meaning unknown
            bool bFlag3 : 1;            // meaning unknown
            bool bFlag4 : 1;            // meaning unknown
            bool bFlag5 : 1;            // meaning unknown
            NiPointer<LoadTask> spTask;
        };
    };
}
}

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;
    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    template<class EntryType, class DB> class RHandleType {
    public:
        EntryType* pEntry;
    };

    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            StreamRequest()
                : iUnknown00(-1), iUnknown08(-1), uiUnknown10(0), uiUnknown18(0), uiUnknown20(0),
                  uiUnknown28(0), uiUnknown30(0), uiUnknown38(0) {}

            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            unsigned long long uiUnknown38;   // meaning unknown
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class ObjMultiProdCons;

    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
        template<class T2, unsigned int N2, unsigned int M2> friend class ObjMultiProdCons;

        ObjQueueBase();

    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {
    public:
        ObjMultiProdCons() {}
    };
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : uiLockCount(0) {}
    unsigned int uiLockCount;
};

template<class T> struct BSTAtomicValue {
    BSTAtomicValue() : value(0) {}
    T value;
};

namespace BSResource {
    typedef RHandleType<Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,
        EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>,
        EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > ModelHandle;

    extern char DAT_1436e7aa8[];

    template<>
    class __declspec(align(128)) Streamer<ModelHandle, 4096> {
    public:
        typedef StreamerTraits<ModelHandle, 4096>::StreamRequest StreamRequest;
        typedef EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs CArgs;

        Streamer();

        StreamRequest* pTableA[8192];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 4096, 0> Queue;
        CArgs CArgsA[4096];
        BSNonReentrantSpinLock SchedProtect;
        StreamRequest RescheduleSearchRequest;
        BSTAtomicValue<unsigned int> IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };

    // src: PC_PDB_2019 0x140363b00
    Streamer<ModelHandle, 4096>::Streamer()
        : SchedProtect(), IDGen(), pRoot(0), pLowest(0),
          pTombstone(reinterpret_cast<StreamRequest*>(DAT_1436e7aa8)), TableActive(0)
    {
        RescheduleSearchRequest.iUnknown00 = 0;
        RescheduleSearchRequest.iUnknown08 = 0;
        memset(pTableA, 0, sizeof(pTableA));
    }
}
}   // namespace f4m_140363b00
