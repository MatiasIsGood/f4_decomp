// src/f4staging/f4blk_140bd0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140bde050
namespace f4m_140bde050 {
struct BSFixedString {
  const char *data;
  BSFixedString(const char *);
};
struct UIMessage {
  virtual ~UIMessage();
  unsigned char messageFields[16];

protected:
  UIMessage();
};
struct HUDDataBase : UIMessage {
  BSFixedString name;
  unsigned type;
  HUDDataBase() : name(0), type(2) {}
  virtual ~HUDDataBase();
};
extern void FUN_141b10d00(BSTArrayBase *);
extern char DAT_142d00198[], DAT_142c496c8[];
template <class T, unsigned N> struct SmallArray {
  unsigned capacity;
  union {
    T *heap;
    unsigned __int64 alignment;
    char storage[sizeof(T) * N];
  } buffer;
  BSTArrayBase count;
  SmallArray() {
    capacity = 0x80000000;
    FUN_141b10d00(&count);
  }
  __forceinline T *data() {
    return capacity & 0x80000000 ? reinterpret_cast<T *>(buffer.storage)
                                 : buffer.heap;
  }
  __forceinline unsigned PushBack(const T &cost) {
    struct AllocatorFunctor {
      void *table, *allocator;
    } f = {DAT_142d00198, this};
    unsigned index = this->count.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        this->capacity & 0x7fffffff, sizeof(T));
    f.table = DAT_142c496c8;
    if (index != ~0u)
      new (this->data() + index) T(cost);
    return index;
  }
};
struct HUDActionPointData : HUDDataBase {
  SmallArray<float, 16> SegmentWidths;
  HUDActionPointData() {}
  virtual ~HUDActionPointData();
};
class ActorValueInfo;
struct ActorValueOwner {
  virtual ~ActorValueOwner();
  virtual float current(const ActorValueInfo &);
  virtual float maximum(const ActorValueInfo &);
};
class Actor {
public:
  char actorBases[0x58];
  ActorValueOwner values;
};
class MemoryManager;
class UIMessageQueue;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern Actor *DAT_145aa4388;
extern const ActorValueInfo &FUN_140df7770(const Actor *);
struct VATS {
  char state[0x2c8];
  bool canAttack;
};
extern VATS *DAT_145a5fc90;
extern float DAT_143782eb0;
extern UIMessageQueue *DAT_1458d0ac8;
extern const BSFixedString &FUN_14204b4f0();
extern void FUN_140be0710(UIMessageQueue *, const BSFixedString &, int, void *);
namespace VATSMenuPrivate {
struct ActionInfo {
  char target[0x24];
  float cost;
  char actionFields[0x10];
};
class VatsMenuObj {
  char menuFields[0x6a0];
  SmallArray<SmallArray<ActionInfo, 3>, 16> QueuedActions;
  unsigned uiHeadingTargetIndex, uiSelectedPartIndex, eStateIndex;
  void RefreshActionPointMeter();
};
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x42; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
// src: PC_PDB_2019 0x140bde050
void VatsMenuObj::RefreshActionPointMeter() {
  MemoryContext context;
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  void *storage =
      FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                    sizeof(HUDActionPointData), 0, false);
  HUDActionPointData *phudData = storage ? new (storage) HUDActionPointData : 0;
  HUDActionPointData *message = phudData;
  Actor *player = DAT_145aa4388;
  float maxAP = player->values.maximum(FUN_140df7770(player));
  player = DAT_145aa4388;
  float ap = player->values.current(FUN_140df7770(player));
  if (maxAP > 0) {
    if (eStateIndex != 5) {
      for (unsigned i = 0; i < QueuedActions.count.size; ++i) {
        SmallArray<ActionInfo, 3> &actions = QueuedActions.data()[i];
        for (unsigned j = 0; j < actions.count.size; ++j) {
          float width = actions.data()[j].cost * (1.0f / maxAP);
          if (message->SegmentWidths.count.size < 16)
            message->SegmentWidths.PushBack(width);
          ap -= actions.data()[j].cost;
        }
      }
    }
    DAT_145a5fc90->canAttack = ap > DAT_143782eb0;
  }
  UIMessageQueue *queue = DAT_1458d0ac8;
  FUN_140be0710(queue, FUN_14204b4f0(), 0, &phudData);
  delete phudData;
}
} // namespace VATSMenuPrivate
}   // namespace f4m_140bde050

