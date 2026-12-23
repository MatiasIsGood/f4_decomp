// src/f4staging/f4blk_140a10000_b_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include <memory>
#include <new>
#include <intrin.h>

// @f4 0x140a1be10
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140a1be10 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESObjectREFR;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  typedef T value_type;
  class iterator {
  public:
    iterator(T *apItem) : pItem(apItem) {}
    ~iterator() {}
    T &operator*() const { return *pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
    bool operator!=(const iterator &arOther) const { return pItem != arOther.pItem; }
    T *pItem;
  };

  explicit BSTArray(uint32_t auiReserve) {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserve, sizeof(T));
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
  }

  T *GetData() { return static_cast<T *>(this->data); }
  __forceinline iterator begin() {
return iterator(!size ? 0 : GetData());
  }
  __forceinline iterator end() {
return iterator(!size ? 0 : GetData() + size);
  }
  T &back() { return GetData()[size - 1]; }
  void pop_back() { --size; }
  uint32_t AddSlot() {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    return AddUninitialized(functor, this->QAllocSize(), sizeof(T));
  }
  __forceinline void Add(const T &arItem) {
    uint32_t uiIndex = AddSlot();
    if (uiIndex != 0xffffffff)
      new (GetData() + uiIndex) T(arItem);
  }
  __forceinline void push_back(const T &arItem) {
    uint32_t uiIndex = AddSlot();
    new (GetData() + uiIndex) T(arItem);
  }
  __forceinline iterator erase(iterator aWhere) {
    uint32_t uiIndex = static_cast<uint32_t>(aWhere.pItem - GetData());
    uint32_t uiRemaining = size - uiIndex - 1;
    uint32_t uiMoved = uiRemaining < 1 ? uiRemaining : 1;
    MoveItems(GetData(), uiIndex, size - uiMoved, uiMoved, sizeof(T));
    --size;
    if (!size)
      return iterator(0);
    return iterator(GetData() + uiIndex);
  }
  // Name not in the PDB facts for this function: the listing shows a visit loop with a stop result compared to 1
  // and an erase when the visitor asks for removal; the conditional-temporary flag needs the end() temporary here.
  template <class Functor> __forceinline void ForEachRemovable(Functor &arFunctor) {
    iterator it = begin();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (it != end() && eResult == BSContainer::kContinue) {
      bool bRemove;
      eResult = arFunctor(*it, bRemove);
      if (bRemove)
        it = erase(it);
      else
        ++it;
    }
  }
};

class ScrapHeap;
struct BSTObjectArenaScrapAllocBase {
  BSTObjectArenaScrapAllocBase();
  ScrapHeap *pScrapHeap;
};
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {};
struct BSTObjectArenaHeapAlloc {};

// The arena destructor for the scrap instance has no map name; its kept copy is 0x140a1eb00.
extern void FUN_140a1eb00(void *apArena);

template <class T, class Alloc, int N> class BSTObjectArena : public Alloc {
public:
  struct Page {
    T Items[N];
    Page *pNext;
  };
  struct iterator {
    T *pItem;
    Page *pPage;
    iterator(T *apItem, Page *apPage) : pItem(apItem), pPage(apPage) {}
    T &operator*() const { return *pItem; }
    bool operator!=(const iterator &arOther) const { return pItem != arOther.pItem; }
    iterator &operator++() {
      if (++pItem >= pPage->Items + N) {
        pPage = pPage->pNext;
        if (pPage)
          pItem = pPage->Items;
      }
      return *this;
    }
  };

  BSTObjectArena() {
    pHead = 0;
    ppTail = &pHead;
    pCurr = 0;
    pAvail = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    Size = 0;
  }
  ~BSTObjectArena() { FUN_140a1eb00(this); }

  template <class DestAlloc, int DestN>
  void CopyTo(BSTObjectArena<T, DestAlloc, DestN> &arDestObjectArena) const;

  iterator end() const {
    T *pLimit = pCurrAddPos;
    if (pCurr && pLimit >= pCurr->Items + N && pCurr->pNext)
      pLimit = pCurr->pNext->Items;
    return iterator(pLimit, 0);
  }
  iterator begin() const {
    return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
  }

  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  // PDB: char *pCurrAddPos, *pCurrHeadPos. Typed T* here: the listing compares and steps them as item pointers.
  T *pCurrAddPos;
  T *pCurrHeadPos;
  unsigned int Size;
};

