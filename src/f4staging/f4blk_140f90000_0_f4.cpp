// src/f4staging/f4blk_140f90000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140f90350
namespace f4m_140f90350 {
class BSFixedString;
namespace AnimationEventHandlers { void InitSDM(); }
namespace BSAnimationGraphVariableCacheNS { void InitSDM(BSFixedString const *, unsigned int); }
namespace BGSAnimationSystemUtils { void InitSDM(); }

extern uint8_t DAT_142d51528;
extern int64_t DAT_1459d6e08;
extern int64_t DAT_1459db6a8;
extern int64_t DAT_145a59060;
extern int64_t DAT_145a590b0;
extern int64_t DAT_145ac6b68;
extern int64_t DAT_145ac72f8;
extern uint8_t DAT_145ad67b0;
extern int64_t DAT_145ad6900;
extern int64_t DAT_145ad6908;
extern uint8_t * DAT_145ad6910;
extern uint8_t DAT_145ad6920;
extern uint8_t DAT_145ad6930;
extern uint8_t DAT_145ad6940;
extern uint8_t DAT_145ad6950;
extern uint8_t DAT_145ad6960;
extern uint8_t DAT_145ad6970;
extern uint8_t DAT_145ad6980;
extern const void *DAT_145ad6990;
extern uint8_t DAT_145ad69f0;
extern uint8_t * DAT_145b04738;
extern int64_t DAT_145b067d8;
extern int64_t DAT_145b067e0;
extern int64_t DAT_145b06900;
extern int64_t DAT_145b06908;
extern int64_t DAT_145b06910;
extern int64_t DAT_145b06918;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
int64_t FUN_140833330(uint8_t *);
int64_t FUN_1408348e0(uint8_t *);

int64_t FUN_140f8c370(uint8_t *);
int64_t FUN_140f96790(uint8_t *);
void FUN_140f99270();
int64_t FUN_140f9abd0(uint8_t *);
int64_t FUN_140f9b630(uint8_t *);
int64_t FUN_140f9bc80(uint8_t *);
int64_t FUN_1416a65b0(uint8_t *);
uint8_t FUN_141701a40(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x140f90350
void BGSAnimationSystemUtils::InitSDM()
{
    MemoryContextScope ctx(0x73);
    if (DAT_145ac72f8 == 0) {
        DAT_145ac72f8 = FUN_140f8c370((uint8_t *)&DAT_145ad6930);
    }
    FUN_140f99270();
    AnimationEventHandlers::InitSDM();
    if (DAT_145ac6b68 == 0) {
        DAT_145ac6b68 = FUN_140f96790 ((uint8_t *)&DAT_145ad69f0);
    }
    if (DAT_145ad6900 == 0) {
        DAT_145ad6900 = FUN_140f9abd0((uint8_t *)&DAT_145ad6940);
    }
    DAT_145b06908 = DAT_145ad6900;
    if (DAT_145a59060 == 0) {
        DAT_145a59060 = FUN_140833330((uint8_t *)&DAT_145ad6950);
    }
    DAT_145b067d8 = DAT_145a59060;
    if (DAT_145a590b0 == 0) {
        DAT_145a590b0 = FUN_1408348e0((uint8_t *)&DAT_145ad6960);
    }
    DAT_145b067e0 = DAT_145a590b0;
    if (DAT_145ad6908 == 0) {
        DAT_145ad6908 = FUN_140f9b630 ((uint8_t *)&DAT_145ad6970);
    }
    DAT_145b06910 = DAT_145ad6908;
    if (DAT_1459d6e08 == 0) {
        DAT_1459d6e08 = FUN_140f9bc80 ((uint8_t *)&DAT_145ad6980);
    }
    DAT_145b06918 = DAT_1459d6e08;
    if (DAT_1459db6a8 == 0) {
        DAT_1459db6a8 = FUN_1416a65b0((uint8_t *)&DAT_145ad6920);
    }
    DAT_145b06900 = DAT_1459db6a8;
    BSAnimationGraphVariableCacheNS::InitSDM((BSFixedString const *)((uint8_t *)&DAT_145ad67b0), 0x24);
    if (DAT_145ad6910 == (uint8_t *)0x0) {
        FUN_141701a40((uint8_t *)&DAT_145ad6990);
        DAT_145ad6910 = (uint8_t *)&DAT_145ad6990;
        DAT_145ad6990 = &DAT_142d51528;
    }
    DAT_145b04738 = DAT_145ad6910;
}
}   // namespace f4m_140f90350

// @f4 0x140f90520
namespace f4m_140f90520 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The memory context this thread files its allocations under.  src: PC_PDB_2019 (enum name)
enum MEM_CONTEXT
{
    MC_UNK_73 = 0x73
};

// Files the thread's allocations under one memory context for the life of the scope.  src: PC_PDB_2019 (class name)
class AutoMemContext
{
public:
    // src: PC_PDB_2019 0x1400078e0
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

// src: PC_PDB_2019 (class name)
class AnimationGraph {
public:
    ~AnimationGraph();   // 0x140f8c390
};

// src: PC_PDB_2019 (class name)
class BSRagdollContactListenerModifierInterface {
public:
    static void KillSDM();   // 0x140f9bd00
};

// src: PC_PDB_2019 (class name)
class AnimationFileManagerSingleton {
public:
    static void KillSDM();   // 0x1416a6660
};

// A polymorphic animation-system singleton whose class is not known yet.
class UnkAnimationSingleton {
public:
    virtual ~UnkAnimationSingleton();
};

extern AnimationGraph* DAT_145ac72f8;
extern UnkAnimationSingleton* DAT_145ad6210;
extern UnkAnimationSingleton* DAT_145ac6b68;
extern UnkAnimationSingleton* DAT_145ad6900;
extern UnkAnimationSingleton* DAT_145a59060;
extern UnkAnimationSingleton* DAT_145a590b0;
extern UnkAnimationSingleton* DAT_145ad6908;
extern UnkAnimationSingleton* DAT_145ad6910;
extern void* DAT_145b06908;
extern void* DAT_145b067d8;
extern void* DAT_145b067e0;
extern void* DAT_145b06910;
extern void* DAT_145b04738;

namespace BGSAnimationSystemUtils {

// Tears down the animation system's singletons.
// src: PC_PDB_2019 0x140f90520
void KillSDM()
{
    AutoMemContext context(MC_UNK_73, false, 0, 0);

    if (DAT_145ac72f8) {
        DAT_145ac72f8->~AnimationGraph();
        DAT_145ac72f8 = 0;
    }
    if (DAT_145ad6210) {
        DAT_145ad6210->~UnkAnimationSingleton();
        DAT_145ad6210 = 0;
    }
    if (DAT_145ac6b68) {
        DAT_145ac6b68->~UnkAnimationSingleton();
        DAT_145ac6b68 = 0;
    }
    DAT_145b06908 = 0;
    if (DAT_145ad6900) {
        DAT_145ad6900->~UnkAnimationSingleton();
        DAT_145ad6900 = 0;
    }
    DAT_145b067d8 = 0;
    if (DAT_145a59060) {
        DAT_145a59060->~UnkAnimationSingleton();
        DAT_145a59060 = 0;
    }
    DAT_145b067e0 = 0;
    if (DAT_145a590b0) {
        DAT_145a590b0->~UnkAnimationSingleton();
        DAT_145a590b0 = 0;
    }
    DAT_145b06910 = 0;
    if (DAT_145ad6908) {
        DAT_145ad6908->~UnkAnimationSingleton();
        DAT_145ad6908 = 0;
    }
    BSRagdollContactListenerModifierInterface::KillSDM();
    AnimationFileManagerSingleton::KillSDM();
    DAT_145b04738 = 0;
    if (DAT_145ad6910) {
        DAT_145ad6910->~UnkAnimationSingleton();
        DAT_145ad6910 = 0;
    }

}

}  // namespace BGSAnimationSystemUtils
}   // namespace f4m_140f90520

// @f4 0x140f90690
namespace f4m_140f90690 {
class BSFixedString {
public:
  const char *pData;
  BSFixedString();
  ~BSFixedString();
  const char *QString() const;
};
class BSTObjectArenaScrapAllocBase {
public:
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage)
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs)
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena()
      : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0),
        uiSize(0) {}
  ~BSTObjectArena();

  unsigned size() const { return uiSize; }
  const_iterator end() const {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pEnd) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>
    FilenameArena;

