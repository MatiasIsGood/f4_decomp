// src/f4staging/f4blk_141160000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "MemoryManager.h"

// @f4 0x1411600f0
namespace f4m_1411600f0 {
class HandleManager;
class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BGSLocation;
class NiPoint3;
class DialogueResponse;
class ActorCause;
struct FORM;
class BSFixedString;
template <class Key, class Value> class BSTHashMap;

namespace MagicSystem
{
    enum CastingType : int { kConcentration = 2 };  // value name is a guess
    enum CastingSource : int { kRightHand = 1 };     // value name is a guess
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Virtual slot names come from the symbol map (TESForm vtable);
// slots it does not name are UnknownVirtual<offset>. Parameter names are guesses.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnknownVirtual050();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buf) const;
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void InitLoadGame(BGSLoadFormBuffer* buf);
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void Revert(BGSLoadFormBuffer* buf);
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned int formID, bool updateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    void* SourceFiles;  // +08 a TESFileContainer, not used here
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class MagicCaster;

// Only the TESForm and BSHandleRefObject bases are declared; the later bases are not used here.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void RemoveAllObjectsWorn();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
    // Later slots are not used here.
};

class Actor : public TESObjectREFR {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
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
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> DAT_1438cce04;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned auiIndex) const { return static_cast<const T*>(this->GetBuffer())[auiIndex]; }
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const
    {
        return (uiCapacity & 0x80000000) ? (void*)kData.cLocalBuffer : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class BSFixedString;
class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;
// A countdown measured on the AI clock (member names are guesses).
class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
struct CombatFlagsT
{
    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred

        template <class T>
        T* Get() const;
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;

    void SetFailed(bool abFailed);
    void Ascend();

    template <class T>
    T* GetCurrentContext() const
    {
        return ContextPtr.Get<T>();
    }
};

template <class T>
T* CombatBehaviorThread::ObjectPtr::Get() const
{
    return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackPosition].second);
}

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// Names are guesses: +28 is tested for null, +30 compared with a state value.
class MagicCaster
{
public:
    enum State : int { kConcentrating = 6 };  // value name is a guess

    virtual ~MagicCaster();

    uint64_t uiUnknown08;      // +08 meaning unknown
    uint64_t uiUnknown10;      // +10 meaning unknown
    uint64_t uiUnknown18;      // +18 meaning unknown
    uint64_t uiUnknown20;      // +20 meaning unknown
    class MagicItem* pCurrentSpell;  // +28 guess
    State eState;              // +30 guess
};

// The slots before GetCastingType are placeholders: they are not used here.
class MagicItem : public TESForm
{
public:
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual MagicSystem::CastingType GetCastingType() const;  // name is a guess (returns a data field)
};

class CombatInventoryItem;

// Only the members this function needs (field names are guesses).
class CombatBehaviorContextMagic
{
public:
    bool CheckStartCast() const;
    bool CheckDualCastSpells() const;
    bool CheckDualCastCost() const;

    uint64_t uiUnknown00;   // +00 static blackboard base, meaning unknown
    MagicItem* pMagicItem;  // +08 set from the inventory item in the constructor
};

class CombatBehaviorBranch
{
};

template <class Context, class Node>
class CombatBehaviorContextChild
{
public:
    Context* GetContext() const
    {
        return DAT_146a8c8f0->GetCurrentContext<Context>();
    }
};

template <class Context>
class CombatBehaviorContextBranch : public CombatBehaviorContextChild<Context, CombatBehaviorBranch>
{
};

