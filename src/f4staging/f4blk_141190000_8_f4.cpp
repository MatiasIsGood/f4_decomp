// src/f4staging/f4blk_141190000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x141198420
namespace f4m_141198420 {
// src: PC_PDB_2019 (class name)
class BGSLoadGameBuffer
{
};

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* newObject)
    {
        T* oldObject = object;
        if (oldObject != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (oldObject) {
                oldObject->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019 (class name)
class CombatObjectSaveLoadManager;

// src: PC_PDB_2019 (class name)
class BGSSaveGameBuffer;

// src: PC_PDB_2019 (class name)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    // src: PC_PDB_2019 0x14108b190
    static T* Load(LoadBuffer* buffer);
};

// src: PC_PDB_2019 (class name)
class AITimer
{
public:
    // src: PC_PDB_2019 0x140e8f110
    void LoadGame(BGSLoadGameBuffer* buffer);

    float startTime;
    float endTime;
};

// src: PC_PDB_2019 (class name)
class CombatSearchLocation
{
public:
    // src: PC_PDB_2019 0x141024d30
    void LoadGame(BGSLoadGameBuffer* buffer);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// src: PC_PDB_2019 (class name)
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
};

// Reads pathing data out of a save game buffer.  src: PC_PDB_2019 (class name)
class PathingStreamLoadGame : public BSPathingStreamRead
{
public:
    // src: PC_PDB_2019 0x140f3fa20
    PathingStreamLoadGame(BGSLoadGameBuffer* buffer);
    // src: PC_PDB_2019 0x140f3fa40
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* buffer;
};

// src: PC_PDB_2019 (class name)
class BSPathingLocation
{
public:
    // src: PC_PDB_2019 0x14248b130
    void Read(BSPathingStreamRead& stream);
};

// src: PC_PDB_2019 (class name)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectLoader;

// src: PC_PDB_2019 (class name)
class CombatBehaviorSearchLocation
{
public:
    void LoadGame(BGSLoadFormBuffer* buffer);

    NiPointer<CombatObject> object00;
    NiPointer<CombatObject> object08;
    NiPointer<CombatObject> object10;
    NiPointer<CombatObject> object18;
    NiPointer<CombatObject> object20;
    AITimer timer;
    CombatSearchLocation searchLocation;
    BSPathingLocation pathingLocation;
};

// Restores the referenced combat objects, the timer, the search location and the pathing location.
// src: PC_PDB_2019 0x141198420
void CombatBehaviorSearchLocation::LoadGame(BGSLoadFormBuffer* buffer)
{
    object00 = CombatObjectLoader::Load(buffer);
    object08 = CombatObjectLoader::Load(buffer);
    object10 = CombatObjectLoader::Load(buffer);
    object18 = CombatObjectLoader::Load(buffer);
    object20 = CombatObjectLoader::Load(buffer);
    searchLocation.LoadGame(buffer);
    timer.LoadGame(buffer);
    PathingStreamLoadGame stream(buffer);
    pathingLocation.Read(stream);
}
}   // namespace f4m_141198420

// @f4 0x141198620
namespace f4m_141198620 {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    unsigned int uiRefCount;  // +08 (name is a guess)
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    unsigned char GetTraversalFlags() const;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) {}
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
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real local element buffer of BSTSmallArray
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
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred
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
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;


extern SettingT<GameSettingCollection> fCombatSearchCenterRadius;

class BGSWorldLocation
{
public:
    NiPoint3 Point;   // +0x00
    TESForm* pSpace;  // +0x10
};

template <class T>
class BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount<T> >
class BSTSmartPointer
{
public:
    T* pPtr;
};


class CombatTarget;
class CombatMember;
class CombatGroupDetectionListener;
class CombatCluster;
class CombatBlackboard;
class BSPathingLOSGridMap;
class CombatSearchLocation;
class CombatSearchDoor;

// A point in time on the AI clock (member name is a guess).
class AITimeStamp
{
public:
    float fTime;
};

// Members after SearchCenter are not used here.
class CombatGroup
{
public:
    unsigned int uiGroupID;                                  // +0x00
    unsigned int uiGroupNum;                                 // +0x04
    BSTArray<CombatTarget> TargetArray;                      // +0x08
    BSTArray<CombatMember> MemberArray;                      // +0x20
    NiPointer<CombatGroupDetectionListener> spDetectionListener;  // +0x38
    BSTArray<NiPointer<CombatCluster> > ClusterArray;        // +0x40
    AITimer CombatStrengthTimer;                             // +0x58
    AITimer UpdateTimer;                                     // +0x60
    AITimer CombatMusicUpdateTimer;                          // +0x68
    AITimer StealthPointUpdateTimer;                         // +0x70
    CombatBlackboard* pCombatBlackboard;                     // +0x78
    float fMemberTotalHealth;                                // +0x80
    float fMemberWeightedDPS;                                // +0x84
    float fMemberCombatStrength;                             // +0x88
    float fTargetTotalHealth;                                // +0x8C
    float fTargetWeightedDPS;                                // +0x90
    float fTargetCombatStrength;                             // +0x94
    unsigned int uiSearchCount;                              // +0x98
    BSTSmartPointer<BSPathingLOSGridMap> spPathingLOSGridMap;  // +0xA0
    AITimer SearchUpdateTimer;                               // +0xA8
    AITimer SearchAreaUpdateTimer;                           // +0xB0
    AITimeStamp fSearchStartedTimeStamp;                     // +0xB8
    BSPointerHandle<Actor> hSearchingMember;                 // +0xBC
    BGSWorldLocation SearchCenter;                           // +0xC0
    float fSearchRadius;                                     // +0xD8
};

class BSNavmeshInfo;
class BSNavmesh;
class BSPathingCell;

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavmesh, unsigned short ausTriangle,
                            const NiPoint3& arTrianglePoint) = 0;  // parameter names are guesses
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(unsigned char acTraversalFlags, float afUnknown08, float afUnknown0C);
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavmesh, unsigned short ausTriangle,
                            const NiPoint3& arTrianglePoint);

    float fUnknown08;              // +0x08 meaning unknown
    float fUnknown0C;              // +0x0C meaning unknown
    unsigned char cTraversalFlags; // +0x10 name is a guess
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);

    NiPoint3 Location;                                       // +0x00
    const BSNavmeshInfo* pNavMesh;                           // +0x10
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;        // +0x18
    BSTSmartPointer<BSPathingCell> spCell;                   // +0x20
    unsigned short usTriangle;                               // +0x28
    unsigned char uiFlags;                                   // +0x2A
    unsigned char uiClientData;                              // +0x2B
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const BGSWorldLocation& arLocation);
};