class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  volatile long uiRefCount;
};
template <class T> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    T *pOld = pObject;
    if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
      delete pOld;
  }
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const BSFixedString &);
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationStateImpl(bool);
  virtual bool GetAnimationGraphManagerImpl(
      BSTSmartPointer<BSAnimationGraphManager> &) const;
};
class Actor {
public:
  char pad0[0x48];
  IAnimationGraphManagerHolder animationGraphManagerHolder;
};
class BGSSaveGameBuffer {
public:
  void SaveString(const char *apString, unsigned aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned, unsigned);
  template <class T> void Write(T aValue) {
    unsigned uiEnd = uiBufferPosition + sizeof(T);
    if (uiEnd > uiBufferSize)
      ExpandBuffer(uiEnd);
    *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = aValue;
    uiBufferPosition = uiEnd;
  }
  template <class T> void SaveData(const T *apData, unsigned auiSize) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), 0);
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  void *pVtable;
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};

struct SaveActiveIdles {
  BSFixedString *pProjectName;
  FilenameArena *pFilenames;
};
struct SaveActiveIdlesVisitor {
  SaveActiveIdles *pFunctor;
};
extern void FUN_140f96490(BSAnimationGraphManager *,
                          SaveActiveIdlesVisitor &);

namespace BGSAnimationSystemUtils {
// src: PC_PDB_2019 0x140f90690
void SaveActiveDynamicIdlesForActor(const Actor &arActorC,
                                    BGSSaveGameBuffer *apSaveGameBuffer) {
  BSTSmartPointer<BSAnimationGraphManager> spmanager;
  FilenameArena dynamicFilenameA;
  BSFixedString projectName;
  if (arActorC.animationGraphManagerHolder.GetAnimationGraphManagerImpl(
          spmanager)) {
    SaveActiveIdles saveActiveIdles = {&projectName, &dynamicFilenameA};
    SaveActiveIdlesVisitor myhkbVisitor = {&saveActiveIdles};
    FUN_140f96490(spmanager.pObject, myhkbVisitor);
  }
  apSaveGameBuffer->SaveString(projectName.QString(), 0);
  unsigned uinumIdle = dynamicFilenameA.size();
  apSaveGameBuffer->SaveData(&uinumIdle, 4);
  for (FilenameArena::const_iterator it = dynamicFilenameA.begin(),
                                     last = dynamicFilenameA.end();
       it != last; ++it)
    apSaveGameBuffer->SaveString((*it).QString(), 0);
}
} // namespace BGSAnimationSystemUtils
}   // namespace f4m_140f90690

