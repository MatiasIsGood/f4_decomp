// src/f4staging/f4blk_140580000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x14058d630
namespace f4m_14058d630 {
class HandleManager;
class BGSScene;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: reasoned name (walks the elements of the array by pointer)
    class iterator
    {
    public:
        iterator(T* apElement) : pElement(apElement) {}
        T& operator*() const { return *pElement; }
        iterator& operator++()
        {
            ++pElement;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pElement != arOther.pElement; }

    private:
        T* pElement;
    };

    // src: reasoned name (the first element, or no element when the array is empty)
    // Q14: written as 'p = 0; if (size) p = data;'; the ?: form tests the count with the jump the other way and
    // places the empty-array block out of line.
    iterator begin()
    {
        T* pFirst = 0;
        if (size)
            pFirst = static_cast<T*>(data);
        return iterator(pFirst);
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    // Q14: the empty test comes first ('!size ? 0 : ...'); with the arms the other way round the empty-array block
    // moves behind the computed end.
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }

    // src: reasoned name (hands every element to the functor in order and stops early when the functor asks to)
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (; it != itEnd; ++it) {
            // Q14: the element is reached through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
            const iterator& itCurrent = it;
            eResult = arFunctor(*itCurrent);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
// src: reasoned names (the virtual function this function calls, by slot)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06();
    virtual bool AllowFaceTarget(BGSScene* apScene);    // 07

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0, ActionsA at 90, pParentQuest at a8)
class BGSScene : public TESForm
{
public:
    bool AllowFaceTarget(TESObjectREFR* apRef);

    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    BSTArray<BGSSceneAction*> ActionsA;     // 90
    TESQuest* pParentQuest;                 // a8
};

// src: reasoned name (the scene's own AllowFaceTargetFunctor: scene at 00, reference at 08, answer at 10)
// Asks every active action played by the reference whether it lets the reference face its target.
struct FaceTargetCheck
{
    FaceTargetCheck(BGSScene* apScene, TESObjectREFR* apRef) : pScene(apScene), pRef(apRef), bAllow(false) {}

    BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
    {
        if (apAction && apAction->bActive) {
            // Look up the reference that fills the action's alias.
            BSScopedHandleRef<TESObjectREFR> spref(
                LookupRefByHandle(pScene->pParentQuest->GetAliasedRef(apAction->iActorID)));
            // The action is played by this reference: it decides.
            if (spref == pRef)
                bAllow = apAction->AllowFaceTarget(pScene);
        }
        return BSContainer::Continue;
    }

    BGSScene* pScene;           // 00
    TESObjectREFR* pRef;        // 08
    bool bAllow;                // 10
};

// src: PC_PDB_2019 0x14058d630
bool BGSScene::AllowFaceTarget(TESObjectREFR* apRef)
{
    // Ask every action of the scene; the last action played by the reference has the final word.
    FaceTargetCheck functor(this, apRef);
    ActionsA.ForEach(functor);
    return functor.bAllow;
}
}   // namespace f4m_14058d630

// @f4 0x14058d8f0
namespace f4m_14058d8f0 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class HandleManager;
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
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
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

class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
template<class T, class Owner> struct NiTFlags
{
    T flags; // name is a guess
    bool GetBit(unsigned shift) const { return ((flags >> shift) & 1) != 0; }
};
template<class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {};
class BGSScenePhase;
class BGSSceneAction;
class TESQuest;
enum SCENE_PROGRESSION_TYPE { Progression1 = 1, Progression2 = 2 };
enum ACTOR_ACTION_TYPE { Action1 = 1, Action2, Action3 };

class BGSScene;
extern bool FUN_1402c21f0(BGSScene*); // Out-of-line copy of the template-scene flag lookup.

class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    void EvaluateProgressionFlag(SCENE_PROGRESSION_TYPE aeType, bool abActionDone, ACTOR_ACTION_TYPE aeAction);
    void RestartAllCurrentPhaseActions();
    bool CanActorsRunScene();