class CombatBehaviorPrepareDualCast : public CombatBehaviorContextBranch<CombatBehaviorContextMagic>
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x1411600f0
void CombatBehaviorPrepareDualCast::Enter()
{
    CombatBehaviorContextMagic* pContext = GetContext();
    if (pContext->CheckDualCastSpells() && pContext->CheckDualCastCost() && pContext->CheckStartCast())
    {
        bool bReady = true;
        if (pContext->pMagicItem->GetCastingType() == MagicSystem::kConcentration)
        {
            CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
            MagicCaster* pCaster = spattacker.pPointer->GetMagicCaster(MagicSystem::kRightHand);
            if (pCaster->pCurrentSpell && pCaster->eState != MagicCaster::kConcentrating)
                bReady = false;
        }
        if (bReady)
            return;
    }

    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace f4m_1411600f0

// @f4 0x141160280
namespace f4m_141160280 {
class Actor;
class TESObjectREFR;

extern unsigned DAT_1438cce04;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
namespace MagicSystem {
enum CastingSource { LEFT_HAND, RIGHT_HAND, OTHER, INSTANT };
enum CastingType { CONSTANT_EFFECT, FIRE_AND_FORGET, CONCENTRATION, SCROLL };
}
class MagicItem {
public:
  virtual void SpellVirtual0(); virtual void SpellVirtual1(); virtual void SpellVirtual2(); virtual void SpellVirtual3(); virtual void SpellVirtual4(); virtual void SpellVirtual5(); virtual void SpellVirtual6(); virtual void SpellVirtual7(); virtual void SpellVirtual8(); virtual void SpellVirtual9(); virtual void SpellVirtual10(); virtual void SpellVirtual11(); virtual void SpellVirtual12(); virtual void SpellVirtual13(); virtual void SpellVirtual14(); virtual void SpellVirtual15(); virtual void SpellVirtual16(); virtual void SpellVirtual17(); virtual void SpellVirtual18(); virtual void SpellVirtual19(); virtual void SpellVirtual20(); virtual void SpellVirtual21(); virtual void SpellVirtual22(); virtual void SpellVirtual23(); virtual void SpellVirtual24(); virtual void SpellVirtual25(); virtual void SpellVirtual26(); virtual void SpellVirtual27(); virtual void SpellVirtual28(); virtual void SpellVirtual29(); virtual void SpellVirtual30(); virtual void SpellVirtual31(); virtual void SpellVirtual32(); virtual void SpellVirtual33(); virtual void SpellVirtual34(); virtual void SpellVirtual35(); virtual void SpellVirtual36(); virtual void SpellVirtual37(); virtual void SpellVirtual38(); virtual void SpellVirtual39(); virtual void SpellVirtual40(); virtual void SpellVirtual41(); virtual void SpellVirtual42(); virtual void SpellVirtual43(); virtual void SpellVirtual44(); virtual void SpellVirtual45(); virtual void SpellVirtual46(); virtual void SpellVirtual47(); virtual void SpellVirtual48(); virtual void SpellVirtual49(); virtual void SpellVirtual50(); virtual void SpellVirtual51(); virtual void SpellVirtual52(); virtual void SpellVirtual53(); virtual void SpellVirtual54(); virtual void SpellVirtual55(); virtual void SpellVirtual56(); virtual void SpellVirtual57(); virtual void SpellVirtual58(); virtual void SpellVirtual59(); virtual void SpellVirtual60(); virtual void SpellVirtual61(); virtual void SpellVirtual62(); virtual void SpellVirtual63(); virtual void SpellVirtual64(); virtual void SpellVirtual65(); virtual void SpellVirtual66(); virtual void SpellVirtual67(); virtual void SpellVirtual68(); virtual void SpellVirtual69(); virtual void SpellVirtual70(); virtual void SpellVirtual71(); virtual void SpellVirtual72(); virtual void SpellVirtual73(); virtual void SpellVirtual74(); virtual void SpellVirtual75(); virtual void SpellVirtual76(); virtual void SpellVirtual77(); virtual void SpellVirtual78(); virtual void SpellVirtual79(); virtual void SpellVirtual80(); virtual void SpellVirtual81(); virtual void SpellVirtual82(); virtual void SpellVirtual83(); virtual void SpellVirtual84(); virtual void SpellVirtual85(); virtual void SpellVirtual86(); virtual void SpellVirtual87(); virtual void SpellVirtual88(); virtual void SpellVirtual89(); virtual void SpellVirtual90(); virtual void SpellVirtual91(); virtual void SpellVirtual92(); virtual void SpellVirtual93(); virtual void SpellVirtual94(); virtual void SpellVirtual95(); virtual void SpellVirtual96(); virtual void SpellVirtual97(); virtual void SpellVirtual98(); virtual void SpellVirtual99(); virtual void SpellVirtual100(); virtual void SpellVirtual101(); virtual void SpellVirtual102(); virtual void SpellVirtual103(); virtual void SpellVirtual104();
  virtual MagicSystem::CastingType GetCastingType() const;
};
class MagicCaster {
public:
  virtual ~MagicCaster();
  char pad08[0x20];
  MagicItem *pCurrentSpell;
  int eState;
  float fCastingTimer;
  void InterruptCast(bool abRefund) throw();
};
class TESForm {
public:
  virtual void ActorVirtual0(); virtual void ActorVirtual1(); virtual void ActorVirtual2(); virtual void ActorVirtual3(); virtual void ActorVirtual4(); virtual void ActorVirtual5(); virtual void ActorVirtual6(); virtual void ActorVirtual7(); virtual void ActorVirtual8(); virtual void ActorVirtual9(); virtual void ActorVirtual10(); virtual void ActorVirtual11(); virtual void ActorVirtual12(); virtual void ActorVirtual13(); virtual void ActorVirtual14(); virtual void ActorVirtual15(); virtual void ActorVirtual16(); virtual void ActorVirtual17(); virtual void ActorVirtual18(); virtual void ActorVirtual19(); virtual void ActorVirtual20(); virtual void ActorVirtual21(); virtual void ActorVirtual22(); virtual void ActorVirtual23(); virtual void ActorVirtual24(); virtual void ActorVirtual25(); virtual void ActorVirtual26(); virtual void ActorVirtual27(); virtual void ActorVirtual28(); virtual void ActorVirtual29(); virtual void ActorVirtual30(); virtual void ActorVirtual31(); virtual void ActorVirtual32(); virtual void ActorVirtual33(); virtual void ActorVirtual34(); virtual void ActorVirtual35(); virtual void ActorVirtual36(); virtual void ActorVirtual37(); virtual void ActorVirtual38(); virtual void ActorVirtual39(); virtual void ActorVirtual40(); virtual void ActorVirtual41(); virtual void ActorVirtual42(); virtual void ActorVirtual43(); virtual void ActorVirtual44(); virtual void ActorVirtual45(); virtual void ActorVirtual46(); virtual void ActorVirtual47(); virtual void ActorVirtual48(); virtual void ActorVirtual49(); virtual void ActorVirtual50(); virtual void ActorVirtual51(); virtual void ActorVirtual52(); virtual void ActorVirtual53(); virtual void ActorVirtual54(); virtual void ActorVirtual55(); virtual void ActorVirtual56(); virtual void ActorVirtual57(); virtual void ActorVirtual58(); virtual void ActorVirtual59(); virtual void ActorVirtual60(); virtual void ActorVirtual61(); virtual void ActorVirtual62(); virtual void ActorVirtual63(); virtual void ActorVirtual64(); virtual void ActorVirtual65(); virtual void ActorVirtual66(); virtual void ActorVirtual67(); virtual void ActorVirtual68(); virtual void ActorVirtual69(); virtual void ActorVirtual70(); virtual void ActorVirtual71(); virtual void ActorVirtual72(); virtual void ActorVirtual73(); virtual void ActorVirtual74(); virtual void ActorVirtual75(); virtual void ActorVirtual76(); virtual void ActorVirtual77(); virtual void ActorVirtual78(); virtual void ActorVirtual79(); virtual void ActorVirtual80(); virtual void ActorVirtual81(); virtual void ActorVirtual82(); virtual void ActorVirtual83(); virtual void ActorVirtual84(); virtual void ActorVirtual85(); virtual void ActorVirtual86(); virtual void ActorVirtual87(); virtual void ActorVirtual88(); virtual void ActorVirtual89(); virtual void ActorVirtual90(); virtual void ActorVirtual91(); virtual void ActorVirtual92(); virtual void ActorVirtual93(); virtual void ActorVirtual94(); virtual void ActorVirtual95(); virtual void ActorVirtual96(); virtual void ActorVirtual97(); virtual void ActorVirtual98(); virtual void ActorVirtual99(); virtual void ActorVirtual100(); virtual void ActorVirtual101(); virtual void ActorVirtual102(); virtual void ActorVirtual103(); virtual void ActorVirtual104(); virtual void ActorVirtual105(); virtual void ActorVirtual106(); virtual void ActorVirtual107(); virtual void ActorVirtual108(); virtual void ActorVirtual109(); virtual void ActorVirtual110(); virtual void ActorVirtual111(); virtual void ActorVirtual112(); virtual void ActorVirtual113(); virtual void ActorVirtual114(); virtual void ActorVirtual115(); virtual void ActorVirtual116(); virtual void ActorVirtual117(); virtual void ActorVirtual118(); virtual void ActorVirtual119(); virtual void ActorVirtual120(); virtual void ActorVirtual121(); virtual void ActorVirtual122(); virtual void ActorVirtual123();
  virtual MagicCaster *GetMagicCaster(MagicSystem::CastingSource aeSource);
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  bool CanCast(MagicSystem::CastingSource aeSource) const throw();
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor), hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&DAT_1438cce04) : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};
class CombatController {
public:
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  void *GetBuffer() const { return bLocal ? (void *)&acLocal : pHeap; }
  unsigned uiCapacity : 31;
  unsigned bLocal : 1;
  union {
    void *pHeap;
    char acLocal[N];
  };
};
class CombatBehaviorStack {
public:
  struct ObjectEntry {
    unsigned __int64 uiTypeData;
    unsigned uiOffset;
  };
  class ObjectPtr {
  public:
    template <class T> T *GetObject() const {
      const ObjectEntry *pEntries =
          static_cast<const ObjectEntry *>(pStack->kObjects.GetBuffer());
      return reinterpret_cast<T *>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
    }
    CombatBehaviorStack *pStack;
    unsigned uiIndex;
  };
  char *pBuffer;
  unsigned __int64 uiBufferSize;
  BSTSmallArrayHeapAllocator<0x100> kObjects;
};
class CombatBehaviorThread {
public:
  char aUnknown[0x128];
  CombatBehaviorStack::ObjectPtr kCurrentObject;
  char pad138[0x20];
  CombatBehaviorController *pController;
  bool GetAscendingUpdate() const throw();
  void SetFailed(bool abFailed) throw();
  void Ascend() throw();
  void Descend(unsigned auiIndex) throw();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *GetCombatController() {
  return DAT_146a8c8f0->pController->pCombatController;
}
extern float DAT_143721d88;
class CombatBehaviorContextMagic {
public:
  void *pad00;
  MagicItem *pSpell;
  bool CheckDualCastSpells() const throw();
};
template <class T> class CombatBehaviorContextBranch {};
class CombatBehaviorPrepareDualCast
    : public CombatBehaviorContextBranch<CombatBehaviorContextMagic> {
public:
  void Update();
};
// src: PC_PDB_2019 0x141160280
void CombatBehaviorPrepareDualCast::Update() {
  if (DAT_146a8c8f0->GetAscendingUpdate()) {
    DAT_146a8c8f0->Ascend();
  } else {
    CombatBehaviorContextMagic *context =
        DAT_146a8c8f0->kCurrentObject.GetObject<CombatBehaviorContextMagic>();
    if (!context->CheckDualCastSpells()) {
      CombatBehaviorThread *thread = DAT_146a8c8f0;
      thread->SetFailed(true);
      thread->Ascend();
    } else {
      CombatController *pController = GetCombatController();
      ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
      MagicCaster *caster = spattacker->GetMagicCaster(MagicSystem::RIGHT_HAND);
      if (caster->pCurrentSpell) {
        if (context->pSpell->GetCastingType() == MagicSystem::CONCENTRATION &&
            caster->eState == 6 && !(DAT_143721d88 >= caster->fCastingTimer))
          caster->InterruptCast(false);
      } else if (spattacker->CanCast(MagicSystem::RIGHT_HAND)) {
        DAT_146a8c8f0->Descend(0);
      }
    }
  }
}
}   // namespace f4m_141160280