// @f4 0x140bde6e0
namespace f4m_140bde6e0 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;
class ExtraDataList;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESForm
{
public:
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void Unused000(), Unused008(), Unused010(), Unused018(), Unused020(), Unused028();
    virtual void Unused030(), Unused038(), Unused040(), Unused048(), Unused050(), Unused058();
    virtual void Unused060(), Unused068(), Unused070(), Unused078(), Unused080(), Unused088();
    virtual void Unused090(), Unused098(), Unused0A0(), Unused0A8(), Unused0B0(), Unused0B8();
    virtual void Unused0C0(), Unused0C8(), Unused0D0(), Unused0D8(), Unused0E0(), Unused0E8();
    virtual void Unused0F0(), Unused0F8(), Unused100(), Unused108(), Unused110(), Unused118();
    virtual void Unused120(), Unused128(), Unused130(), Unused138(), Unused140(), Unused148();
    virtual void Unused150(), Unused158(), Unused160(), Unused168(), Unused170(), Unused178();
    virtual void Unused180(), Unused188(), Unused190(), Unused198(), Unused1A0(), Unused1A8();
    virtual void Unused1B0(), Unused1B8(), Unused1C0(), Unused1C8(), Unused1D0(), Unused1D8();
    virtual void Unused1E0(), Unused1E8(), Unused1F0(), Unused1F8(), Unused200(), Unused208();
    virtual void Unused210(), Unused218(), Unused220(), Unused228(), Unused230(), Unused238();
    virtual void Unused240(), Unused248();

    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Placeholders for the TESObjectREFR virtual slots before IsDead (keep the slot offsets).
    virtual void Unused250(), Unused258(), Unused260(), Unused268(), Unused270(), Unused278();
    virtual void Unused280(), Unused288(), Unused290(), Unused298(), Unused2A0(), Unused2A8();
    virtual void Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8(), Unused2D0(), Unused2D8();
    virtual void Unused2E0(), Unused2E8(), Unused2F0(), Unused2F8(), Unused300(), Unused308();
    virtual void Unused310(), Unused318(), Unused320(), Unused328(), Unused330(), Unused338();
    virtual void Unused340(), Unused348(), Unused350(), Unused358(), Unused360(), Unused368();
    virtual void Unused370(), Unused378(), Unused380(), Unused388(), Unused390(), Unused398();
    virtual void Unused3A0(), Unused3A8(), Unused3B0(), Unused3B8(), Unused3C0(), Unused3C8();
    virtual void Unused3D0(), Unused3D8(), Unused3E0(), Unused3E8(), Unused3F0(), Unused3F8();
    virtual void Unused400(), Unused408(), Unused410(), Unused418(), Unused420(), Unused428();
    virtual void Unused430(), Unused438(), Unused440(), Unused448(), Unused450(), Unused458();
    virtual void Unused460(), Unused468(), Unused470(), Unused478(), Unused480(), Unused488();
    virtual void Unused490(), Unused498(), Unused4A0(), Unused4A8(), Unused4B0(), Unused4B8();
    virtual void Unused4C0(), Unused4C8(), Unused4D0(), Unused4D8(), Unused4E0(), Unused4E8();
    virtual void Unused4F0(), Unused4F8(), Unused500(), Unused508(), Unused510(), Unused518();
    virtual void Unused520(), Unused528(), Unused530(), Unused538(), Unused540(), Unused548();
    virtual void Unused550(), Unused558(), Unused560(), Unused568(), Unused570(), Unused578();
    virtual void Unused580(), Unused588(), Unused590(), Unused598(), Unused5A0(), Unused5A8();
    virtual void Unused5B0(), Unused5B8(), Unused5C0(), Unused5C8(), Unused5D0(), Unused5D8();
    virtual void Unused5E0(), Unused5E8(), Unused5F0(), Unused5F8();
    virtual bool IsDead(bool abNotEssential) const;   // +0x600
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


class VATSCommand
{
public:
    uint32_t uiUnknown0;                  // meaning unknown
    uint32_t uiAction;                    // +0x04
    BSPointerHandle<TESObjectREFR> hTarget;   // +0x08
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class VATS
{
public:
    static bool IsValidForCritical(const VATSCommand& arCommand);   // 0x140fe0300
};

bool FUN_140699520(unsigned int auiAction);   // ActionPoints::IsMeleeAttackAction

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct lambda_d574a3c9249452263a2d7de9a7e87a4f
{
    bool* pbValidForCritical;
    int* piMeleeNotDead;
    int* piCount;

    BSContainer::ForEachResult operator()(const BSTSmartPointer<VATSCommand>& aspCommand) const;
};

// src: PC_PDB_2019 0x140bde6e0
BSContainer::ForEachResult lambda_d574a3c9249452263a2d7de9a7e87a4f::operator()(const BSTSmartPointer<VATSCommand>& aspCommand) const
{
    if (!*pbValidForCritical)
        *pbValidForCritical = VATS::IsValidForCritical(*aspCommand.pPtr);
    if (FUN_140699520(aspCommand.pPtr->uiAction))
    {
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspCommand.pPtr->hTarget, sptarget);
        if (sptarget && !sptarget->IsDead(false))
            ++*piMeleeNotDead;
    }
    ++*piCount;
    return BSContainer::kContinue;
}
}   // namespace f4m_140bde6e0