protected:
    void AddorRemoveSceneOnActors(bool);
private:
    NiTFlags<unsigned, BGSScene> m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned> ActorsA;
    BSTArray<unsigned> ActorFlagsA;
    BSTArray<unsigned> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned uiFlags;

};

class MenuOpenCloseEvent;
struct PositionPlayerEvent;
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
class BSInputEnableLayer;
class MenuTopicManager : public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SpeakerShutMenu(TESObjectREFR*, BGSScene*, bool);
    // Field names reasoned from the MenuTopicManager methods in the symbol map.
    BSPointerHandle<TESObjectREFR> hSpeaker;
    BSPointerHandle<TESObjectREFR> hLastSpeaker;
    BSInputEnableLayer* pInputLayer;
    float fLookTimer;
    float fOutofDialogueMenuTimer;
    float uiUnknown30; // meaning unknown
    float uiUnknown34; // meaning unknown
    float uiUnknown38; // meaning unknown
    NiPoint3 CenterPoint;
    unsigned uiUnknown48; // meaning unknown
    bool uiUnknown4C; // meaning unknown
};
extern MenuTopicManager* DAT_1458ceb30; // MenuTopicManager::pinstanceS


// src: PC_PDB_2019 0x14058d8f0
void BGSScene::EvaluateProgressionFlag(SCENE_PROGRESSION_TYPE aeType, bool abActionDone, ACTOR_ACTION_TYPE aeAction)
{
    switch (aeType) {
    case Progression1:
        if (abActionDone && m_uFlags.GetBit(0)) {
            switch (aeAction) {
            case Action1: m_uFlags.flags &= ~0x40u; break;
            case Action2: m_uFlags.flags &= ~0x80u; break;
            case Action3: m_uFlags.flags &= ~0x100u; break;
            }
            if (!m_uFlags.GetBit(6) && !m_uFlags.GetBit(7) && !m_uFlags.GetBit(8) && !m_uFlags.GetBit(5)) {
                m_uFlags.flags &= ~4u;
                RestartAllCurrentPhaseActions();
            }
            if (CanActorsRunScene())
                AddorRemoveSceneOnActors(true);
        } else {
            m_uFlags.flags |= 4;
            switch (aeAction) {
            case Action1: m_uFlags.flags |= 0x40; break;
            case Action2: m_uFlags.flags |= 0x80; break;
            case Action3: m_uFlags.flags |= 0x100; break;
            }
            NiPointer<TESObjectREFR> spspeaker;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                BSPointerHandle<TESObjectREFR>(DAT_1458ceb30->hSpeaker), spspeaker);
            bool hasDialogueFlag;
            if (pTemplateScene)
                hasDialogueFlag = FUN_1402c21f0(pTemplateScene);
            else
                hasDialogueFlag = (uiFlags & 0x20) != 0;
            if (hasDialogueFlag && DAT_1458ceb30->uiUnknown4C)
                DAT_1458ceb30->SpeakerShutMenu(spspeaker, this, true);
        }
        break;
    case Progression2:
        if (!abActionDone)
            m_uFlags.flags |= 0x100000;
        break;
    }
}
}   // namespace f4m_14058d8f0