extern Pathing* DAT_1458cd038;  // Pathing::pinstanceS

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);  // parameter names are guesses
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int UnknownVirtual10() const = 0;  // placeholder: not used here
};

class CombatObject : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer) = 0;
};

class CombatPath : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
};

class CombatPathUtilities
{
public:
    // parameter names are guesses
    static CombatPath* CreatePath(Actor* apActor, const BGSWorldLocation& arLocation, float afRadius, CombatFlagsT<__int64> aParameters);
};

void FUN_140863fb0(NiPointer<CombatPath>* apThis, CombatPath* apPath);  // NiPointer<CombatPath>::operator=
bool FUN_1408a1120(CombatController* apController, const BGSWorldLocation& arLocation, float afUnknown);  // CombatController::CheckMovement
int FUN_14119a0c0();  // `anonymous namespace'::CalculateSearchMovementSpeed

class CombatBehaviorAction
{
};

class CombatBehaviorSearchAction : public CombatBehaviorAction
{
};

class CombatBehaviorSearchCenter : public CombatBehaviorSearchAction
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;  // +0x00
};

// src: PC_PDB_2019 0x141198620
void CombatBehaviorSearchCenter::Enter()
{
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    BGSWorldLocation searchCenter;
    {
        CombatGroup* pGroup = DAT_146a8c8f0->pController->pCombatController->pCombatGroup;
        searchCenter.Point.x = pGroup->SearchCenter.Point.x;
        searchCenter.Point.y = pGroup->SearchCenter.Point.y;
        searchCenter.Point.z = pGroup->SearchCenter.Point.z;
        searchCenter.pSpace = pGroup->SearchCenter.pSpace;
    }
    if (searchCenter.pSpace)
    {
        float fRadius = fCombatSearchCenterRadius.uValue.f;
        if (CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, searchCenter.Point) > fRadius * fRadius)
        {
            BSPathingLocation searchCenterPathingLocation(DAT_1458cd038->MakePathingLocation(searchCenter));
            FindTriangleForLocationTraversableFilter filter(spattacker.pPointer->GetTraversalFlags(), 0.0f, 64.0f);
            if (searchCenterPathingLocation.ResolveToClosestNavmeshAndTriangle(filter))
            {
                searchCenter.Point.x = searchCenterPathingLocation.Location.x;
                searchCenter.Point.y = searchCenterPathingLocation.Location.y;
                searchCenter.Point.z = searchCenterPathingLocation.Location.z;
                if (FUN_1408a1120(DAT_146a8c8f0->pController->pCombatController, searchCenter, 0.0f))
                {
                    FUN_140863fb0(&spPath, CombatPathUtilities::CreatePath(spattacker.pPointer, searchCenter,
                                                                          fCombatSearchCenterRadius.uValue.f,
                                                                          FUN_14119a0c0() | 0x1800));
                    spPath->Start();
                }
            }
        }
    }
    if (!spPath)
    {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
}
}   // namespace f4m_141198620

