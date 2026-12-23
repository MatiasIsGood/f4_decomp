// src/f4staging/f4blk_1403b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1403b6160
namespace f4m_1403b6160 {
// NiTFlags<unsigned __int64,NiAVObject>  // src: PDB 1.10.155
union NiFlags
{
    unsigned int Flags;
    unsigned __int64 Flags64;
};

// BSFadeNode (partial)  // src: PDB 1.10.155
struct NiAVObject
{
    virtual void Reserved0() {}
    virtual void Reserved1() {}
    virtual void Reserved2() {}
    virtual void Reserved3() {}
    virtual void Reserved4() {}
    virtual void Reserved5() {}
    virtual NiAVObject* IsFadeNode() { return nullptr; }

    char pad[0x100];                 // 0x08 .. 0x107
    NiFlags m_uFlags;                // 0x108  // src: PDB 1.10.155
    char padFlags[0x90];             // 0x110 .. 0x19F
    float fCurrentFade;              // 0x1a0  // src: PDB 1.10.155
    float fCurrentDecalFade;         // 0x1a4  // src: PDB 1.10.155
    char padFade[0xC];               // 0x1a8 .. 0x1b3
    float fPreviousMaxA;             // 0x1b4  // src: PDB 1.10.155
};

// BSHandleRefObject  // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject() {}
    virtual void DeleteThis() {}
    unsigned int m_uiRefCount;       // 0x08

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// TESObjectREFR (partial)  // src: PDB 1.10.155
struct TESObjectREFR
{
    virtual void Reserved0() {}
    virtual void Reserved1() {}
    virtual void Reserved2() {}
    virtual void Reserved3() {}
    virtual void Reserved4() {}
    virtual void Reserved5() {}
    virtual NiAVObject* Get3D() { return nullptr; }

    char pad[0x18];                         // 0x08 .. 0x1f
    BSHandleRefObject handleRefObject;      // 0x20  // src: PDB 1.10.155
    char padFlags[0xD8];                    // 0x30 .. 0x107
    NiFlags m_uFlags;                       // 0x108  // src: PDB 1.10.155
};

struct ReferencesArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TESObjectREFR** begin() const
    {
        return size == 0 ? nullptr : (TESObjectREFR**)data;
    }

    TESObjectREFR** end() const
    {
        return size == 0 ? nullptr : (TESObjectREFR**)data + size;
    }
};

// LOADED_CELL_DATA (partial)  // src: PDB 1.10.155
struct LOADED_CELL_DATA
{
    char pad[0xc0];
    ReferencesArray PreCombinedA;   // 0xc0  // src: PDB 1.10.155
};

// TESObjectCELL (partial)  // src: PDB 1.10.155
struct TESObjectCELL
{
    char pad[0x70];
    ReferencesArray ReferencesA;    // 0x70  // src: PDB 1.10.155
    char padRefs[0x38];             // 0x88 .. 0xbf
    BSSpinLock kSpinLock;           // 0xc0  // src: PDB 1.10.155
    char padLock[0x8];              // 0xc8 .. 0xcf
    LOADED_CELL_DATA* pLoadedData;  // 0xd0  // src: PDB 1.10.155

    void UpdateFadeNodes();  // src: PDB 1.10.155
};

extern "C" {
void FUN_1403c4720(TESObjectCELL* apCell);       // TESObjectCELL::CellRefLockEnter  // src: PDB 1.10.155
NiAVObject* FUN_140405e50(TESObjectREFR* apRef); // TESObjectREFR::Get3D  // src: PDB 1.10.155
}