// @f4 0x140f90cc0
namespace f4m_140f90cc0 {
class TESRace;
class AIProcess;
struct BGSBehaviorRootData;

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();

    uint64_t uiUnknown00;   // meaning unknown
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

template <class T, class Alloc, uint32_t N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T Items[N];
        Page* pNext;
    };

    BSTObjectArena() :
        pHead(nullptr),
        ppTail(&pHead),
        pCurr(nullptr),
        pAvail(nullptr),
        pCurrAddPos(nullptr),
        pCurrHeadPos(nullptr),
        Size(0)
    {
    }
    ~BSTObjectArena();

    Page* pHead;          // +0x08
    Page** ppTail;        // +0x10
    Page* pCurr;          // +0x18
    Page* pAvail;         // +0x20
    T* pCurrAddPos;       // +0x28
    T* pCurrHeadPos;      // +0x30
    uint32_t Size;        // +0x38
};

typedef BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32> BehaviorRootArena;

class AIProcess
{
public:
    bool GetActiveButReleasedRootData(BehaviorRootArena& arRootDataA) const;
    bool GetLoadedButToBeReplacedRootData(BehaviorRootArena& arRootDataA) const;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const unsigned* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            unsigned uiValue = *apValues;
            unsigned uiEnd = iBufferPosition + sizeof(uiValue);
            if (uiEnd > iBufferSize)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned*>(Buffer + iBufferPosition) = uiValue;
            iBufferPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned), auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);

    unsigned char* Buffer;      // +0x08, pdb type BGSSaveLoadBuffer
    unsigned iBufferSize;       // +0x10
    unsigned iBufferPosition;   // +0x14
};

