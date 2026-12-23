// src/f4staging/f4blk_141c90000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141c900c0
namespace f4m_141c900c0 {
// src: PC_PDB_2019 (BSFixedString default constructor 0x141b41ca0, destructor out of line)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;
};

class NiNode;
template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {
        // 12 bytes: two dwords, then six one-bit flags (layout from the out-of-line CArgs constructors 0x140194bf0/0x140194c80)
        struct ArgsType {
            ArgsType()
                : uiFlags0(0), uiFlags1(0),
                  bFlag0(true), bFlag1(false), bFlag2(true), bFlag3(true), bFlag4(false), bFlag5(true) {}

            uint32_t uiFlags0;
            uint32_t uiFlags1;
            bool bFlag0 : 1;
            bool bFlag1 : 1;
            bool bFlag2 : 1;
            bool bFlag3 : 1;
            bool bFlag4 : 1;
            bool bFlag5 : 1;
        };
    };
}

namespace BSResource {
    template <class T> class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits {
        struct CArgs : public Traits::ArgsType {
            BSFixedString Name;
        };
    };

    template <class T, class Args> class Entry;
    template <class E, class DB> class RHandleType;

    template <class HandleT, unsigned int N>
    struct StreamerTraits {
        __declspec(align(64)) struct StreamRequest {
            StreamRequest() : pLeft((StreamRequest*)-1), pRight((StreamRequest*)-1), pParent(0), pNext(0), pPrev(0), uiID(0), uiPriority(0), pArgs(0) {}

            StreamRequest* pLeft;
            StreamRequest* pRight;
            StreamRequest* pParent;
            StreamRequest* pNext;
            StreamRequest* pPrev;
            uint64_t uiID;
            uint64_t uiPriority;
            void* pArgs;
        };
    };
}

// The lockless queue of stream requests: its base constructor (0x141c8fe40) is out of line.
struct LockFreeEntryMap_141c8fe40 {
    LockFreeEntryMap_141c8fe40();

    uint8_t aData[0x60400];
};

struct BSNonReentrantSpinLock {
    BSNonReentrantSpinLock() : uiLock(0) {}

    uint32_t uiLock;
};

template <class T>
struct BSTAtomicValue {
    BSTAtomicValue() : Value(0) {}

    T Value;
};

typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> > ModelDBTraits;
typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, ModelDBTraits::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;
typedef BSResource::StreamerTraits<ModelHandle, 4096>::StreamRequest ModelStreamRequest;

extern ModelStreamRequest DAT_14384d128;  // the tombstone request ("deadbeef")

namespace BSResource {
    template <class HandleT, unsigned int N>
    class Streamer {
    public:
        typedef typename StreamerTraits<HandleT, N>::StreamRequest StreamRequest;

        Streamer();

        StreamRequest* pTableA[N * 2];
        LockFreeEntryMap_141c8fe40 Queue;
        ModelDBTraits::CArgs CArgsA[N];
        BSNonReentrantSpinLock SchedProtect;
        StreamRequest RescheduleSearchRequest;
        BSTAtomicValue<unsigned int> IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };

    // src: PC_PDB_2019 0x141c900c0
    template <>
    Streamer<ModelHandle, 4096>::Streamer()
        : pRoot(0), pLowest(0), pTombstone(&DAT_14384d128), TableActive(0)
    {
        RescheduleSearchRequest.pLeft = 0;
        RescheduleSearchRequest.pRight = 0;
        memset(pTableA, 0, sizeof(pTableA));
    }
}
}   // namespace f4m_141c900c0

// @f4 0x141c90f60
namespace f4m_141c90f60 {
class BSFixedString
{
public:
  BSFixedString();
  BSFixedString(const BSFixedString& arRHS);
  ~BSFixedString();
  void* data;
};

class NiNode;

template <class T> class NiPointer {
public:
  T* pObject;
};

namespace BSModelDB {
  struct DBTraits {
    struct ArgsType {
      struct Unk00 { void* p; };
      ArgsType() : pUnk00() { bUnk08_0 = 1; bUnk08_1 = 0; uiUnk08_2 = 3; bUnk08_4 = 0; bUnk08_5 = 1; }
      Unk00 pUnk00;
      uint8_t bUnk08_0 : 1;
      uint8_t bUnk08_1 : 1;
      uint8_t uiUnk08_2 : 2;
      uint8_t bUnk08_4 : 1;
      uint8_t bUnk08_5 : 1;
    };
  };
}

namespace BSResource {
  struct EntryBase;

  template <class D> class EntryDB;

  template <class D, class DB> struct EntryDBTraits;

  template <class T, class A> class Entry {
  public:
    typedef A ArgsType;
  };

  class EntryDBBaseUtil {
  public:
    enum TryFailAction { TFA_NONE, TFA_REQUEUE };
    static TryFailAction TryFailEntryAction(EntryBase* apEntry);
  };

  template <class T> class EntryQueue {
  public:
    void* pHead;
    void* pTail;
    uint32_t uiCount;
    void Push(T* apEntry);
  };

  template <class T, uint32_t N> class EntryBucketQueue {
  public:
    EntryQueue<T> Buckets[N];
    uint32_t uiStep;

    // Puts the entry in the bucket before the current step.
    void Push(T* apEntry) {
      const uint64_t& ruiPrev = uiStep + (N - 1);
      Buckets[ruiPrev & (N - 1)].Push(apEntry);
    }
  };

  template <class T, class DB> class RHandleType {
  public:
    typedef T EntryType;
    T* pEntry;
  };

  template <class H, int N> class Streamer {
  public:
    uint8_t unk000[0x88500];
    typename H::EntryType* PopBestRequest(typename H::EntryType::ArgsType& arArgs);
  };

  template <class Traits> class EntryDBBase;

  template <> struct EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > {
    struct CArgs {
      CArgs() {}
      BSModelDB::DBTraits::ArgsType kArgs;
      BSFixedString strName;
    };
  };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ThisDB;
typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, ThisDB> ThisTraits;
typedef BSResource::Entry<NiPointer<NiNode>, ThisTraits::CArgs> ThisEntry;

namespace BSResource {
  template <> class EntryDBBase<ThisTraits> : public EntryDBBaseUtil, public BSModelDB::DBTraits {
  public:
    uint8_t unk1;
    uint8_t unk2;
    uint8_t unk3;
    uint32_t unk4;
    uint64_t unk8;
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint8_t ECache[0x80];
    Streamer<RHandleType<ThisEntry, ThisDB>, 4096> EStreamer;
    EntryBucketQueue<ThisEntry, 512> ReleaseQueue;

  protected:
    void EmptyLoadQueue();
  };
}

// src: PC_PDB_2019 0x141c90f60
void BSResource::EntryDBBase<ThisTraits>::EmptyLoadQueue() {
  ThisTraits::CArgs cargs;
  ThisEntry* pEntry;
  while ((pEntry = EStreamer.PopBestRequest(cargs)) != 0) {
    if (TryFailEntryAction((EntryBase*)pEntry) == TFA_REQUEUE)
      ReleaseQueue.Push(pEntry);
  }
}
}   // namespace f4m_141c90f60