// TESObjectCELL::UpdateFadeNodes  // src: PDB 1.10.155
void TESObjectCELL::UpdateFadeNodes()
{
    FUN_1403c4720(this);

    int lastIndex = (int)ReferencesA.size - 1;
    for (__int64 i = lastIndex; i >= 0; --i)
    {
        TESObjectREFR* ref = ((TESObjectREFR**)ReferencesA.data)[i];
        if (ref != nullptr)
        {
            ref->handleRefObject.IncRefCount();
            NiAVObject* object3D = FUN_140405e50(ref);
            if (object3D != nullptr)
            {
                unsigned __int64 flags = object3D->m_uFlags.Flags64;
                if ((unsigned char)(flags >> 0xE) & 1)
                {
                    NiAVObject* fadeNode = object3D->IsFadeNode();
                    if (fadeNode != nullptr)
                    {
                        unsigned __int64& fadeFlags = fadeNode->m_uFlags.Flags64;
                        fadeNode->fPreviousMaxA = 1.0f;
                        fadeNode->fCurrentDecalFade = 1.0f;
                        fadeNode->fCurrentFade = 1.0f;
                        fadeFlags |= 0x2000000000ULL;
                    }
                }
            }
            ref->handleRefObject.DecRefCount();
        }
    }

    LOADED_CELL_DATA* loadedData = pLoadedData;
    if (loadedData != nullptr)
    {
        TESObjectREFR** it[1];
        it[0] = loadedData->PreCombinedA.begin();
        TESObjectREFR** endBuffer = loadedData->PreCombinedA.end();
        for (; it[0] != endBuffer; ++it[0])
        {
            TESObjectREFR* ref = *it[0];
            if (ref != nullptr)
            {
                unsigned __int64 flags = ref->m_uFlags.Flags64;
                if ((unsigned char)(flags >> 0xE) & 1)
                {
                    NiAVObject* fadeNode = ref->Get3D();
                    if (fadeNode != nullptr)
                    {
                        unsigned __int64& fadeFlags = fadeNode->m_uFlags.Flags64;
                        fadeNode->fPreviousMaxA = 1.0f;
                        fadeNode->fCurrentDecalFade = 1.0f;
                        fadeNode->fCurrentFade = 1.0f;
                        fadeFlags |= 0x2000000000ULL;
                    }
                }
            }
        }
    }

    long lockCount = (long)kSpinLock.lockCount;
    long last = lockCount - 1;
    if (last == 0)
    {
        kSpinLock.owningThread = (unsigned)last;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&kSpinLock.lockCount, last, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&kSpinLock.lockCount);
    }
}
}   // namespace f4m_1403b6160