// The layouts of TESForm, TESObjectREFR and Actor (up to +300) are as in the
// other functions of this project; members not marked are reasoned names.
class TESBoundObject;
class TESForm
{
public:
    // Placeholder slots 0x008 to 0x248 (not used here).
    virtual ~TESForm();
    virtual void UnknownVirtual008(); virtual void UnknownVirtual010(); virtual void UnknownVirtual018();
    virtual void UnknownVirtual020(); virtual void UnknownVirtual028(); virtual void UnknownVirtual030();
    virtual void UnknownVirtual038(); virtual void UnknownVirtual040(); virtual void UnknownVirtual048();
    virtual void UnknownVirtual050(); virtual void UnknownVirtual058(); virtual void UnknownVirtual060();
    virtual void UnknownVirtual068(); virtual void UnknownVirtual070(); virtual void UnknownVirtual078();
    virtual void UnknownVirtual080(); virtual void UnknownVirtual088(); virtual void UnknownVirtual090();
    virtual void UnknownVirtual098(); virtual void UnknownVirtual0A0(); virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0(); virtual void UnknownVirtual0B8(); virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(); virtual void UnknownVirtual0D0(); virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0(); virtual void UnknownVirtual0E8(); virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(); virtual void UnknownVirtual100(); virtual void UnknownVirtual108();
    virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
    virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138();
    virtual void UnknownVirtual140(); virtual void UnknownVirtual148(); virtual void UnknownVirtual150();
    virtual void UnknownVirtual158(); virtual void UnknownVirtual160(); virtual void UnknownVirtual168();
    virtual void UnknownVirtual170(); virtual void UnknownVirtual178(); virtual void UnknownVirtual180();
    virtual void UnknownVirtual188(); virtual void UnknownVirtual190(); virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0(); virtual void UnknownVirtual1A8(); virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(); virtual void UnknownVirtual1C0(); virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0(); virtual void UnknownVirtual1D8(); virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(); virtual void UnknownVirtual1F0(); virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200(); virtual void UnknownVirtual208(); virtual void UnknownVirtual210();
    virtual void UnknownVirtual218(); virtual void UnknownVirtual220(); virtual void UnknownVirtual228();
    virtual void UnknownVirtual230(); virtual void UnknownVirtual238(); virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    void* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BSHandleRefObject : public NiRefObject
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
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
    // Placeholder slots 0x250 to 0x480 (not used here).
    virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260();
    virtual void UnknownVirtual268(); virtual void UnknownVirtual270(); virtual void UnknownVirtual278();
    virtual void UnknownVirtual280(); virtual void UnknownVirtual288(); virtual void UnknownVirtual290();
    virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0(); virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8(); virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8(); virtual void UnknownVirtual2D0(); virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(); virtual void UnknownVirtual2E8(); virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300(); virtual void UnknownVirtual308();
    virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320();
    virtual void UnknownVirtual328(); virtual void UnknownVirtual330(); virtual void UnknownVirtual338();
    virtual void UnknownVirtual340(); virtual void UnknownVirtual348(); virtual void UnknownVirtual350();
    virtual void UnknownVirtual358(); virtual void UnknownVirtual360(); virtual void UnknownVirtual368();
    virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380();
    virtual void UnknownVirtual388(); virtual void UnknownVirtual390(); virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0(); virtual void UnknownVirtual3A8(); virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0(); virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8(); virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8(); virtual void UnknownVirtual3F0(); virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400(); virtual void UnknownVirtual408(); virtual void UnknownVirtual410();
    virtual void UnknownVirtual418(); virtual void UnknownVirtual420(); virtual void UnknownVirtual428();
    virtual void UnknownVirtual430(); virtual void UnknownVirtual438(); virtual void UnknownVirtual440();
    virtual void UnknownVirtual448(); virtual void UnknownVirtual450(); virtual void UnknownVirtual458();
    virtual void UnknownVirtual460(); virtual void UnknownVirtual468(); virtual void UnknownVirtual470();
    virtual void UnknownVirtual478(); virtual void UnknownVirtual480();
    // Name reasoned: the base version returns the race of the NPC base object,
    // the Actor version first checks the power armor race.
    virtual TESRace* GetVisualsRace() const;

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;  // +08 guess
    unsigned char ucFlags;        // +10 guess
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess
    unsigned int uiFlags02;  // +0C guess
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
};


