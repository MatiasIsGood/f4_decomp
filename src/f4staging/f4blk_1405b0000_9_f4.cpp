// src/f4staging/f4blk_1405b0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1405b91a0
namespace f4m_1405b91a0 {
extern const unsigned DAT_1458e2998;
class BGSEquipIndex {
public:
  unsigned index;
  BGSEquipIndex() : index(DAT_1458e2998) {}
  BGSEquipIndex(unsigned value) : index(value) {}
};
class BGSEquipSlot;
struct EquipSlotData {
  BGSEquipSlot *slot;
  void *slotData;
};
struct EquipSlots : BSTArrayHeapAllocator, BSTArrayBase {};
class TESForm;
class TBO_InstanceData;
extern BGSEquipSlot *FUN_14013f630(TESForm *, const TBO_InstanceData *);
class TESRace {
public:
  char raceData[0x5d8];
  EquipSlots EquipSlotArray;
  BGSEquipIndex GetEquipIndexForForm(TESForm *object,
                                     const TBO_InstanceData *data) const {
    return GetEquipIndex(FUN_14013f630(object, data));
  }
  BGSEquipIndex GetEquipIndex(BGSEquipSlot *slot) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < EquipSlotArray.size && found == ~0u; ++i) {
      if (static_cast<const EquipSlotData *>(EquipSlotArray.data)[i].slot ==
          slot)
        found = i;
    }
    return BGSEquipIndex(found);
  }
};
class TESForm {
public:
  enum { Armor = 29, Light = 34, Weapon = 43, Ammo = 44 };
  char header[0x1a];
  unsigned char cFormType;
};

class TESObjectLIGH : public TESForm {};
class TESObjectWEAP : public TESForm {};
class TESAmmo : public TESForm {};
class BSIntrusiveRefCounted {
public:
  long refCount;
  long DecRef() {
    long remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    return remaining;
  }
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
class TESObjectARMO : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char properties[0x46];
    unsigned short usIndex;
  };
  char armorComponents[0x250 - sizeof(TESForm)];
  InstanceData data;
};
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Release(T *ptr) {
    if (!ptr->DecRef())
      delete ptr;
  }
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pointer;
  ~BSTSmartPointer() {
    T *old = pointer;
    if (old)
      Policy::Release(old);
  }
  operator T *() const { return pointer; }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
      spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &source)
      : BGSObjectInstance(source.pObject, source.spInstanceData) {}
};
class BipedAnim;
extern void FUN_1401c0960(BipedAnim *, TESAmmo *);

extern void FUN_1401bfee0(BipedAnim *,
                          const BGSObjectInstanceT<TESObjectWEAP> &,
                          BGSEquipIndex);
extern void FUN_1401c0d00(BipedAnim *, TESObjectLIGH *, BGSEquipIndex);
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;
extern void FUN_140332ac0(const BGSObjectInstanceT<TESObjectARMO> &, TESRace *,
                          const BipedPtr &, int, unsigned short);

class TESNPC {
public:
  char actorBaseState[0x70];
  unsigned actorFlags;
  char npcState[0x144];
  TESRace *race;
  bool InitWornObject(const BipedPtr &aspBipedAnim,
                      const BGSObjectInstance &arObject);
};

// src: PC_PDB_2019 0x1405b91a0
bool TESNPC::InitWornObject(const BipedPtr &aspBipedAnim,
                            const BGSObjectInstance &arObject) {
  bool initialized = false;
  if (arObject.pObject) {
    switch (arObject.pObject->cFormType) {
    case TESForm::Armor: {
      BGSObjectInstanceT<TESObjectARMO> armor(arObject);
      unsigned short index =
          armor.spInstanceData
              ? static_cast<TESObjectARMO::InstanceData *>(
                    armor.spInstanceData.pointer)
                    ->usIndex
              : static_cast<TESObjectARMO *>(armor.pObject)->data.usIndex;
      FUN_140332ac0(armor, race, aspBipedAnim, actorFlags & 1, index);
      initialized = true;
      break;
    }
    case TESForm::Light: {
      BGSEquipIndex index =
          race ? race->GetEquipIndexForForm(arObject.pObject,
                                            arObject.spInstanceData)
               : BGSEquipIndex();
      FUN_1401c0d00(aspBipedAnim.pointer,
                    static_cast<TESObjectLIGH *>(arObject.pObject), index);
      initialized = true;
      break;
    }
    case TESForm::Weapon: {
      BGSEquipIndex index =
          race ? race->GetEquipIndexForForm(arObject.pObject,
                                            arObject.spInstanceData)
               : BGSEquipIndex();
      FUN_1401bfee0(aspBipedAnim.pointer,
                    BGSObjectInstanceT<TESObjectWEAP>(arObject), index);
      initialized = true;
      break;
    }
    case TESForm::Ammo:
      FUN_1401c0960(aspBipedAnim.pointer,
                    static_cast<TESAmmo *>(arObject.pObject));
      initialized = true;
      break;
    }
  }
  return initialized;
}
}   // namespace f4m_1405b91a0

