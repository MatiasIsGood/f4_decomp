// src/f4staging/f4blk_1407c0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1407ce4c0
namespace f4m_1407ce4c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Ring_1407ce4c0
{
    char storage[0x1000];
};

void* FUN_1407cf0f0(Ring_1407ce4c0* ring);

struct Target_1407ce4c0
{
    char pad00[0x0c];
    uint32_t flags;             // 0x0c
};

struct Node_1407ce4c0
{
    char pad00[0x18];
    Node_1407ce4c0* next;       // 0x18
    char pad20[0x30 - 0x20];
    Node_1407ce4c0** slot;      // 0x30
    Target_1407ce4c0* target;   // 0x38
};

struct Spinner_1407ce4c0
{
    Spinner_1407ce4c0() : count(0) {}
    void Yield()
    {
        if (count < 10000)
        {
            ++count;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    uint32_t count;
};

struct SpinGuard_1407ce4c0
{
    explicit SpinGuard_1407ce4c0(volatile long* l) throw() : lock(l)
    {
        Spinner_1407ce4c0 spinner;
        while (_InterlockedCompareExchange(l, 1, 0) != 0)
            spinner.Yield();
        _mm_mfence();
    }
    ~SpinGuard_1407ce4c0() throw()
    {
        if (lock)
        {
            _mm_mfence();
            _InterlockedExchange(lock, 0);
        }
    }
    volatile long* lock;
};

struct Table_1407ce4c0
{
    bool FUN_1407ce4c0(Node_1407ce4c0** rejected);
    void FUN_1407d0a00(Node_1407ce4c0* node);

    Node_1407ce4c0* slots[0x80];        // 0x0000
    char pad0400[0x1400 - 0x400];
    Ring_1407ce4c0 pending;             // 0x1400
    volatile long lock;                 // 0x2400
    char pad2404[0x2498 - 0x2404];
    Node_1407ce4c0* removed;            // 0x2498
    uint32_t used;                      // 0x24a0
};

bool Table_1407ce4c0::FUN_1407ce4c0(Node_1407ce4c0** rejected)
{
    SpinGuard_1407ce4c0 guard(&lock);
    bool added = false;
    for (Node_1407ce4c0* node = (Node_1407ce4c0*)FUN_1407cf0f0(&pending); node;
         node = (Node_1407ce4c0*)FUN_1407cf0f0(&pending))
    {
        _mm_mfence();
        Target_1407ce4c0* target = node->target;
        uint32_t type = target ? target->flags & 0x70000000 : 0;
        if (target && type != 0x30000000 && type != 0x40000000 && type != 0x50000000)
        {
            FUN_1407d0a00(node);
            uint32_t index = ((uint64_t)node->target >> 4) & 0x7f;
            uint32_t found = 0x80;
            uint32_t remaining = 0x80;
            do
            {
                if (remaining == 0)
                    break;
                Node_1407ce4c0* entry = slots[index];
                if (!entry || entry == removed)
                    found = index;
                index = (index * 5 + 1) & 0x7f;
                --remaining;
            } while (found == 0x80);
            added = true;
            Node_1407ce4c0** slot = &slots[found];
            node->slot = slot;
            *slot = node;
            ++used;
        }
        else
        {
            node->next = *rejected;
            *rejected = node;
        }
    }
    return added;
}
}   // namespace f4m_1407ce4c0

// @f4 0x1407ce9e0
namespace f4m_1407ce9e0 {
class BSFixedString
{
public:
  BSFixedString();
  BSFixedString(const BSFixedString& arRHS);
  ~BSFixedString();
  void* data;
};

class BGSTerrainVisibilityData;

namespace BGSTerrainVisibilityDataDB {
  struct DBTraits {};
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
      const uint32_t& ruiPrev = uiStep + (N - 1);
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
    uint8_t unk000[0x2500];
    typename H::EntryType* PopBestRequest(typename H::EntryType::ArgsType& arArgs);
  };

  template <class Traits> class EntryDBBase;

  template <> struct EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > {
    struct CArgs {
      struct Flags { uint8_t uiBits; };
      CArgs() : kFlags() {}
      Flags kFlags;
      BSFixedString strName;
    };
  };
}

typedef BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> ThisDB;
typedef BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, ThisDB> ThisTraits;
typedef BSResource::Entry<BGSTerrainVisibilityData*, ThisTraits::CArgs> ThisEntry;

namespace BSResource {
  template <> class EntryDBBase<ThisTraits> : public EntryDBBaseUtil, public BGSTerrainVisibilityDataDB::DBTraits {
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
    Streamer<RHandleType<ThisEntry, ThisDB>, 64> EStreamer;
    EntryBucketQueue<ThisEntry, 128> ReleaseQueue;

  protected:
    void EmptyLoadQueue();
  };
}

// src: PC_PDB_2019 0x1407ce9e0
void BSResource::EntryDBBase<ThisTraits>::EmptyLoadQueue() {
  ThisTraits::CArgs cargs;
  ThisEntry* pEntry;
  while ((pEntry = EStreamer.PopBestRequest(cargs)) != 0) {
    if (TryFailEntryAction((EntryBase*)pEntry) == TFA_REQUEUE)
      ReleaseQueue.Push(pEntry);
  }
}
}   // namespace f4m_1407ce9e0

// @f4 0x1407cef50
namespace f4m_1407cef50 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource

class BGSTerrainVisibilityData;

namespace BGSTerrainVisibilityDataDB {
struct DBTraits {
    typedef BGSTerrainVisibilityData* DataType;
    struct ArgsType {
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace BGSTerrainVisibilityDataDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[1184];
    EntryBucketQueue<EntryType, 128> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1407cef50
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BGSTerrainVisibilityDataDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace f4m_1407cef50