// Capture block of the two save lambdas in the source (buffer by reference, race by
// value); the type name is a guess, the callees are the arena ForEach instantiations.
struct SaveSubgraphsFunctor
{
    SaveSubgraphsFunctor(BGSSaveGameBuffer*& arpSaveGameBuffer, const TESRace* apRace) :
        ppSaveGameBuffer(&arpSaveGameBuffer),
        pRace(apRace)
    {
    }

    BGSSaveGameBuffer** ppSaveGameBuffer;   // name guessed
    const TESRace* pRace;                   // name guessed
};

void FUN_140f95530(BehaviorRootArena& arRootDataA, const SaveSubgraphsFunctor& arFunctor);
void FUN_140f958b0(BehaviorRootArena& arRootDataA, const SaveSubgraphsFunctor& arFunctor);

namespace BGSAnimationSystemUtils
{
    void SaveUnrecoverableSubgraphsForActor(const Actor& arActorC, BGSSaveGameBuffer* apSaveGameBuffer);
}

// src: PC_PDB_2019 0x140f90cc0
void BGSAnimationSystemUtils::SaveUnrecoverableSubgraphsForActor(const Actor& arActorC, BGSSaveGameBuffer* apSaveGameBuffer)
{
    AIProcess* pProcess = arActorC.pCurrentProcess;
    const TESRace* pRace = arActorC.GetVisualsRace();
    BehaviorRootArena activeButReleasedBehaviorRootA;
    BehaviorRootArena loadedButToBeReplacedBehaviorRootA;
    if (pRace && pProcess) {
        pProcess->GetActiveButReleasedRootData(activeButReleasedBehaviorRootA);
        pProcess->GetLoadedButToBeReplacedRootData(loadedButToBeReplacedBehaviorRootA);
    }

    uint32_t numActiveButReleasedSubgraph = activeButReleasedBehaviorRootA.Size;
    apSaveGameBuffer->SaveData(&numActiveButReleasedSubgraph, 1, 0);
    FUN_140f95530(activeButReleasedBehaviorRootA, SaveSubgraphsFunctor(apSaveGameBuffer, pRace));

    uint32_t numLoadedToBeReplacedSubgraph = loadedButToBeReplacedBehaviorRootA.Size;
    apSaveGameBuffer->SaveData(&numLoadedToBeReplacedSubgraph, 1, 0);
    FUN_140f958b0(loadedButToBeReplacedBehaviorRootA, SaveSubgraphsFunctor(apSaveGameBuffer, pRace));
}
}   // namespace f4m_140f90cc0