// @f4 0x1403b6300
namespace f4m_1403b6300 {
// When the feature switch DAT_1436e9c00 is on, returns the data block (+0x60) of the owner's extra data of type
// 0xc5 (ExtraDataList at +0x48, looked up under its lock by FUN_140080680); otherwise or without it, null. Real names unknown.

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock1403b6300
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void FUN_141b10930(BSReadWriteLock1403b6300* lock) throw();   // BSReadWriteLock::LockForWrite
void FUN_141b10bf0(BSReadWriteLock1403b6300* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock1403b6300
{
    BSAutoWriteLock1403b6300(BSReadWriteLock1403b6300* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoWriteLock1403b6300()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    BSReadWriteLock1403b6300* lock;
};

struct BSExtraData1403b6300
{
    char unk00[0x60];
    char data[8];   // 60
};

extern bool DAT_1436e9c00;

// src: modding community (BaseExtraList: the extra data chain)
struct BaseExtraList1403b6300
{
    BSExtraData1403b6300* FUN_140080680(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList1403b6300
{
    BSExtraData1403b6300* GetByType(uint8_t type)
    {
        BSAutoWriteLock1403b6300 locker(&lock);
        return list.FUN_140080680(type);
    }

    void* vtable;                        // 00
    BaseExtraList1403b6300 list;         // 08
    char unk10[0x20 - 0x10];
    BSReadWriteLock1403b6300 lock;       // 20
};

struct Reference1403b6300
{
    void* GetExtraData();

    char unk00[0x48];
    ExtraDataList1403b6300* extraList;   // 48
};

void* Reference1403b6300::GetExtraData()
{
    if (DAT_1436e9c00) {
        BSExtraData1403b6300* extra = extraList->GetByType(0xc5);
        if (extra)
            return extra->data;
    }
    return 0;
}
}   // namespace f4m_1403b6300

// @f4 0x1403b6370
namespace f4m_1403b6370 {
// Object whose vtable is installed here (src: RTTI TESObjectCELL::IDecalRefFunctor).
struct TESObjectCELL_IDecalRefFunctor {
    const void* const* vtable;
};

// vtable of TESObjectCELL::IDecalRefFunctor (src: RTTI .?AUIDecalRefFunctor@TESObjectCELL@@)
extern const void* const DAT_142c86b00[];

// src: RTTI (constructor of TESObjectCELL::IDecalRefFunctor with nothing to do but install its vtable)
void ConstructTESObjectCELL_IDecalRefFunctor(TESObjectCELL_IDecalRefFunctor* object)
{
    object->vtable = DAT_142c86b00;
}
}   // namespace f4m_1403b6370

// @f4 0x1403b6400
namespace f4m_1403b6400 {
extern "C" {
    extern void FUN_1403ce530(void* rcx);
}

extern "C" void FUN_1403b6400(void* rcx)
{
    struct TargetStruct {
        uint8_t unk00[0xd0];
        void* ptr;
    };

    void* unk_ptr = ((TargetStruct*)rcx)->ptr;

    if (unk_ptr != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk_ptr + 0x138;
        FUN_1403ce530(adjusted_ptr);
    }
}
}   // namespace f4m_1403b6400

// @f4 0x1403b6420
namespace f4m_1403b6420 {
class TESObjectREFR;
class TESObjectCELL;
class TESForm;
class Actor;
class BGSEncounterZone;
class BGSLoadedReferenceCollection;
class BGSObjectVisibilityManager;
class TESWorldSpace;
class ExtraDataList;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class OcclusionPlaneLinkedRefData {
public:
  RefHandle linked[4];
};
extern class BGSEncounterZone *FUN_14047f420(TESObjectREFR const *self) throw();
extern class BGSEncounterZone *FUN_1403b3420(TESObjectCELL const *self) throw();
extern void FUN_14047f540(TESObjectREFR *self,
                          class BGSEncounterZone *apZone) throw();
extern void FUN_1403c4720(TESObjectCELL *self) throw();
extern void FUN_1403dc690(void *self, unsigned int aiIndex,
                          unsigned int aiHowMany) throw();
extern void FUN_14037a320(BGSLoadedReferenceCollection *self,
                          class TESObjectREFR *apRef) throw();
extern class BGSObjectVisibilityManager &FUN_14012ad40() throw();
extern void FUN_1401b9080(BGSObjectVisibilityManager *self,
                          class TESObjectREFR &arRef) throw();
extern bool FUN_140481820(TESObjectREFR *self) throw();
extern void FUN_1403e14d0(class TESObjectREFR *apRef, bool abAdd) throw();
extern void FUN_1403e1f20(TESObjectCELL *self, class Actor *apActor) throw();
extern bool FUN_1403f4160(TESObjectREFR const *self) throw();
extern bool FUN_140153cc0(TESForm const *self) throw();
extern void FUN_1400883d0(ExtraDataList *self,
                          class TESObjectCELL *apCell) throw();
extern void FUN_140495410(TESWorldSpace *self,
                          class TESObjectREFR *apRef) throw();
extern class OcclusionPlaneLinkedRefData *
FUN_1400911f0(ExtraDataList *self) throw();
extern bool FUN_1403f4da0(TESObjectREFR const *self) throw();
extern void FUN_14009b700(ExtraDataList *self) throw();

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void **Methods() { return *reinterpret_cast<void ***>(this); }
  void *sourceFiles;
  unsigned flags;
  bool IsSkyCell() const { return ((flags >> 13) & 1) != 0; }
  bool IsPersistent() const { return ((flags >> 14) & 1) != 0; }
  unsigned formID;
  unsigned short version;
  unsigned char formType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xe0 - 0x30];
  TESForm *objectReference;
  char transformData[0x100 - 0xe8];
  ExtraDataList *extraList;
  RefHandle GetHandle() throw();
  void SetParentCell(TESObjectCELL *cell) {
    typedef void (*SetParent)(TESObjectREFR *, TESObjectCELL *);
    reinterpret_cast<SetParent>(Methods()[191])(this, cell);
  }
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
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
                  NiPointer<T> &out) throw() {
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
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
struct LoadedCellData {
  char loadedState[0x1f0];
  BGSEncounterZone *encounterZone;
};
struct CellReferences : BSTArrayHeapAllocator, BSTArrayBase {
  void Remove(TESObjectREFR *ref) {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if (static_cast<TESObjectREFR **>(data)[i] == ref)
        index = i;
    if (index != ~0u)
      FUN_1403dc690(this, index, 1);
  }
};
class TESObjectCELL : public TESForm {
public:
  char nameAndLocks[0x40 - 0x20];
  unsigned short sCellFlags, sCellGameFlags;
  unsigned char cCellState;
  char cellData[0x70 - 0x45];
  CellReferences ReferencesA;
  char waterData[0xc0 - 0x88];
  BSSpinLock kSpinLock;
  TESWorldSpace *pWorldSpace;
  LoadedCellData *pLoadedData;
  BGSEncounterZone *GetZone() const {
    return pLoadedData ? pLoadedData->encounterZone : FUN_1403b3420(this);
  }
  void RemoveReference(TESObjectREFR *apRef);
};
extern void FUN_1403e2160(TESObjectCELL *, RefHandle) throw();
extern void FUN_1403e1790(TESObjectCELL *, RefHandle, TESObjectREFR &,
                          bool) throw();
extern void FUN_1403e1d70(TESObjectCELL *, RefHandle) throw();
extern void FUN_1403e2520(TESObjectCELL *, RefHandle) throw();
extern __declspec(thread) bool DAT_146a8c6f9;
extern BGSEncounterZone *DAT_1459d6470;
extern BGSLoadedReferenceCollection *DAT_1459d64c8;
extern TESForm *DAT_1459d6ef8;
struct GameState {
  char state[0x100d];
  bool loading;
};
extern GameState *DAT_1458cf080;

// src: PC_PDB_2019 0x1403b6420
void TESObjectCELL::RemoveReference(TESObjectREFR *apRef) {
  if (!apRef)
    return;
  RefHandle href = apRef->GetHandle();
  TESForm *base = apRef->objectReference;
  if (!DAT_146a8c6f9 &&
      (apRef->formType == 65 ? static_cast<Actor *>(apRef) : 0) &&
      !(flags & 0x400) && !FUN_14047f420(apRef)) {
    if (GetZone())
      FUN_14047f540(apRef, GetZone());
    else
      FUN_14047f540(apRef, DAT_1459d6470);
  }

  FUN_1403c4720(this);
  ReferencesA.Remove(apRef);
  kSpinLock.Unlock();
  if (cCellState == 7 || cCellState == 8) {
    FUN_14037a320(DAT_1459d64c8, apRef);
    FUN_1401b9080(&FUN_14012ad40(), *apRef);
  }
  if (pLoadedData) {
    if (FUN_140481820(apRef))
      FUN_1403e2160(this, href);
    FUN_1403e1790(this, href, *apRef, true);
    FUN_1403e1d70(this, href);
    FUN_1403e14d0(apRef, false);
    Actor *actor = apRef->formType == 65 ? static_cast<Actor *>(apRef) : 0;
    if (actor && IsSkyCell())
      FUN_1403e1f20(this, actor);
    if (FUN_1403f4160(apRef) && !FUN_140153cc0(apRef))
      FUN_1403e2520(this, href);
  }
  if (flags & 0x400) {
    FUN_1400883d0(apRef->extraList, 0);
    if (!(sCellFlags & 1) && pWorldSpace)
      FUN_140495410(pWorldSpace, apRef);
    return;
  }
  apRef->SetParentCell(0);
  if (base == DAT_1459d6ef8) {
    OcclusionPlaneLinkedRefData *links = FUN_1400911f0(apRef->extraList);
    if (links) {
      for (int i = 0; i < 4; ++i) {
        if (!links->linked[i].value)
          continue;
        NiPointer<TESObjectREFR> splinkedRef;
        RefManager::GetSmartPointer(links->linked[i], splinkedRef);
        OcclusionPlaneLinkedRefData *other =
            FUN_1400911f0(splinkedRef.ptr->extraList);
        if (other) {
          for (int j = 0; j < 4; ++j) {
            NiPointer<TESObjectREFR> splinkedRef2;
            RefManager::GetSmartPointer(links->linked[j], splinkedRef2);
            if (splinkedRef2.ptr == apRef)
              other->linked[j].value = 0;
          }
        }
      }
    }
  }
  if (!apRef->IsPersistent() && !FUN_1403f4da0(apRef) &&
      !DAT_1458cf080->loading && !DAT_146a8c6f9) {
    typedef void (*MarkChanged)(TESObjectCELL *, bool);
    reinterpret_cast<MarkChanged>(Methods()[41])(this, true);
  }
  FUN_14009b700(apRef->extraList);
}
}   // namespace f4m_1403b6420

// @f4 0x1403b6930
namespace f4m_1403b6930 {
// addr: 0x1403b6930

class NiPoint3_1403b6930
{
public:
    float x;
    float y;
    float z;
};

// The coarse height grid of an exterior cell: a base height plus one byte per 128-unit square.
struct MaxHeightData_1403b6930
{
    float fOffset;
    unsigned char cHeightsA[32 * 32];
};

struct EXTERIOR_DATA_1403b6930
{
    int iCellX;
    int iCellY;
    MaxHeightData_1403b6930* pMaxHeightData;
};

class TESObjectCELL_1403b6930
{
public:
    enum
    {
        CF_INTERIOR = 0x1
    };

    bool FUN_1403b6930(const NiPoint3_1403b6930& aPoint, float& afOutMaxHeight) const;

    bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }
    EXTERIOR_DATA_1403b6930* GetExteriorData() const { return IsInterior() ? 0 : pCellDataExterior; }
    bool HasMaxHeightData() const { return !IsInterior() && pCellDataExterior->pMaxHeightData != 0; }
    const MaxHeightData_1403b6930* GetMaxHeightData() const { return GetExteriorData()->pMaxHeightData; }
    float GetMaxHeightOffset() const { return HasMaxHeightData() ? GetMaxHeightData()->fOffset : 0.0f; }
    const unsigned char* GetMaxHeights() const { return HasMaxHeightData() ? GetMaxHeightData()->cHeightsA : 0; }
    void GetCellCoords(int& iX, int& iY) const
    {
        if (!IsInterior() && pCellDataExterior)
        {
            iX = pCellDataExterior->iCellX;
            iY = pCellDataExterior->iCellY;
        }
        else
        {
            iX = 0;
            iY = 0;
        }
    }

    char m_pad00[0x40];
    unsigned short sCellFlags;  // +0x40
    char m_pad42[0x50 - 0x42];
    EXTERIOR_DATA_1403b6930* pCellDataExterior;  // +0x50
};

// src: public symbols PC_PDB_2019 0x1403b6930, TESObjectCELL GetMaxHeightAtPoint
bool TESObjectCELL_1403b6930::FUN_1403b6930(const NiPoint3_1403b6930& aPoint, float& afOutMaxHeight) const
{
    float fOffset = GetMaxHeightOffset();
    const unsigned char* pHeights = GetMaxHeights();
    bool bFound = pHeights != 0;
    if (bFound)
    {
        int iCellX;
        int iCellY;
        GetCellCoords(iCellX, iCellY);
        int iX = (unsigned int)aPoint.x - (iCellX << 12);
        int iY = (unsigned int)aPoint.y - (iCellY << 12);
        if (iX < 0 || iY < 0 || iX >= 4096 || iY >= 4096)
        {
            bFound = false;
        }
        else
        {
            unsigned int uiIndex = ((unsigned int)iX / 128) * 4096 / 128 + (unsigned int)iY / 128;
            afOutMaxHeight = (float)(unsigned int)(pHeights[uiIndex] << 7) + fOffset;
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace f4m_1403b6930

// @f4 0x1403b6c80
namespace f4m_1403b6c80 {
// Reads the value a holder stands for into `out`, and reports whether the value had to come from
// another holder - which is how the callers know the value was not the one they were already holding.
//
// A holder either carries the value itself or names the holder that does, so a holder without the
// value reads it through the holder it names.

// Bit 0 of a holder's flags: this holder carries the value itself rather than naming another one.
const uint8_t holdsValue = 1u;

// A value that is either held here or lives in another holder of the same kind.
struct ValueHolder
{
    uint8_t reserved_00[0x18];
    uint32_t value;                         // 0x18  the value itself
    uint8_t reserved_1C[0x40 - 0x1C];
    uint8_t flags;                          // 0x40  see holdsValue
    uint8_t reserved_41[0x50 - 0x41];
    ValueHolder* other;                     // 0x50  the holder that carries the value, when this one
                                            //       does not
};

bool FUN_1403b6c80(const ValueHolder* holder, uint32_t* out)
{
    const bool takenFromOther = (holder->flags & holdsValue) == 0;

    if (takenFromOther)
    {
        const ValueHolder* source = (holder->flags & holdsValue) != 0 ? nullptr : holder->other;
        *out = source->value;
    }

    return takenFromOther;
}
}   // namespace f4m_1403b6c80