// @f4 0x141160470
namespace f4m_141160470 {
// CombatBehaviorTreeMagic, virtual function slot 0: builds the magic casting behavior tree.
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    BSFixedString& FUN_141b41fc0(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

namespace MagicSystem {
    enum CastingType {
        kConstantEffect,
        kFireAndForget,
        kConcentration
    };
}

template <class T> class NiPointer;
class CombatInventoryItem;

class CombatBehaviorContextMagic {
public:
    float FUN_14115f580() const;
    float FUN_14115f5c0() const;
    MagicSystem::CastingType FUN_14115f210() const;
};

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& FUN_14088d8b0() const;
};

bool FUN_14087a320(float chance);

class CombatBehaviorTreeNode_FUN_1410cb900;
void FUN_1410cb9e0(CombatBehaviorTreeNode_FUN_1410cb900* parent, CombatBehaviorTreeNode_FUN_1410cb900* child) throw();

// The base tree node; its constructor is the function at 0x1410cb900.
class CombatBehaviorTreeNode_FUN_1410cb900 {
public:
    CombatBehaviorTreeNode_FUN_1410cb900() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    BSFixedString name;
    CombatBehaviorTreeNode_FUN_1410cb900* parent;
    CombatBehaviorTreeNode_FUN_1410cb900** children;
    uint32_t childCount;
    uint32_t childCapacity;
};
typedef CombatBehaviorTreeNode_FUN_1410cb900 TreeNode;

class CombatBehaviorTree;

class CombatBehaviorIdle;
class CombatBehaviorCastConcentrationSpell;
class CombatBehaviorCastImmediateSpell;
class CombatBehaviorPrepareDualCast;
class CombatBehaviorRepeat;
class NextChildSelector;
class ValueChildSelector;
template <class S> class CombatBehaviorFallbackSelector;
template <class S> class CombatBehaviorChildSelector;

template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(F f, const A& a) : func(f), arg(a) {}
    F func;
    A arg;
};
template <class E>
class CombatBehaviorExpression : public E {
public:
    CombatBehaviorExpression(const E& e) : E(e) {}
};