// @f4 0x140f90e10
namespace f4m_140f90e10 {
// Loads two lists of named entries from a save buffer. Each entry has a name, a list of
// names and a flag byte (the second list also a 4-byte value, from version 0x27 on); only
// entries whose names are all valid are kept. Both lists are then handed to the owner.

class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

void FUN_141b11be0(void* allocator);
void FUN_141b10fc0(void* base);

// Small array: the block is stored inline while the top bit of the capacity is set.
template <class T>
struct SmallArray_FUN_140f90e10 {
    uint32_t capacity;
    uint32_t pad04;
    T* data;
    uint32_t size;
    uint32_t pad14;

    T* Items() { return (capacity & 0x80000000) ? (T*)&data : data; }
    uint32_t IsInline() const { return capacity >> 31; }
    T* Data() { return IsInline() ? (T*)&data : data; }
    void Destroy()
    {
        if (IsInline() || data) {
            uint32_t count = size;
            T* item = Data();
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            FUN_141b11be0(this);
            size = 0;
        }
        FUN_141b10fc0(&size);
    }
};

template <class T>
struct PodArray_FUN_140f90e10 {
    uint32_t capacity;
    uint32_t pad04;
    T* data;
    uint32_t size;
    uint32_t pad14;
    ~PodArray_FUN_140f90e10()
    {
        if ((capacity & 0x80000000) || data) {
            FUN_141b11be0(this);
            size = 0;
        }
        FUN_141b10fc0(&size);
    }
};

template <class T>
struct NameArray_FUN_140f90e10 : SmallArray_FUN_140f90e10<T> {
    ~NameArray_FUN_140f90e10() { this->Destroy(); }
};

struct Entry_FUN_140031300 {
    Entry_FUN_140031300();

    void* unk00;
    PodArray_FUN_140f90e10<uint64_t> listA;
    PodArray_FUN_140f90e10<uint64_t> listB;
    NameArray_FUN_140f90e10<BSFixedString> names;
    uint32_t value50;
    uint32_t unk54;
    BSFixedString name;
    void* unk60;
    uint8_t unk68[2];
    bool flag6A;
    uint8_t unk6B[5];
};

void FUN_140031370(Entry_FUN_140031300* slot, Entry_FUN_140031300* source);

struct EntryBlock_FUN_140f90e10 {
    Entry_FUN_140031300 entries[32];
    EntryBlock_FUN_140f90e10* next;
};

struct PoolAllocator_FUN_141b13830 {
    PoolAllocator_FUN_141b13830();
    void* unk00;
};

EntryBlock_FUN_140f90e10* FUN_141b138a0(PoolAllocator_FUN_141b13830* allocator, size_t size);
void FUN_141b13890(PoolAllocator_FUN_141b13830* allocator);

struct EntryList_FUN_140f90e10 {
    PoolAllocator_FUN_141b13830 allocator;
    EntryBlock_FUN_140f90e10* head;
    EntryBlock_FUN_140f90e10** tail;
    EntryBlock_FUN_140f90e10* current;
    EntryBlock_FUN_140f90e10* freeBlocks;
    Entry_FUN_140031300* nextSlot;
    EntryBlock_FUN_140f90e10* first;
    uint32_t count;

    EntryList_FUN_140f90e10() : head(0), tail(&head), current(0), freeBlocks(0), nextSlot(0), first(0), count(0) {}
    ~EntryList_FUN_140f90e10();

