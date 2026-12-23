// src/f4staging/f4blk_1408a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include "AITimer.h"
#include "BSSpinLock.h"
#include "TESForm.h"

// @f4 0x1408a1020
namespace f4m_1408a1020 {
extern const void* const DAT_142c4a948[];
extern "C" uint32_t FUN_141b10d80(void* arrayBase, void* functor, uint32_t capacity, uint32_t elementSize);

class CombatObject
{
public:
    char pad00[8];
    volatile long uiRefCount;
};

class CombatController
{
public:
    char pad00[0x128];
    void* data;
    uint32_t capacity;
    char pad134[4];
    char base[8];

    void AddCombatObject(CombatObject* apObject);
};

// src: PC_PDB_2019 0x1408a1020
void CombatController::AddCombatObject(CombatObject* apObject)
{
    char* array = reinterpret_cast<char*>(this) + 0x128;
    CombatObject* object = apObject;
    void* functor[2];
    functor[0] = const_cast<void*>(static_cast<const void*>(DAT_142c4a948));
    functor[1] = array;
    uint32_t index = FUN_141b10d80(array + 0x10, functor, *reinterpret_cast<uint32_t*>(array + 8), 8);
    if (index == 0xFFFFFFFF)
        return;
    CombatObject** slot = reinterpret_cast<CombatObject**>(*reinterpret_cast<char**>(array) + static_cast<uint64_t>(index) * 8);
    if (!slot)
        return;
    *slot = object;
    if (!object)
        return;
    _InterlockedIncrement(&object->uiRefCount);
}
}   // namespace f4m_1408a1020

// @f4 0x1408a1090
namespace f4m_1408a1090 {
struct EntryArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[0x128];
    EntryArray entries;
};

void FUN_1408a9cf0(EntryArray* list, uint32_t index, int flag);

void FUN_1408a1090(Object* object, void* value)
{
    EntryArray* list = &object->entries;
    uint32_t index = 0;
    uint32_t count = list->count;
    uint32_t found = -1;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            void** entry = list->entries;
            if (entry[index] == value)
                found = index;
            ++index;
        } while (index < count);
        if (found != -1)
            FUN_1408a9cf0(list, found, 1);
    }
}
}   // namespace f4m_1408a1090

// @f4 0x1408a10f0
namespace f4m_1408a10f0 {
// src: reasoned name. The helper asked (virtual slot 7).
class AskedHelperSlot7 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual bool Ask();  // 07 (reasoned name)
};

// src: reasoned name. An object with an optional helper at +0xf8.
struct HelperAtf8_7 {
    char unk00[0xf8];
    AskedHelperSlot7* helper;  // f8
};

// src: reasoned name (one instance of a test template). True when there is no helper or the helper says yes.
bool FUN_1408a10f0(HelperAtf8_7* object)
{
    AskedHelperSlot7* helper = object->helper;
    if (helper && !helper->Ask()) {
        return false;
    }
    return true;
}
}   // namespace f4m_1408a10f0

// @f4 0x1408a1120
namespace f4m_1408a1120 {
// src: reasoned name. The helper asked (virtual slot 6).
class AskedHelperSlot6 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual bool Ask();  // 06 (reasoned name)
};

// src: reasoned name. An object with an optional helper at +0xf8.
struct HelperAtf8_6 {
    char unk00[0xf8];
    AskedHelperSlot6* helper;  // f8
};

// src: reasoned name (one instance of a test template). True when there is no helper or the helper says yes.
bool FUN_1408a1120(HelperAtf8_6* object)
{
    AskedHelperSlot6* helper = object->helper;
    if (helper && !helper->Ask()) {
        return false;
    }
    return true;
}
}   // namespace f4m_1408a1120

// @f4 0x1408a1150
namespace f4m_1408a1150 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BSPathingNode : BSPathingLocation, 0x48; only the location is read here)
class BSPathingNode : public BSPathingLocation
{
public:
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;   // 0x00 (volatile-qualified in the PDB; left out as in the shared headers)
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    unsigned __int64 VirtualPathingNodes[16];   // 0x08 BSTSmallArray<BSVirtualPathingNode,2> (0x80 bytes), not read here
    int iFirstLoadedVirtualNodeIndex;   // 0x88
    int iLastLoadedVirtualNodeIndex;    // 0x8c
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;   // 0x90
    float fGoalRadius;                  // 0xa8
    bool bIncompletePath;               // 0xac
    bool bRequestGoalUnused;            // 0xad
};

class BGSSaveGameBuffer;