struct NiPoint2 {
  float x, y;
};

class HUDMarkerData {
public:
  // Enumerator names are guesses; the listing only shows values 1 and 2 selecting the quest pool.
  enum MarkerIconTypes { kMarkerIcon_None, kMarkerIcon_Quest, kMarkerIcon_QuestDoor };
  bool IsMatchFor(const HUDMarkerData &arRHS) const;
  // Helper name is ours: the listing tests (eMarkerIconType - 1) <= 1 at three sites.
  bool IsQuestMarker() const {
    return eMarkerIconType == kMarkerIcon_Quest || eMarkerIconType == kMarkerIcon_QuestDoor;
  }

  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMarkerTarget;
  NiPoint3 tMarkerLocation;
  NiPoint2 MovieCoords;
  float fHeading;
  float fDistanceToPlayerSqr;
  float fMarkerDisplayDistance;
  MarkerIconTypes eMarkerIconType;
  // PDB: enums RelativeMarkerHeight, MapMarkerSubCategories, MARKER_TYPE; not read here, kept as their 4-byte storage.
  unsigned int eRelativeMarkerHeight;
  unsigned int eMapMarkerSubCategories;
  unsigned int eMapMarkerType;
  bool bShowFloatingQuestMarker;
  bool bHostile;
};

namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *val, void *pobj);
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *mValue;
  unsigned __int64 DataAux;
  bool IsManaged() const { return ((Type >> 6) & 1) != 0; }
  ~Value() {
    if (IsManaged()) {
      pObjectInterface->ObjectRelease(this, mValue);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform

class BSFixedStringCS {
public:
  ~BSFixedStringCS();
  const void *pData;
};

// Scaleform's global heap (Memory::pGlobalHeap) has no map name; Free is its virtual slot 12.
class ScaleformHeap {
public:
  virtual void reserved0() = 0; virtual void reserved1() = 0; virtual void reserved2() = 0;
  virtual void reserved3() = 0; virtual void reserved4() = 0; virtual void reserved5() = 0;
  virtual void reserved6() = 0; virtual void reserved7() = 0; virtual void reserved8() = 0;
  virtual void reserved9() = 0; virtual void reserved10() = 0; virtual void reserved11() = 0;
  virtual void Free(void *) = 0;
};
extern ScaleformHeap *DAT_146577eb0;

// Member record of DisplayObjectInit (0x28 bytes: Scaleform string node reference, then a Value); names are ours,
// the layout is what the inlined destructor loop in the listing walks.
struct StringNodeRef {
  unsigned __int64 node;
  ~StringNodeRef() {
    void *object = reinterpret_cast<void *>(node & ~3ull);
    if (_InterlockedDecrement(reinterpret_cast<long *>(static_cast<char *>(object) + 8)) == 0)
      DAT_146577eb0->Free(object);
  }
};
struct DisplayObjectMember {
  StringNodeRef name;
  Scaleform::GFx::Value value;
};

class BSGFxObject : public Scaleform::GFx::Value {
public:
  char functionHandler[24];
};

class HUDCompassMarker;

class BSGFxDisplayObject : public BSGFxObject {
public:
  // Layout from the listing (0x110 bytes; strings at +0xe0 and +0xe8, member array at +0xf8, count at +0x100).
  struct DisplayObjectInit {
    __declspec(align(16)) char InitDisplayInfo[224];
    BSFixedStringCS symbolName, instanceName;
    int depth;
    DisplayObjectMember *data;
    size_t size, capacity;
    DisplayObjectInit(const char *);
    __forceinline ~DisplayObjectInit() {
      DisplayObjectMember *member = data + size - 1;
      for (size_t i = size; i; --i, --member)
        member->~DisplayObjectMember();
      if (data)
        DAT_146577eb0->Free(data);
    }
  };
  virtual ~BSGFxDisplayObject();
  template <class ArrayT, class InitT>
  typename ArrayT::value_type::element_type &AddChild(ArrayT &arArray, const InitT &arInit);

  BSGFxDisplayObject *pParentDisplayObject;
  unsigned __int64 InitialState;
};

struct ApplyColorUpdateEvent;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};

// Only the child list at +0x90 is used; its member name is ours (no PDB layout for this class in the folder).
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
  char ShaderFX[56];
  BSTArray<BSGFxShaderFXTarget *> ShaderFXObjects;
  unsigned colors[2];
};

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
  // Virtual slots 1 to 6 are not called here; slot 7 (vtable + 0x38) gates the whole update and returns bool.
  virtual void reserved1();
  virtual void reserved2();
  virtual void reserved3();
  virtual void reserved4();
  virtual void reserved5();
  virtual void reserved6();
  virtual bool IsVisible();
  // 72 bytes of HUDComponentBase state not touched here (PDB: HUDCompassBase members start at 248).
  char timerAndModes[56];
  float fFadePerSecond;
  char fadeState[12];
};