    void Add(Entry_FUN_140031300* entry)
    {
        if (!current || nextSlot == current->entries + 32) {
            EntryBlock_FUN_140f90e10* block = freeBlocks;
            if (block)
                freeBlocks = block->next;
            else
                block = FUN_141b138a0(&allocator, sizeof(EntryBlock_FUN_140f90e10));
            if (block) {
                EntryBlock_FUN_140f90e10** link = &block->next;
                *link = 0;
                *tail = block;
                tail = link;
                current = block;
            } else {
                block = 0;
                current = 0;
            }
            first = first ? first : block;
            nextSlot = block->entries;
        }
        ++count;
        Entry_FUN_140031300* placed = nextSlot++;
        if (placed)
            FUN_140031370(placed, entry);
    }
};
void FUN_1400b1ec0(EntryList_FUN_140f90e10* list, bool freeBlocks);

inline EntryList_FUN_140f90e10::~EntryList_FUN_140f90e10()
{
    FUN_1400b1ec0(this, true);
    FUN_141b13890(&allocator);
}

struct LoadBuffer_FUN_140f90e10 {
    virtual void Unk00();
    virtual uint8_t GetVersion();
};

void FUN_140d06e20(LoadBuffer_FUN_140f90e10* buffer, void* out, uint32_t size, uint32_t elementSize);
void FUN_140d06d40(LoadBuffer_FUN_140f90e10* buffer, BSFixedString* out);
void FUN_140f9a0f0(SmallArray_FUN_140f90e10<BSFixedString>* names, uint32_t count);
int FUN_141b42170(BSFixedString* name);
void FUN_14009b2e0(void* owner, EntryList_FUN_140f90e10* first, EntryList_FUN_140f90e10* second);

struct Owner_FUN_140f90e10 {
    void LoadGame(LoadBuffer_FUN_140f90e10* buffer);

    uint8_t unk000[0x100];
    void* target;
};

void Owner_FUN_140f90e10::LoadGame(LoadBuffer_FUN_140f90e10* buffer)
{
    uint32_t count = 0;
    FUN_140d06e20(buffer, &count, 4, 4);
    EntryList_FUN_140f90e10 first;
    for (uint32_t i = 0; i < count; ++i) {
        Entry_FUN_140031300 entry;
        FUN_140d06d40(buffer, &entry.name);
        uint32_t nameCount = 0;
        FUN_140d06e20(buffer, &nameCount, 4, 4);
        FUN_140f9a0f0(&entry.names, nameCount);
        bool valid = true;
        for (uint32_t j = 0; j < nameCount; ++j) {
            FUN_140d06d40(buffer, &entry.names.Items()[j]);
            valid = valid && FUN_141b42170(&entry.names.Items()[j]) != 0;
        }
        FUN_140d06e20(buffer, &entry.flag6A, 1, 1);
        if (FUN_141b42170(&entry.name) && entry.names.size && valid)
            first.Add(&entry);
    }
    uint32_t secondCount = 0;
    EntryList_FUN_140f90e10 second;
    if (buffer->GetVersion() >= 0x27) {
        FUN_140d06e20(buffer, &secondCount, 4, 4);
        for (uint32_t i = 0; i < secondCount; ++i) {
            Entry_FUN_140031300 entry;
            uint32_t value = 0;
            FUN_140d06e20(buffer, &value, 4, 4);
            entry.value50 = value;
            FUN_140d06d40(buffer, &entry.name);
            uint32_t nameCount = 0;
            FUN_140d06e20(buffer, &nameCount, 4, 4);
            FUN_140f9a0f0(&entry.names, nameCount);
            bool valid = true;
            for (uint32_t j = 0; j < nameCount; ++j) {
                FUN_140d06d40(buffer, &entry.names.Items()[j]);
                valid = valid && FUN_141b42170(&entry.names.Items()[j]) != 0;
            }
            FUN_140d06e20(buffer, &entry.flag6A, 1, 1);
            if (FUN_141b42170(&entry.name) && entry.names.size && valid)
                second.Add(&entry);
        }
    }
    if (count > 0 || secondCount != 0)
        FUN_14009b2e0(target, &first, &second);
}
}   // namespace f4m_140f90e10