// @f4 0x1405b9b30
namespace f4m_1405b9b30 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1405b9b30Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown1405b9b30Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void GlobalFree(void* apMemory);
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void MemoryManager::GlobalFree(void* apMemory)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(apMemory, false);
}

class BGSHeadPart;

namespace BSContainer {
    // What a ForEach functor tells the loop.  src: PC_PDB_2019 BSContainer::ForEachResult
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

// A BSTArray of head parts on the scrap heap.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown1405b9b30Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown1405b9b30Array()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
    }
    explicit Unknown1405b9b30Array(uint32_t count)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
        Unknown1405b9b30Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, count, sizeof(BGSHeadPart*));
    }
    ~Unknown1405b9b30Array()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    BGSHeadPart** Data() const { return static_cast<BGSHeadPart**>(pBuffer); }

    void Add(BGSHeadPart* const& item)
    {
        Unknown1405b9b30Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSHeadPart*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            BGSHeadPart** slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BGSHeadPart** begin() const
    {
        BGSHeadPart** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return first;
    }
    BGSHeadPart** end() const
    {
        BGSHeadPart** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = Data() + size;
        }
        return last;
    }

    template <class F>
    void ForEach(const F& functor) const
    {
        for (BGSHeadPart** it = begin(), **last = end(); it != last; ++it) {
            if (functor(*it) != BSContainer::Continue) {
                break;
            }
        }
    }
};

// A BSTArray of head parts on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1405b9b30HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSHeadPart** Data() const { return static_cast<BGSHeadPart**>(data); }

    uint32_t GetItemIndex(BGSHeadPart* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && index == 0xffffffff; ++i) {
            if (Data()[i] == item) {
                index = i;
            }
        }
        return index;
    }
};

// A head part.  src: PC_PDB_2019 BGSHeadPart
class BGSHeadPart {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint8_t cFlags;
    uint32_t eType;
    Unknown1405b9b30HeapArray ExtraParts;
};

namespace TESNPCHelper {
    // Flattens head parts into one array.  src: PC_PDB_2019 TESNPCHelper::MergeHeadPartsFunctor
    struct MergeHeadPartsFunctor {
        MergeHeadPartsFunctor(Unknown1405b9b30Array& arHeadPartA, uint32_t& aruiUsedFlags) : pHeadPartA(&arHeadPartA), puiUsedFlags(&aruiUsedFlags) {}

        BSContainer::ForEachResult operator()(BGSHeadPart* apHeadPart) const;

        Unknown1405b9b30Array* pHeadPartA;
        uint32_t* puiUsedFlags;
    };
}

// A non-player character.  src: PC_PDB_2019 TESNPC
class TESNPC {
public:
    void AddUniqueHeadType(BGSHeadPart* apHeadPart);
    void CopyHeadPartsFrom(BGSHeadPart* const* apHeadParts, unsigned int auiCount, BGSHeadPart**& arpHeadParts, unsigned int& aruiCount);

    // Frees an array of head parts; returns the count left.
    static unsigned int FreeHeadParts(BGSHeadPart**& arpHeadParts, unsigned int auiCount)
    {
        if (arpHeadParts) {
            MemoryManager::GlobalFree(arpHeadParts);
            arpHeadParts = nullptr;
            auiCount = 0;
        }
        return auiCount;
    }

    // Frees the head parts.  src: f4decomp_symbols.json (TESNPC::ClearHeadParts)
    void ClearHeadParts()
    {
        uiNumHeadParts = static_cast<unsigned char>(FreeHeadParts(pHeadPartsA, uiNumHeadParts));
    }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
};

// Adds a head part, replacing the one of the same type and its extra parts, then rebuilds the merged head part list.
// src: PC_PDB_2019 0x1405b9b30
void TESNPC::AddUniqueHeadType(BGSHeadPart* apHeadPart)
{
    BGSHeadPart* existing = nullptr;
    for (uint32_t i = 0; existing == nullptr && i < uiNumHeadParts; ++i) {
        BGSHeadPart* headPart = pHeadPartsA[i];
        if (headPart && apHeadPart->eType == headPart->eType) {
            existing = headPart;
        }
    }

    Unknown1405b9b30Array temparray(uiNumHeadParts);
    for (uint32_t i = 0; i < uiNumHeadParts; ++i) {
        if (existing) {
            if (existing == pHeadPartsA[i] || existing->ExtraParts.GetItemIndex(pHeadPartsA[i]) != 0xffffffff) {
                continue;
            }
        }
        temparray.Add(pHeadPartsA[i]);
    }
    temparray.Add(apHeadPart);

    uint32_t uiusedFlags = 0;
    Unknown1405b9b30Array flattenedHeadPartsA;
    temparray.ForEach(TESNPCHelper::MergeHeadPartsFunctor(flattenedHeadPartsA, uiusedFlags));

    ClearHeadParts();
    if (flattenedHeadPartsA.size) {
        unsigned int count = uiNumHeadParts;
        CopyHeadPartsFrom(flattenedHeadPartsA.Data(), flattenedHeadPartsA.size, pHeadPartsA, count);
        uiNumHeadParts = static_cast<unsigned char>(count);
    }
}
}   // namespace f4m_1405b9b30