template <class T>
class CombatBehaviorTreeNodeObject : public TreeNode {
public:
    CombatBehaviorTreeNodeObject() {}
    virtual void Unk00();
};
template <class T, class A>
class CombatBehaviorTreeNodeObject1 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject1(A a) : arg(a) {}
    virtual void Unk00();
    A arg;
};
template <class C, class E>
class CombatBehaviorTreeCreateContextNode1 : public TreeNode {
public:
    CombatBehaviorTreeCreateContextNode1(const E& e) : expr(e) {}
    virtual void Unk00();
    E expr;
};
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};
template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, E e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
};
template <class E>
class CombatBehaviorTreeConditionalNode : public TreeNode {
public:
    CombatBehaviorTreeConditionalNode(const E& e, bool f) : expr(e), flag(f) {}
    virtual void Unk00();
    E expr;
    bool flag;
};

void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
// Its constructor is the function at 0x1410c95a0.
class TreeBuilder_FUN_1410c95a0 {
public:
    TreeBuilder_FUN_1410c95a0(const char* name, TreeNode* node) throw();
    ~TreeBuilder_FUN_1410c95a0() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
    TreeBuilder_FUN_1410c95a0& FUN_1410c9430(const TreeBuilder_FUN_1410c95a0& sibling) throw();
    TreeBuilder_FUN_1410c95a0& FUN_1410c94c0(const TreeBuilder_FUN_1410c95a0& children) throw();
    TreeNode* FUN_1410c94f0() throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
typedef TreeBuilder_FUN_1410c95a0 TreeBuilder;
void FUN_1410c96b0(CombatBehaviorTree* tree, TreeNode* root) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

template <class C, class E>
inline TreeNode* CreateContext1(const E& e) {
    return new CombatBehaviorTreeCreateContextNode1<C, E>(e);
}

class NodeHolder {
public:
    NodeHolder(TreeNode* n) : node(n) {}
    operator TreeNode*() const { return node; }
    TreeNode* node;
};

template <class T, class A>
inline NodeHolder CreateHeld1(A arg) {
    return NodeHolder(new CombatBehaviorTreeNodeObject1<T, A>(arg));
}

template <class T, class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.FUN_141b41fc0(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class T, class E>
inline TreeBuilder CreateRandom(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "RandomNode - %s", name);
    node->name.FUN_141b41fc0(BSFixedString(buffer));
    FUN_1410cb9e0(node, child);
    return TreeBuilder(name, child);
}

typedef CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const> MagicFloatFunc;
typedef CombatBehaviorExpression<MagicFloatFunc> MagicFloat;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), MagicFloat> > MagicChance;
typedef CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const> CastingTypeFunc;
typedef CombatBehaviorExpression<CastingTypeFunc> CastingTypeValue;
typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;
typedef CombatBehaviorExpression<EquipItemFunc> EquipItem;