// @f4 0x141198ce0
namespace f4m_141198ce0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class BGSWorldLocation {
public:
  NiPoint3 Point;
  void *pSpace;
};
class Actor;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSWorldLocation GetWorldLocation() const;
  char referenceState[160];
  NiPoint3 location;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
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
  BSPointerHandle() { value = 0; }
  explicit BSPointerHandle(unsigned v) { value = v; }

  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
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

class Actor : public TESObjectREFR {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
extern const ActorHandle DAT_1438cce04;
extern float DAT_145ac7a08;
class CombatGroup;
class CombatArea;
struct CombatState {
  char state[0x22];
  bool bTargetKnown;
};
struct CombatInventory {
  char equipment[0x1b0];
  float fRange, fMinRange;
};
struct CombatController {
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pInventory;
  char movementData[0x10];
  ActorHandle hAttacker, hTarget;
  char areaData[0x88];
  CombatArea *spCombatArea;
  char actorData[0x78];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
inline CombatController *CurrentController() {
  return DAT_146a8c8f0->pController->pCombatController;
}
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h)
      : direct(a), handle(a ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &src) {
    if (src.handle.value) {
      ActorHandleManager::GetSmartPointer(src.handle, held);
      actor = held.ptr;
    } else
      actor = src.direct;
  }
};
class CombatObject {
public:
  virtual ~CombatObject();
  virtual void DeleteThis();
  long refs;
};
template <class T> struct CombatPointer {
  T *ptr;
  static void release(T *p) {
    if (p && !_InterlockedDecrement(&p->refs))
      p->DeleteThis();
  }
  void clear() {
    T *old = ptr;
    ptr = 0;
    release(old);
  }
  void reset() {
    if (ptr)
      clear();
  }
};
class BSPathingLocation {
public:
  NiPoint3 Point;
  void *world;
  void *cell;
  void *navmesh;
  unsigned short triangle;
  unsigned char type, flags;
  BSPathingLocation();
  ~BSPathingLocation();
  bool ResolveNavMeshInfo();
};
struct AITimer {
  float fStartTime, fTargetTime;
};
class CombatPath : public CombatObject {
public:
  virtual void Initialize();
  virtual void Clear();
  virtual void Reset();
  virtual void Update();
  virtual void End();
  virtual void StartPath();
  virtual void Pause();
  virtual bool GetDestination(BSPathingLocation &) const;
  unsigned hActor, eState, eLastState, eSpeed;
  AITimer RetryTimer, WaitTimer;
  bool Active() const { return eState >= 1 && eState <= 4; }
  bool Failed() const { return eState == 6; }
  void Stop();
};

extern void FUN_14102df80(CombatGroup *, TESObjectREFR *);
extern void FUN_14102df60(CombatGroup *, TESObjectREFR *);
extern int FUN_140d73dd0(Actor const *);
extern void FUN_140d96ff0(Actor *);
class CombatBehaviorSearchInvestigateDoor {
public:
  CombatPointer<CombatPath> spPath;
  RefHandle hSearchDoor;
  AITimer FadeTimer;
  void Update();
};
// src: PC_PDB_2019 0x141198ce0
void CombatBehaviorSearchInvestigateDoor::Update() {
  if (spPath.ptr) {
    spPath.ptr->Update();
    if (spPath.ptr->Failed()) {
      NiPointer<TESObjectREFR> spsearchDoor;
      RefManager::GetSmartPointer(hSearchDoor, spsearchDoor);
      if (spsearchDoor.ptr)
        FUN_14102df80(CurrentController()->pCombatGroup, spsearchDoor.ptr);
      CombatBehaviorThread *thread = DAT_146a8c8f0;
      thread->SetFailed(true);
      thread->Ascend();
    } else if (!spPath.ptr->Active()) {
      spPath.reset();
    }
  } else {
    NiPointer<TESObjectREFR> spsearchDoor;
    RefManager::GetSmartPointer(hSearchDoor, spsearchDoor);
    if (spsearchDoor.ptr) {
      FUN_14102df60(CurrentController()->pCombatGroup, spsearchDoor.ptr);
      CombatController *controller = CurrentController();
      ActorRef spattacker(
          ActorSource(controller->spCachedAttacker, controller->hAttacker));
      if (!FUN_140d73dd0(spattacker.actor)) {
        FUN_140d96ff0(spattacker.actor);
        FadeTimer.fStartTime = DAT_145ac7a08;
        FadeTimer.fTargetTime = 3.0f;
      }
      hSearchDoor.value = DAT_1438cce04.value;
    } else if (DAT_145ac7a08 - FadeTimer.fStartTime >= FadeTimer.fTargetTime)
      DAT_146a8c8f0->Ascend();
  }
}
}   // namespace f4m_141198ce0