class HUDCompassMarkerBase : public BSGFxShaderFXTarget {
public:
  void UpdateCompassMarkerDisplay(float afCompassRadius, float afCompassDirection, float afCompassViewAngle);
  bool bShowHUDWarningColor;
};

class HUDCompassMarker : public HUDCompassMarkerBase {
public:
  void SetCompassMarkerData(const HUDMarkerData &arMarkerData);
  void SetCompassMarkerDataInvalid();
  HUDMarkerData CompassMarkerData;
};

class HUDCompassDirectionMarker;

struct CalculateCompassMarkersFunctor {
  BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48> HUDMarkerDataA;
  char CompassLocationIndices[24];
  unsigned int uiLocationUpdateIndex;
};

// Owner of the marker functor behind DAT_145a60a30: class name not known, only the two members used here.
struct HUDMarkerSource {
  char pad[0x1340];
  CalculateCompassMarkersFunctor CompassMarkers;
  BSSpinLock MarkerLock;
};
extern HUDMarkerSource *DAT_145a60a30;
// Compass view angle passed to UpdateCompassMarkerDisplay; the global has no map name.
extern float DAT_145a60a00;

typedef BSTArray<HUDCompassMarker *, BSScrapArrayAllocator> MarkerPool;

// Stand-in for the visitor the game passes to the pool walk (its body is inlined in the listing): it writes the
// match and the found flag through references, which keeps both in memory as the listing has them.
struct MatchMarkerFunctor {
  MatchMarkerFunctor(const HUDMarkerData &arData, HUDCompassMarker *&arpMatch, bool &arbMatched)
      : rData(arData), rpMatch(arpMatch), rbMatched(arbMatched) {}
  BSContainer::ForEachResult operator()(HUDCompassMarker *&arpMarker, bool &arbRemove) const {
    arbRemove = false;
    if (arpMarker->CompassMarkerData.IsMatchFor(rData)) {
      rpMatch = arpMarker;
      arbRemove = true;
      rbMatched = true;
    }
    return arbRemove ? BSContainer::kStop : BSContainer::kContinue;
  }
  const HUDMarkerData &rData;
  HUDCompassMarker *&rpMatch;
  bool &rbMatched;
};

class HUDCompassBase : public HUDComponentBase {
public:
  typedef BSTArray<std::unique_ptr<HUDCompassMarker> > MarkerArray;

private:
  void ProcessCompassMarkerFunctor();
  void UpdateCompassDirection();

public:

  BSGFxShaderFXTarget CompassBar_mc;
  BSGFxShaderFXTarget CompassBGHolder_mc;
  BSGFxShaderFXTarget QuestMask_mc;
  BSGFxShaderFXTarget QuestMarkerHolder_mc;
  MarkerArray QuestMarkersA;
  BSGFxShaderFXTarget OtherMask_mc;
  BSGFxShaderFXTarget OtherMarkerHolder_mc;
  MarkerArray OtherMarkersA;
  BSTArray<std::unique_ptr<HUDCompassDirectionMarker> > DirectionMarkersA;
  float fCompassRadius;
  float fCompassDirection;
};

// src: PC_PDB_2019 0x140a1be10
void HUDCompassBase::ProcessCompassMarkerFunctor() {
  if (!IsVisible())
    return;
  BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48> markerDataA;
  {
    HUDMarkerSource *pSource = DAT_145a60a30;
    BSAutoLock<BSSpinLock> lock(pSource->MarkerLock);
    pSource->CompassMarkers.HUDMarkerDataA.CopyTo(markerDataA);
  }
  UpdateCompassDirection();

  unsigned int uiQuestCount = 0;
  unsigned int uiOtherCount = 0;
  for (auto it = markerDataA.begin(), itEnd = markerDataA.end(); it != itEnd; ++it) {
    if ((*it).IsQuestMarker())
      ++uiQuestCount;
    else
      ++uiOtherCount;
  }
  while (QuestMarkersA.size < uiQuestCount)
    ShaderFXObjects.Add(&QuestMarkerHolder_mc.AddChild(QuestMarkersA, DisplayObjectInit("CompassMarkerWidget")));
  while (OtherMarkersA.size < uiOtherCount)
    ShaderFXObjects.Add(&OtherMarkerHolder_mc.AddChild(OtherMarkersA, DisplayObjectInit("CompassMarkerWidget")));

  MarkerPool questMarkerPoolA(QuestMarkersA.size);
  for (std::unique_ptr<HUDCompassMarker> &rspMarker : QuestMarkersA)
    questMarkerPoolA.push_back(rspMarker.get());
  MarkerPool otherMarkerPoolA(OtherMarkersA.size);
  for (std::unique_ptr<HUDCompassMarker> &rspMarker : OtherMarkersA)
    otherMarkerPoolA.push_back(rspMarker.get());

  BSTArray<HUDMarkerData *, BSScrapArrayAllocator> unmatchedMarkerDataA(markerDataA.Size);
  for (auto it = markerDataA.begin(), itEnd = markerDataA.end(); it != itEnd; ++it) {
    HUDMarkerData &rData = *it;
    HUDCompassMarker *pMatch = 0;
    MarkerPool &rPool = rData.IsQuestMarker() ? questMarkerPoolA : otherMarkerPoolA;
    bool bMatched = false;
    MatchMarkerFunctor matchFunctor(rData, pMatch, bMatched);
    rPool.ForEachRemovable(matchFunctor);
    if (bMatched)
      pMatch->SetCompassMarkerData(rData);
    else
      unmatchedMarkerDataA.Add(&rData);
  }
  for (HUDMarkerData *pData : unmatchedMarkerDataA) {
    MarkerPool &rPool = pData->IsQuestMarker() ? questMarkerPoolA : otherMarkerPoolA;
    rPool.back()->SetCompassMarkerData(*pData);
    rPool.pop_back();
  }
  for (HUDCompassMarker *pMarker : questMarkerPoolA)
    pMarker->SetCompassMarkerDataInvalid();
  for (HUDCompassMarker *pMarker : otherMarkerPoolA)
    pMarker->SetCompassMarkerDataInvalid();
  for (std::unique_ptr<HUDCompassMarker> &rspMarker : QuestMarkersA)
    rspMarker->UpdateCompassMarkerDisplay(fCompassRadius, fCompassDirection, DAT_145a60a00);
  for (std::unique_ptr<HUDCompassMarker> &rspMarker : OtherMarkersA)
    rspMarker->UpdateCompassMarkerDisplay(fCompassRadius, fCompassDirection, DAT_145a60a00);
}
}   // namespace f4m_140a1be10
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