// @f4 0x14058da70
namespace f4m_14058da70 {
class BGSScene;
extern bool FUN_1402c21f0(const BGSScene *);
class TESObjectREFR : public TESForm {
public:
  virtual void unresolved_vfunc_74();
  virtual void unresolved_vfunc_75();
  virtual void unresolved_vfunc_76();
  virtual void unresolved_vfunc_77();
  virtual void unresolved_vfunc_78();
  virtual void unresolved_vfunc_79();
  virtual void unresolved_vfunc_80();
  virtual void unresolved_vfunc_81();
  virtual void unresolved_vfunc_82();
  virtual void unresolved_vfunc_83();
  virtual void unresolved_vfunc_84();
  virtual void unresolved_vfunc_85();
  virtual void unresolved_vfunc_86();
  virtual void unresolved_vfunc_87();
  virtual void unresolved_vfunc_88();
  virtual void unresolved_vfunc_89();
  virtual void unresolved_vfunc_90();
  virtual void unresolved_vfunc_91();
  virtual BGSScene *GetCurrentScene() const throw();
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
  const T &operator[](unsigned int i) const {
    return static_cast<const T *>(this->data)[i];
  }
};

class TESQuest {
public:
  char questData[0xf4];
  unsigned short usFlags;
  bool IsEnabled() const { return (usFlags & 1) != 0; }
  bool IsStopping() const { return (usFlags & 0x80) != 0; }
  bool IsRunning() const {
    return IsEnabled() && !IsStopping() && !spPromoteTask;
  }
  bool WaitForScene() const { return (usFlags & 0x8000) != 0; }
  char questState[0x2d0 - 0xf6];
  void *spPromoteTask;
  void SetEnabled(bool);
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
namespace TESSceneEvent {
enum SceneEventType { BeginScene, EndScene };
}
struct BSIntrusiveRefCounted {
  unsigned int uiRefCount;
  BSIntrusiveRefCounted() : uiRefCount(0) {}
};
class BSStorage;
namespace REFREventCallbacks {
class IEventCallback : public BSIntrusiveRefCounted {
public:
  virtual ~IEventCallback();
  virtual void operator()() = 0;
  virtual bool Save(BSStorage &) const;

protected:
  virtual const BSFixedString &GetType() const = 0;
  virtual bool Load(const BSStorage &);
};
} // namespace REFREventCallbacks
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pObject;
  explicit BSTSmartPointer(T *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(reinterpret_cast<long *>(&p->uiRefCount));
  }
  ~BSTSmartPointer() {
    T *p = pObject;
    if (p && !_InterlockedDecrement(reinterpret_cast<long *>(&p->uiRefCount)))
      delete p;
  }
};
namespace TESObjectREFR_Events {
void SendScene(unsigned int, TESSceneEvent::SceneEventType, unsigned short,
               const BSTSmartPointer<REFREventCallbacks::IEventCallback> &);
}
namespace {
class SceneResultsCallBack : public REFREventCallbacks::IEventCallback {
public:
  unsigned int iSceneFormID;
  explicit SceneResultsCallBack(unsigned int formID) : iSceneFormID(formID) {}
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
  virtual ~SceneResultsCallBack();
  virtual void operator()();
  virtual bool Save(BSStorage &) const;

protected:
  virtual const BSFixedString &GetType() const;
  virtual bool Load(const BSStorage &);
};
} // namespace
extern const unsigned short DAT_142cbbbc0;
struct SceneStages {
  unsigned short begin, end;
  SceneStages() : begin(DAT_142cbbbc0), end(DAT_142cbbbc0) {}
};
struct SceneStageEntry {
  BGSScene *scene;
  SceneStages stages;
  SceneStageEntry *next;
};
extern unsigned DAT_143714724;
extern SceneStageEntry *DAT_143714730;
extern SceneStageEntry *DAT_143714740;

template <class T, class Owner> class NiTFlags {
public:
  T Flags;
  bool GetBit(unsigned bit) const { return ((Flags >> bit) & 1u) != 0; }
  void SetBit(unsigned bit, bool value) {
    T mask = T(1) << bit;
    if (value)
      Flags |= mask;
    else
      Flags &= ~mask;
  }
};
template <class K> struct BSTScatterTableDefaultHashPolicy {
  static unsigned GetHash(K key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
};
class BGSScenePhase {
public:
  void Revert(BGSLoadFormBuffer *);
};
class BGSSceneAction;
class BGSScene : public TESForm {
public:
  void *keywordInterface;
  NiTFlags<unsigned, BGSScene> m_uFlags;
  BSTArray<BGSScenePhase *> PhasesA;
  BSTArray<unsigned> ActorsA;
  BSTArray<unsigned> ActorFlagsA, ActorProgressionFlagsA;
  BSTArray<BGSSceneAction *> ActionsA;
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  bool testSceneBit(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  char sceneData[0x10];
  unsigned iCurrentActivePhase, iStartPhase;
  float fRandomSceneTimer, fMaxREFDistanceCenter;
  enum SceneFlagBit { Active = 0, Starting = 2, Stopping = 20 };
  bool IsPlaying() const { return m_uFlags.GetBit(Active); }
  __forceinline const SceneStageEntry *FindStages() const {
    const unsigned hash =
        BSTScatterTableDefaultHashPolicy<const BGSScene *>::GetHash(this);
    const SceneStageEntry *found = 0;
    if (DAT_143714740) {
      const SceneStageEntry *entry =
          DAT_143714740 + (hash & (DAT_143714724 - 1));
      if (entry && entry->next) {
        do {
          if (entry->scene == this) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != DAT_143714730);
      }
    }
    return found;
  }
  __forceinline void GetQuestStages(unsigned short &begin,
                                    unsigned short &end) const {
    SceneStages stages;
    const SceneStageEntry *entry = FindStages();
    if (entry)
      stages = entry->stages;
    begin = stages.begin;
    end = stages.end;
  }
  void SetSceneActive(bool);

protected:
  void StopAllActions();

public:
  struct StartSceneActionsOnEarlyExit {
    BGSScene *scene;
  };
  bool IsDialogueScene() const {
    if (pTemplateScene)
      return FUN_1402c21f0(pTemplateScene);
    return ((uiFlags >> 5) & 1) != 0;
  }

protected:
  void AddorRemoveSceneOnActors(bool);
};

class UI {
public:
  char state[0x1e0];
  unsigned uiMenuMode;
  bool InMenuMode() const { return uiMenuMode > 0; }
};
class PlayerCharacter : public TESObjectREFR {
public:
  char playerState[0xd70 - sizeof(TESObjectREFR)];
  BGSScene *pCurrentScene;
  char holotapeState[0xe01 - 0xd78];
  unsigned char playerFlags;
  const BGSScene *QHoloTapeScene() const;
  void EnableRadio(bool);
  void PlayHoloTapeSound(bool);
};
class MenuTopicManager {
public:
  char topicState[0x4c];
  bool bMenuOpen;
  char dialogueState[5];
  bool bClosing;
  void SpeakerShutMenu(TESObjectREFR *, BGSScene *, bool);
};
extern PlayerCharacter *DAT_145aa4388;
extern UI *DAT_1458d0898;
extern MenuTopicManager *DAT_1458ceb30;
extern bool DAT_1459da8b0;
extern float DAT_1459da8b4;
extern int FUN_1405930b0(BSTArray<BGSSceneAction *> *,
                         BGSScene::StartSceneActionsOnEarlyExit &);

// src: PC_PDB_2019 0x14058da70
void BGSScene::SetSceneActive(bool abFlag) {
  m_uFlags.SetBit(Stopping, false);
  bool bactive = IsPlaying();
  if (bactive && !abFlag) {
    iCurrentActivePhase = PhasesA.size;
    bool wait = !DAT_1458d0898->InMenuMode() && pParentQuest->IsRunning() &&
                pParentQuest->WaitForScene();
    if (!m_uFlags.GetBit(4)) {
      StartSceneActionsOnEarlyExit func = {this};
      FUN_1405930b0(&ActionsA, func);
      m_uFlags.SetBit(3, false);
      BSTSmartPointer<REFREventCallbacks::IEventCallback> spcallback(
          new SceneResultsCallBack(iFormID));
      unsigned short begin, end;
      GetQuestStages(begin, end);
      TESObjectREFR_Events::SendScene(iFormID, TESSceneEvent::EndScene, end,
                                      spcallback);
      m_uFlags.SetBit(4, true);
      if (wait)
        return;
    } else if (wait && !m_uFlags.GetBit(3))
      return;
    if (this == DAT_145aa4388->QHoloTapeScene()) {
      DAT_145aa4388->EnableRadio(true);
      DAT_145aa4388->PlayHoloTapeSound(false);
    }
    if (DAT_1459da8b0 && m_uFlags.GetBit(5))
      DAT_1459da8b0 = false;
    if (testSceneBit(12))
      DAT_145aa4388->playerFlags &= ~0x80;
    StopAllActions();
    for (unsigned i = 0; i < PhasesA.size; ++i)
      PhasesA[i]->Revert(0);
    if (IsDialogueScene() && DAT_1458ceb30->bMenuOpen &&
        !DAT_1458ceb30->bClosing)
      DAT_1458ceb30->SpeakerShutMenu(0, this, true);
    AddorRemoveSceneOnActors(false);
    iCurrentActivePhase = ~0u;
    iStartPhase = ~0u;
    m_uFlags.SetBit(1, false);
    fRandomSceneTimer = 3.402823466e38f;
    fMaxREFDistanceCenter = 0;
    RemoveChange(0x80000000);
    m_uFlags.Flags &= ~0x18u;
    if (m_uFlags.GetBit(5))
      DAT_1459da8b4 = 0;
    m_uFlags.SetBit(0, false);
    m_uFlags.SetBit(2, false);
    m_uFlags.SetBit(6, false);
    m_uFlags.SetBit(7, false);
    m_uFlags.SetBit(8, false);
    if (testSceneBit(1))
      pParentQuest->SetEnabled(false);
    m_uFlags.SetBit(9, false);
    PlayerCharacter *player = DAT_145aa4388;
    if ((player->GetCurrentScene() ? player->GetCurrentScene()
                                   : player->pCurrentScene) == this)
      DAT_145aa4388->pCurrentScene = 0;
    m_uFlags.SetBit(Stopping, false);
  } else if (!bactive && abFlag) {
    AddChange(0x80000000);
    m_uFlags.SetBit(Active, true);
  }
}
}   // namespace f4m_14058da70

// @f4 0x14058de30
namespace f4m_14058de30 {
class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  template<class H> explicit NiPointer(const H& handle) throw();

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *const &value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class BGSScene;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual BGSScene* GetCurrentScene() const throw();
    virtual void SetCurrentScene(BGSScene* scene) throw();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
template<class T> template<class H> NiPointer<T>::NiPointer(const H& handle) throw() : ptr(0) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
}
template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray : public Alloc, public BSTArrayBase {
public:
    const T& operator[](unsigned int i) const { return static_cast<const T*>(this->data)[i]; }
};

class TESQuest {
public:
    ObjectHandle GetAliasedRef(unsigned int aiAliasID) const;
};
namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned __int64, unsigned); }
namespace TESSceneEvent { enum SceneEventType { BeginScene }; }
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};
class BSStorage;
namespace REFREventCallbacks {
class IEventCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IEventCallback();
    virtual void operator()() = 0;
    virtual bool Save(BSStorage&) const;
protected:
    virtual const BSFixedString& GetType() const = 0;
    virtual bool Load(const BSStorage&);
};
}
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* pObject;
    explicit BSTSmartPointer(T* p) : pObject(p) {
        if (p) _InterlockedIncrement(reinterpret_cast<long*>(&p->uiRefCount));
    }
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p && !_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount))) delete p;
    }
};
namespace TESObjectREFR_Events {
void SendScene(unsigned int, TESSceneEvent::SceneEventType, unsigned short,
               const BSTSmartPointer<REFREventCallbacks::IEventCallback>&);
}
namespace {
class SceneResultsCallBack : public REFREventCallbacks::IEventCallback {
public:
    unsigned int iSceneFormID;
    explicit SceneResultsCallBack(unsigned int formID) : iSceneFormID(formID) {}
    static void* operator new(size_t size) throw() { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    virtual ~SceneResultsCallBack();
    virtual void operator()();
    virtual bool Save(BSStorage&) const;
protected:
    virtual const BSFixedString& GetType() const;
    virtual bool Load(const BSStorage&);
};
}
extern const unsigned short DAT_142cbbbc0;
struct SceneStages {
    unsigned short begin, end;
    SceneStages() : begin(DAT_142cbbbc0), end(DAT_142cbbbc0) {}
};
struct SceneStageEntry { BGSScene* scene; SceneStages stages; SceneStageEntry* next; };
extern unsigned DAT_143714724;
extern SceneStageEntry* DAT_143714730;
extern SceneStageEntry* DAT_143714740;


template<class T, class Owner> class NiTFlags {
public:
    T Flags;
    bool GetBit(unsigned bit) const { return ((Flags >> bit) & 1u) != 0; }
    void SetBit(unsigned bit, bool value) {
        T mask = T(1) << bit;
        if (value) Flags |= mask;
        else Flags &= ~mask;
    }
};
template<class K> struct BSTScatterTableDefaultHashPolicy {
    static unsigned GetHash(K key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }
};
class BGSScene : public TESForm {
public:
    void* keywordInterface;
    NiTFlags<unsigned, BGSScene> m_uFlags;
    char phaseArray[0x18];
    BSTArray<unsigned> ActorsA;
    char remainingArrays[0x48];
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    char sceneData[0x14];
    unsigned iCurrentActivePhase;
    const BSTArray<unsigned>& GetActors() const;
    enum SceneFlagBit { Active = 0, Starting = 2, Stopping = 20 };
    bool IsPlaying() const { return m_uFlags.GetBit(Active); }
    void SetActiveFlag(bool active) {
        const bool playing = IsPlaying();
        if (playing && !active) {
            AddChange(0x80000000);
            m_uFlags.SetBit(Active, false);
        } else if (!playing && active) {
            AddChange(0x80000000);
            m_uFlags.SetBit(Active, true);
        }
    }
    const SceneStageEntry* FindStages() const {
        const unsigned hash = BSTScatterTableDefaultHashPolicy<const BGSScene*>::GetHash(this);
        const SceneStageEntry* found = 0;
        if (DAT_143714740) {
            const SceneStageEntry* entry = DAT_143714740 + (hash & (DAT_143714724 - 1));
            if (entry && entry->next) {
                do {
                    if (entry->scene == this) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != DAT_143714730);
            }
        }
        return found;
    }
    void GetQuestStages(unsigned short& begin, unsigned short& end) const {
        SceneStages stages;
        const SceneStageEntry* entry = FindStages();
        if (entry) stages = entry->stages;
        begin = stages.begin;
        end = stages.end;
    }
    void ForceSceneStart();
protected:
    void AddorRemoveSceneOnActors(bool);
};

// src: PC_PDB_2019 0x14058de30
void BGSScene::ForceSceneStart() {
    const BSTArray<unsigned>& actors = pTemplateScene ? pTemplateScene->GetActors() : ActorsA;
    for (unsigned i = 0; i < actors.size; ++i) {
        NiPointer<TESObjectREFR> spref(pParentQuest->GetAliasedRef(actors[i]));
        if (spref.ptr) {
            BGSScene* previous = spref.ptr->GetCurrentScene();
            if (previous) {
                if (previous->IsPlaying()) previous->m_uFlags.SetBit(Stopping, true);
                spref.ptr->SetCurrentScene(0);
            }
        }
    }
    m_uFlags.SetBit(Stopping, false);
    SetActiveFlag(true);
    BSTSmartPointer<REFREventCallbacks::IEventCallback> spcallback(new SceneResultsCallBack(iFormID));
    unsigned short begin, end;
    GetQuestStages(begin, end);
    TESObjectREFR_Events::SendScene(iFormID, TESSceneEvent::BeginScene, begin, spcallback);
    iCurrentActivePhase = 0;
    AddorRemoveSceneOnActors(true);
    m_uFlags.SetBit(Starting, true);
}
}   // namespace f4m_14058de30