class CombatArea : public NiRefObject
{
public:
    virtual void unk02() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* aBuffer) const;
    virtual void unk04() = 0;
    // the compiler places same-name virtual overloads in reverse declaration order
    virtual bool CheckLocation(const NiPoint3& aLocation, float aRadius) const = 0;
    virtual void unk06() const = 0;
    virtual bool CheckLocation(const BSPathingLocation& aLocation, float aRadius) const = 0;
};

// The combat event source base (0x40 bytes; its event map and lock are not read here).
class CombatEventSource
{
public:
    void* unk00;                        // 0x00
    void* unk08;                        // 0x08
    void* unk10;                        // 0x10
    void* unk18;                        // 0x18
    void* unk20;                        // 0x20
    void* unk28;                        // 0x28
    unsigned int unk30;                 // 0x30
    unsigned int unk34;                 // 0x34
    unsigned int uiRegisteredEvents;    // 0x38
    unsigned int uiModifiedCount;       // 0x3c
};

class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;
class CombatAimController;
class CombatViewController;
enum COMBAT_STANCE : int;

// src: PC_PDB_2019 (CombatController, fields up to the active combat area)
class CombatController : public CombatEventSource
{
public:
    bool CheckMovement(const BSPathingSolution& arPath) const;

    CombatGroup* pCombatGroup;                                    // 0x40
    CombatState* pCombatState;                                    // 0x48
    CombatInventory* pCombatInventory;                            // 0x50
    CombatBlackboard* pCombatBlackboard;                          // 0x58
    CombatBehaviorController* pBehaviorController;                // 0x60
    unsigned int hAttacker;                                       // 0x68 BSPointerHandle<Actor>
    unsigned int hTarget;                                         // 0x6c BSPointerHandle<Actor>
    unsigned int hLastTarget;                                     // 0x70 BSPointerHandle<Actor>
    COMBAT_STANCE eCurrentStance;                                 // 0x74
    COMBAT_STANCE eDesiredStance;                                 // 0x78
    TESCombatStyle* pCurrentCombatStyle;                          // 0x80
    AITimer UpdateTimer;                                          // 0x88
    float fLowMovementDelta;                                      // 0x90
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;     // 0x98
    CombatAimController* pActiveAimController;                    // 0xb0
    CombatAimController* pCurrentAimController;                   // 0xb8
    BSTArray<CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;   // 0xc0
    CombatViewController* pActiveViewController;                  // 0xd8
    BSTArray<CombatArea*, BSTArrayHeapAllocator> CombatAreaArray; // 0xe0 BSTArray<NiPointer<CombatArea>>, not read here
    CombatArea* pActiveCombatArea;                                // 0xf8
};

// src: reasoned name (the path check's lambda, capturing this: stops at the first node outside the active combat area)
struct CheckMovementLambda
{
    explicit CheckMovementLambda(const CombatController* apThis) : pThis(apThis) {}

    const CombatController* pThis;   // 0x00

    BSContainer::ForEachResult operator()(const BSPathingNode& arNode) const
    {
        return pThis->pActiveCombatArea->CheckLocation(arNode, 0.0f) ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// src: PC_PDB_2019 0x1408a1150
bool CombatController::CheckMovement(const BSPathingSolution& arPath) const
{
    return pActiveCombatArea ? arPath.CurrentPathingNodes.ForEach(CheckMovementLambda(this)) == BSContainer::kContinue : true;
}
}   // namespace f4m_1408a1150

// @f4 0x1408a1930
namespace f4m_1408a1930 {
// src: modding community (form layout and reference-counted object hierarchy)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESFile;
class TESForm {
public:
    virtual ~TESForm();
private:

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectCELL;
class TESWorldSpace;

class BGSWorldLocation {
    NiPoint3 position;
    TESObjectCELL* cell;
    TESWorldSpace* worldSpace;
};

// src: PC_PDB_2019 0x14040bcb0
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 0x140023870
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    Handle handle;

    bool HasValue() const { return handle.value != 0; }
};

template <class T>
class NiPointer {
public:
    void Clear() { ptr = 0; }
    T* get() const { return ptr; }

private:
    T* ptr;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

extern const BSPointerHandle<Actor> DAT_1438cce04;

// src: PC_PDB_2019 0x140896060
template <class T>
class CombatHandlePtrProxy {
public:
    struct Lookup {
        Lookup(T* cached, const BSPointerHandle<T>& selected) : cachedTarget(cached), handle(selected) {}
        T* cachedTarget;
        BSPointerHandle<T> handle;
    };