inline MagicChance ChanceTest(float (CombatBehaviorContextMagic::*func)() const) {
    return CombatBehaviorFunc1<bool (*)(float), MagicFloat>(FUN_14087a320, MagicFloatFunc(func));
}

void FUN_141160470(CombatBehaviorTree* tree) {
    FUN_1410c96b0(tree,
        TreeBuilder("Magic Context", CreateContext1<CombatBehaviorContextMagic, EquipItem>(EquipItemFunc(&CombatBehaviorEquipContext::FUN_14088d8b0))).FUN_1410c94c0(
            CreateValueNode<CombatBehaviorChildSelector<ValueChildSelector>, unsigned int, CastingTypeValue>("Casting Type Selector", CastingTypeFunc(&CombatBehaviorContextMagic::FUN_14115f210), CreateObject<CombatBehaviorChildSelector<ValueChildSelector> >()).FUN_1410c94c0(
                CreateValueNode<CombatBehaviorRepeat, unsigned int, MagicSystem::CastingType>("Cast Immediate Repeat", MagicSystem::kFireAndForget, CreateObject<CombatBehaviorRepeat>()).FUN_1410c94c0(
                    TreeBuilder("Cast Immediate Spell Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector> >()).FUN_1410c94c0(
                        CreateRandom<CombatBehaviorPrepareDualCast, MagicChance>("Prepare Dual Cast Immediate", ChanceTest(&CombatBehaviorContextMagic::FUN_14115f5c0), true, CreateObject<CombatBehaviorPrepareDualCast>()).FUN_1410c94c0(
                            TreeBuilder("Dual Cast Immediate Spell", CreateHeld1<CombatBehaviorCastImmediateSpell, bool>(true)))
                        .FUN_1410c9430(
                            CreateRandom<CombatBehaviorCastImmediateSpell, MagicChance>("Cast Immediate Spell", ChanceTest(&CombatBehaviorContextMagic::FUN_14115f580), true, CreateObject<CombatBehaviorCastImmediateSpell>()))
                        .FUN_1410c9430(
                            TreeBuilder("Cast Immediate Spell Idle", CreateHeld1<CombatBehaviorIdle, float>(0.25f)))))
                .FUN_1410c9430(
                    CreateValueNode<CombatBehaviorRepeat, unsigned int, MagicSystem::CastingType>("Cast Concentration Repeat", MagicSystem::kConcentration, CreateObject<CombatBehaviorRepeat>()).FUN_1410c94c0(
                        TreeBuilder("Cast Concentration Spell Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector> >()).FUN_1410c94c0(
                            CreateRandom<CombatBehaviorPrepareDualCast, MagicChance>("Prepare Dual Cast Concentration", ChanceTest(&CombatBehaviorContextMagic::FUN_14115f5c0), true, CreateObject<CombatBehaviorPrepareDualCast>()).FUN_1410c94c0(
                                TreeBuilder("Dual Cast Concentration Spell", CreateHeld1<CombatBehaviorCastConcentrationSpell, bool>(true)))
                            .FUN_1410c9430(
                                CreateRandom<CombatBehaviorCastConcentrationSpell, MagicChance>("Cast Concentration Spell", ChanceTest(&CombatBehaviorContextMagic::FUN_14115f580), true, CreateObject<CombatBehaviorCastConcentrationSpell>()))
                            .FUN_1410c9430(
                                TreeBuilder("Cast Concentration Spell Idle", CreateHeld1<CombatBehaviorIdle, float>(0.25f))))))))
        .FUN_1410c94f0());
}
}   // namespace f4m_141160470
