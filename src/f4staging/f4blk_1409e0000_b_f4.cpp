// src/f4staging/f4blk_1409e0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1409eb680
namespace f4m_1409eb680 {
class BGSInventoryList;
class BGSObjectInstanceExtra;
class BSExtraData;
class TESBoundObject;
class TESFile;
class TESObjectCELL;
struct LOADED_REF_DATA;

// src: PC_PDB_2019, with layout inferred from the extra-data lookup.
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t owningThread;
    uint32_t lockCount;
};

// src: PC_PDB_2019, with layout inferred from the extra-data lookup.
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const;

private:
    BSExtraData* head;
    BSExtraData** tail;
    uint8_t* presenceBits;
};

// src: reasoned from the scoped read lock in the extra-data lookup.
template <class T>
struct BSReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019, with layout inferred from the extra-data lookup.
class ExtraDataList
{
public:
    uint32_t refCount;
    BaseExtraList extraData;
    mutable BSReadWriteLock lock;

    BSExtraData* GetExtraData(uint8_t type) const
    {
        BSAutoLock<BSReadWriteLock, BSReadLockPolicy> readLock(lock);
        return extraData.GetExtraData(type);
    }
};

class BSHandleRefObject
{
protected:
    virtual ~BSHandleRefObject();

    uint32_t refCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

template <class Event>
class BSTEventSink
{
protected:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
protected:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
protected:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
protected:
    virtual ~ActorValueOwner();
};

// src: reasoned from the event source size and its listener lists.
template <class Event>
class BSTEventSource
{
    struct ListenerList : BSTArrayHeapAllocator, BSTArrayBase {};

    ListenerList sinks;
    ListenerList pendingRegisters;
    ListenerList pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

// src: modding community for the reference's base object, rotation, and position.
struct OBJ_REFR
{
    struct Coordinates
    {
        float x;
        float y;
        float z;
    };

    TESBoundObject* objectReference;
    Coordinates angle;
    Coordinates location;
    void* unresolvedReferenceData;
    void* unresolvedReferenceState;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

namespace BuildABot
{
    // src: reasoned from the state passed to the mod-index visitor.
    struct UpdateModSelection
    {
        BGSObjectInstanceExtra*& robotInstance;
        BGSObjectInstanceExtra*& selectedInstance;
        bool& modTreeChanged;
    };

    struct MatchModSelection
    {
        bool& foundMod;
        const UpdateModSelection& updateSelection;
    };

    struct VisitSelectedMod
    {
        const MatchModSelection& matchSelection;
    };

    enum { kObjectInstanceExtra = 0x35 };
    bool UpdateRobotAndModTreeSelection(TESObjectREFR& arRobot, BGSObjectInstanceExtra* apObjectInstanceExtra);
}

extern const void* DAT_145a5f8a8;

// BGSObjectInstanceExtra::ForEachModIndexData for the selection visitor.
void FUN_1409f0a50(const BGSObjectInstanceExtra* instance,
                   const BuildABot::VisitSelectedMod& visitor);

// src: PC_PDB_2019 0x1409eb680
bool BuildABot::UpdateRobotAndModTreeSelection(TESObjectREFR& arRobot,
                                              BGSObjectInstanceExtra* apObjectInstanceExtra)
{
    bool modTreeChanged = false;
    if (apObjectInstanceExtra && DAT_145a5f8a8)
    {
        BGSObjectInstanceExtra* probotObjectInstanceExtra =
            reinterpret_cast<BGSObjectInstanceExtra*>(arRobot.spExtraList->GetExtraData(kObjectInstanceExtra));

        const UpdateModSelection updateSelection = {
            probotObjectInstanceExtra, apObjectInstanceExtra, modTreeChanged
        };
        bool foundMod = false;
        const MatchModSelection matchSelection = { foundMod, updateSelection };
        const VisitSelectedMod visitor = { matchSelection };
        FUN_1409f0a50(apObjectInstanceExtra, visitor);
        return modTreeChanged;
    }
    return false;
}
}   // namespace f4m_1409eb680

// @f4 0x1409eb8a0
namespace f4m_1409eb8a0 {
struct QueueAllocator {
  void *heap;
  void FUN_141b13830();
  QueueAllocator() { FUN_141b13830(); }
};
template <class T> struct ChunkQueue {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  QueueAllocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  ChunkQueue()
      : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0),
        count(0) {}
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(head ? read : 0, head);
  }
};
struct NiAVObject;
struct NiNode {
  void **methods;
  void detach(NiAVObject *child) {
    typedef void (*Detach)(NiNode *, NiAVObject *);
    reinterpret_cast<Detach>(methods[61])(this, child);
  }
};
struct NiAVObject {
  char base[0x28];
  NiNode *parent;
};
struct BSFadeNode {
  void FUN_1427d26b0(int);
};
struct ChunkQueue_1409f2ab0 : ChunkQueue<NiAVObject *> {
  ~ChunkQueue_1409f2ab0();
};
struct ChunkQueue_1409f2980 : ChunkQueue<BSFadeNode *> {
  ~ChunkQueue_1409f2980();
};
class BGSObjectInstanceExtra;
namespace BGSMod {
namespace Attachment {
class Mod;
}
} // namespace BGSMod
template <class A, class B> struct BSTTuple {
  A first;
  B second;
};
namespace BuildABot {
typedef BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> ModAndIndex;
struct CollectModNodes {
  BGSObjectInstanceExtra *&extra;
  const ModAndIndex &mod;
  ChunkQueue_1409f2ab0 &geometry;
  ChunkQueue_1409f2980 &fadeNodes;
};
void FUN_1409f1960(NiAVObject *, const CollectModNodes &);
// src: PC_PDB_2019 0x1409eb8a0
void DetachMod3d(NiAVObject *ap3d,
                 BGSObjectInstanceExtra *apObjectInstanceExtra,
                 const ModAndIndex &arModAndIdx) {
  ChunkQueue_1409f2ab0 modGeomA;
  ChunkQueue_1409f2980 fadeNodeA;
  {
    CollectModNodes visitor = {apObjectInstanceExtra, arModAndIdx, modGeomA,
                               fadeNodeA};
    FUN_1409f1960(ap3d, visitor);
  }
  for (NiAVObject *object : modGeomA) {
    if (object->parent)
      object->parent->detach(object);
  }
  for (BSFadeNode *node : fadeNodeA)
    node->FUN_1427d26b0(-1);
}
} // namespace BuildABot
}   // namespace f4m_1409eb8a0