    T* Resolve(const Lookup& lookup)
    {
        T* owned = 0;
        resolved.Clear();
        T* object = lookup.cachedTarget;
        if (lookup.handle.HasValue()) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(lookup.handle, resolved);
            owned = resolved.get();
            object = owned;
        }
        target = object;
        return owned;
    }

    T* operator->() const { return target; }

private:
    NiPointer<T> resolved;
    T* target;
};

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingLocation;

// src: PC_PDB_2019 0x140ffb3d0 and 0x140ffb630 (area virtual methods)
class CombatArea {
public:
    virtual ~CombatArea();
    virtual void DeleteThis();
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer*) const;
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual void Update();
    virtual bool CheckLocation(const BGSWorldLocation&, float) const;
};

// src: PC_PDB_2019 0x14108e9c0
class CombatState {
public:
    void ModifyUnreachableTargetDistance(Actor*, const BGSWorldLocation&, float, bool);
};

class CombatGroup;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;
class CombatAimController;
class CombatViewController;
class CombatTargetSelector;
class CombatObject;
class CombatBehaviorTree;
class BSFixedString;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// src: modding community (scatter table storage)
template <class K, class V>
class BSTHashMap {
    struct Entry;
    void* allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;
    Entry* entries;
    size_t allocationSize;
};

// src: reasoned name (event delegate table and dispatch state)
class CombatDelegateBase;
class CombatEventSource {
    BSTHashMap<unsigned, CombatDelegateBase*> delegates;
    BSSpinLock delegateLock;
    unsigned dispatchDepth;
    unsigned pendingChanges;
};

struct AITimer {
    float startTime;
    float duration;
};

enum COMBAT_STANCE : uint32_t;

// src: PC_PDB_2019 0x1408a1930
class CombatController : public CombatEventSource {
public:
    bool CheckTargetReachable(float afRadius) const;

private:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// src: PC_PDB_2019 0x1408a1930
bool CombatController::CheckTargetReachable(float afRadius) const
{
    bool reachable = true;
    BSPointerHandle<Actor> targetHandle = hTarget;
    Actor* cachedTarget = spCachedTarget.get();
    CombatHandlePtrProxy<Actor>::Lookup targetSource(cachedTarget, cachedTarget ? DAT_1438cce04 : targetHandle);
    CombatHandlePtrProxy<Actor> sptarget;
    Actor* ownedTarget = sptarget.Resolve(targetSource);
    BGSWorldLocation targetWorldLoc = sptarget->GetWorldLocation();
    if (pActiveCombatArea && !pActiveCombatArea->CheckLocation(targetWorldLoc, afRadius)) {
        pCombatState->ModifyUnreachableTargetDistance(0, targetWorldLoc, afRadius, true);
        reachable = false;
    }
    if (ownedTarget)
        ownedTarget->DecRefCount();
    return reachable;
}
}   // namespace f4m_1408a1930

// @f4 0x1408a1b60
namespace f4m_1408a1b60 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
    unsigned char GetMobilityCrippled() const;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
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
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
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
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatBlackboard {
public:
    char boardState[0x48];
    unsigned uiFlags;
};
class CombatState {
public:
    char stateData[0x6d];
    bool bFleeing;
};
class CombatPathController {};
class CombatTunnelPathController : public CombatPathController {
public:
    char pathState[0x48];
    CombatTunnelPathController(Actor*);
};
class CombatPath {
public:
    void AddPathController(CombatPathController*);
};
class CombatController {
public:
    char controllerState[0x48];
    CombatState *pCombatState;
    void *pCombatInventory;
    CombatBlackboard *pCombatBlackboard;
    void *pBehaviorController;
    ActorHandle hAttacker;
    char cacheState[0x178-0x6c];
    Actor *spCachedAttacker;
    __forceinline Actor *GetAttacker() const {
        return ActorRef(ActorSource(spCachedAttacker, ActorHandle(hAttacker))).actor;
    }
    bool SetupPath(CombatPath *apPath) const throw();
};
extern unsigned DAT_145a5ccb0;
extern bool FUN_1403f4d70(TESObjectREFR const*);

// src: PC_PDB_2019 0x1408a1b60
bool CombatController::SetupPath(CombatPath *apPath) const throw() {
    if ((pCombatBlackboard->uiFlags & DAT_145a5ccb0) > 0 && !pCombatState->bFleeing &&
        !GetAttacker()->GetMobilityCrippled() && FUN_1403f4d70(GetAttacker())) {
        apPath->AddPathController(new CombatTunnelPathController(GetAttacker()));
    }
    return true;
}
}   // namespace f4m_1408a1b60
