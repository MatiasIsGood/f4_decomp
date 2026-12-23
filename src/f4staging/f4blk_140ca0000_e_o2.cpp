// src/f4staging/f4blk_140ca0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140cae010
namespace f4m_140cae010 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
extern NiPoint3 DAT_145c08da0;
namespace BGSCharacterMorph {
enum Axis {
  PosX, PosY, PosZ, RotX, RotY, RotZ, ScaleX, ScaleY, ScaleZ
};
struct Transform {
  NiPoint3 kPosition, kRotation, kScale;
  Transform() {
    kPosition = DAT_145c08da0;
    kRotation = DAT_145c08da0;
    kScale = DAT_145c08da0;
  }
};
class FacialBoneRegion {
public:
  char data[0x88];
  unsigned uiID;
};
} // namespace BGSCharacterMorph
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}
class TESRace {
public:
  BGSCharacterMorph::FacialBoneRegion *GetFacialBoneRegion(unsigned) const;
};
class TESNPC {
public:
  char form[0x1b8];
  TESRace *formRace;
  TESRace *GetRace() const { return formRace; }
  void GetFacialBoneRegionTransform(unsigned,
                                    BGSCharacterMorph::Transform &) const;
  void SetFacialBoneRegionTransform(unsigned,
                                    const BGSCharacterMorph::Transform &);
  void AddChange(unsigned flags) {
    (*(void (***)(TESNPC *, unsigned))this)[0x68 / 8](this, flags);
  }
};
class Actor;
class BGSChargenUtils {
public:
  struct AxisRemappingData {
    int axes[6];
  };
  struct RemapEntry {
    unsigned key;
    AxisRemappingData value;
    RemapEntry *next;
  };
  struct RemapMap {
    void *base;
    unsigned flags, capacity, freeCount, freeIndex;
    RemapEntry *sentinel;
    void *allocator;
    RemapEntry *entries;
    __forceinline bool Get(unsigned key, AxisRemappingData &out) const {
      unsigned hash;
      BSCRC32::GenerateCRC(hash, key, 0);
      RemapEntry *found = 0;
      if (entries) {
        RemapEntry *e = entries + (hash & (capacity - 1));
        if (e && e->next) {
          do {
            if (e->key == key) {
              found = e;
              break;
            }
            e = e->next;
          } while (e && e != sentinel);
        }
      }
      bool valid = found != 0;
      if (valid)
        out = found->value;
      return valid;
    }
  };
  char eventSource[0x58];
  Actor &rTargetActor;
  TESNPC *pTargetNPC;
  char pad0[0x188 - 0x68];
  RemapMap FacialBoneRegionAxisRemapping;
  char pad1[0x515 - 0x1b8];
  bool bDirty;
  void SetFacialBoneRegionValue(unsigned, BGSCharacterMorph::Axis, float);
};
using namespace BGSCharacterMorph;
// src: PC_PDB_2019 0x140cae010
void BGSChargenUtils::SetFacialBoneRegionValue(unsigned auiID, Axis aeAxis,
                                               float afValue) {
  FacialBoneRegion *region = pTargetNPC->GetRace()->GetFacialBoneRegion(auiID);
  if (region) {
    AxisRemappingData kaxisMap;
    if (FacialBoneRegionAxisRemapping.Get(auiID, kaxisMap) && aeAxis <= 5) {
      int mapped = kaxisMap.axes[aeAxis];
      aeAxis = static_cast<Axis>((mapped < 0 ? -mapped : mapped) - 1);
      if (mapped < 0)
        afValue *= -1.0f;
    }
    Transform ktransform;
    pTargetNPC->GetFacialBoneRegionTransform(auiID, ktransform);
    switch (aeAxis) {
    case PosX:
      ktransform.kPosition.x = afValue;
      break;
    case PosY:
      ktransform.kPosition.y = afValue;
      break;
    case PosZ:
      ktransform.kPosition.z = afValue;
      break;
    case RotX:
      ktransform.kRotation.x = afValue;
      break;
    case RotY:
      ktransform.kRotation.y = afValue;
      break;
    case RotZ:
      ktransform.kRotation.z = afValue;
      break;
    case ScaleX:
    case ScaleY:
    case ScaleZ:
      ktransform.kScale.x = afValue;
      break;
    }
    pTargetNPC->SetFacialBoneRegionTransform(region->uiID, ktransform);
    pTargetNPC->AddChange(0x800);
    bDirty = true;
  }
}
}   // namespace f4m_140cae010

// @f4 0x140cae210
namespace f4m_140cae210 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion: the ids of its sliders at 0x70)
    enum Axis
    {
        AXIS_X = 0,
    };

    class FacialBoneRegion
    {
    public:
        unsigned int GetEffectiveAxes() const;

        char cRegionData[0x70];
        BSTArray<unsigned int> kSliderIDs;   // 0x70
    };
}

// src: PC_PDB_2019 (TESRace)
class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int auiID) const;
};

// src: PC_PDB_2019 (TESNPC: its race at 0x1b8)
class TESNPC
{
public:
    char cNPCData[0x1b8];
    TESRace* pRace;   // 0x1b8
};

// src: PC_PDB_2019 (BSTSet<unsigned int>: the capacity at 0x4, the end marker at 0x10, the entries at 0x20)
class SliderIDSet
{
public:
    struct Entry
    {
        unsigned int uiKey;   // 0x0
        Entry* pNext;         // 0x8
    };

    const Entry* Find(unsigned int auiKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEndMarker);
        }
        return pFound;
    }

    bool Contains(unsigned int auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        return Find(auiKey, uiHash) != 0;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    char cData08[0x10 - 0x8];
    Entry* pEndMarker;         // 0x10
    char cData18[0x20 - 0x18];
    Entry* pEntries;           // 0x20
};

// The axis remapping of a bone region: for each axis a signed 1-based axis (names assumed).
struct AxisRemap
{
    int iAxis[6];
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, AxisRemap>: the capacity at 0x4, the end marker at 0x10, the entries at 0x20)
class AxisRemapMap
{
public:
    struct Entry
    {
        unsigned int uiKey;   // 0x00
        AxisRemap kValue;     // 0x04
        Entry* pNext;         // 0x20
    };

    const Entry* Find(unsigned int auiKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEndMarker);
        }
        return pFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    char cData08[0x10 - 0x8];
    Entry* pEndMarker;         // 0x10
    char cData18[0x20 - 0x18];
    Entry* pEntries;           // 0x20
};

// src: PC_PDB_2019 (BGSChargenUtils: the NPC at 0x60, the axis remaps at 0x190, the slider ids in use at 0x1f0)
class BGSChargenUtils
{
public:
    bool GetValidBoneRegionScalingAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis);

    char cData00[0x60];
    TESNPC* pNPC;              // 0x60
    char cData68[0x190 - 0x68];
    AxisRemapMap kAxisRemaps;  // 0x190
    char cData1b8[0x1f0 - 0x1b8];
    SliderIDSet kSliderIDs;    // 0x1f0
};

// Whether the (remapped) axis is one the facial bone region can scale along.
// src: PC_PDB_2019 0x140cae210
bool BGSChargenUtils::GetValidBoneRegionScalingAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis)
{
    bool bValid = false;
    const TESRace* pRace = pNPC->pRace;
    const BGSCharacterMorph::FacialBoneRegion* pRegion = pRace->GetFacialBoneRegion(auiID);
    if (pRegion)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiID, 0);
        const AxisRemapMap::Entry* pEntry = kAxisRemaps.Find(auiID, uiHash);
        const bool bFound = pEntry != 0;
        int iAxis = aeAxis;
        AxisRemap kRemap;
        if (bFound)
            kRemap = pEntry->kValue;
        if (bFound && iAxis <= 5)
            iAxis = abs(kRemap.iAxis[iAxis]) - 1;
        bValid = (pRegion->GetEffectiveAxes() & (1 << iAxis)) > 0;
    }
    return bValid;
}
}   // namespace f4m_140cae210

// @f4 0x140cae320
namespace f4m_140cae320 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion: the ids of its sliders at 0x70)
    class FacialBoneRegion
    {
    public:
        char cRegionData[0x70];
        BSTArray<unsigned int> kSliderIDs;   // 0x70
    };
}

// src: PC_PDB_2019 (TESRace)
class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int auiRegionID) const;
};

// src: PC_PDB_2019 (TESNPC: its race at 0x1b8)
class TESNPC
{
public:
    char cNPCData[0x1b8];
    TESRace* pRace;   // 0x1b8
};

// src: PC_PDB_2019 (BSTSet<unsigned int>: the capacity at 0x4, the end marker at 0x10, the entries at 0x20)
class SliderIDSet
{
public:
    struct Entry
    {
        unsigned int uiKey;   // 0x0
        Entry* pNext;         // 0x8
    };

    const Entry* Find(unsigned int auiKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEndMarker);
        }
        return pFound;
    }

    bool Contains(unsigned int auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        return Find(auiKey, uiHash) != 0;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    char cData08[0x10 - 0x8];
    Entry* pEndMarker;         // 0x10
    char cData18[0x20 - 0x18];
    Entry* pEntries;           // 0x20
};

// src: PC_PDB_2019 (BGSChargenUtils: the NPC at 0x60, the slider ids in use at 0x1f0)
class BGSChargenUtils
{
public:
    bool GetBoneRegionSliderExists(unsigned int auiRegionID) const;

    char cData00[0x60];
    TESNPC* pNPC;              // 0x60
    char cData68[0x1f0 - 0x68];
    SliderIDSet kSliderIDs;    // 0x1f0
};

// Whether any slider of a facial bone region is in use.
// src: PC_PDB_2019 0x140cae320
bool BGSChargenUtils::GetBoneRegionSliderExists(unsigned int auiRegionID) const
{
    bool bExists = false;
    const TESRace* pRace = pNPC->pRace;
    const BGSCharacterMorph::FacialBoneRegion* pRegion = pRace->GetFacialBoneRegion(auiRegionID);
    if (pRegion)
    {
        for (BSTArray<unsigned int>::const_iterator it = pRegion->kSliderIDs.begin(), itEnd = pRegion->kSliderIDs.end(); it != itEnd; ++it)
        {
            if (kSliderIDs.Contains(*it))
            {
                bExists = true;
                break;
            }
        }
    }
    return bExists;
}
}   // namespace f4m_140cae320

// @f4 0x140cae410
namespace f4m_140cae410 {
// src: PC_PDB_2019 0x141b107a0
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// src: PC_PDB_2019 0x1403724f0
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* element) : element(element) {}

    const T& operator*() const
    {
        return *element;
    }

    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }

    bool operator!=(const BSTArrayConstIterator& other) const
    {
        return element != other.element;
    }

private:
    const T* element;
};

// src: PC_PDB_2019 array allocator and base
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data) + size);
    }
};

// src: PC_PDB_2019 scatter table types and reasoned member names
struct BSTDefaultScatterTable;

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

    unsigned __int64 : 64;
    unsigned int : 32;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    unsigned __int64 : 64;
    Entry* entries;

    const Entry* GetAt(const Entry* table, unsigned int crc, const Key& key) const
    {
        if (!table) {
            return nullptr;
        }
        const Entry* entry = table + (crc & (capacity - 1));
        const Entry* match = nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return match;
    }

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);

        const Entry* entry = GetAt(entries, crc, key);
        if (entry) {
            value = entry->value;
            return true;
        }
        return false;
    }
};

// src: PC_PDB_2019 event source type and reasoned member names
template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegistrations;
    BSTArray<BSTEventSink<Event>*> pendingUnregistrations;
    bool notifying;
};

// src: PC_PDB_2019 morph types and reasoned slider ID member name
namespace BGSCharacterMorph {
enum Axis : int;

class FacialBoneRegion {
    // Partial layout through the slider IDs.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;

public:
    BSTArray<unsigned int> sliderIDs;
};
}

// src: PC_PDB_2019 0x140604930
class TESRace {
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int id) const;
};

// src: RTTI for TESActorBase and TESNPC, reasoned for the race member
class TESActorBase {
    // Partial layout through the inherited actor form data.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
};

class TESNPC : public TESActorBase {
    unsigned __int64 : 64;

public:
    TESRace* race;
};

// src: PC_PDB_2019 0x140cae410
class Actor;
class BGSColorForm;
class BGSTextureSet;
class BGSHeadPart;
struct ChargenCharacterUpdateEvent;

class BGSChargenUtils : public BSTEventSource<ChargenCharacterUpdateEvent> {
    struct AxisRemappingData;

    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*>* pCharacterPresetsA;
    BSTArray<BGSColorForm*> HairColorsA;
    const BSTArray<BGSTextureSet*>* pComplexionsA;
    BSTArray<BGSHeadPart*> HeadPartsA[10];
    BSTHashMap<unsigned int, AxisRemappingData> FacialBoneRegionAxisRemapping;
    BSTHashMap<unsigned int, unsigned int> TextureValueToFacialBoneRegionMap;
    BSTHashMap<unsigned int, int> SliderAxisMapping;

public:
    bool GetValidBoneRegionSliderAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis);
};

// src: PC_PDB_2019 0x140cae410
bool BGSChargenUtils::GetValidBoneRegionSliderAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis)
{
    bool validAxis = false;
    const TESRace* race = pTargetNPC->race;
    const BGSCharacterMorph::FacialBoneRegion* region = race->GetFacialBoneRegion(auiID);
    if (region) {
        auto slider = region->sliderIDs.begin();
        const auto end = region->sliderIDs.end();
        for (; slider != end; ++slider) {
            const unsigned int sliderID = *slider;
            int mappedAxis = 0;
            SliderAxisMapping.GetAt(sliderID, mappedAxis);
            if (abs(mappedAxis) - 1 == aeAxis) {
                validAxis = true;
            }
        }
    }
    return validAxis;
}
}   // namespace f4m_140cae410

// @f4 0x140cae550
namespace f4m_140cae550 {
// BGSChargenUtils::GetFacialBoneRegionSliderValue: the target NPC's morph slider value for one axis of a facial bone
// region: the region's first slider mapped to that axis (negated when it is mapped to the opposite direction).

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
    };
    uint32_t QSize() const { return size; }
    const T* QBuffer() const { return static_cast<const T*>(data); }
};

namespace BGSCharacterMorph
{
    enum Axis
    {
    };

    // src: reasoned layout (only the region's slider IDs are used here)
    class FacialBoneRegion
    {
    public:
        char pad00[0x70];
        BSTArray<unsigned int, BSTArrayHeapAllocator> SliderIDs;   // 0x70
    };
}

class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int auiRegionID) const;
};

// src: reasoned layout (only the race at 0x1b8 is used here)
class TESNPC
{
public:
    float GetMorphSliderValue(unsigned int auiID) const;
    // src: reasoned name (the race from the NPC's race form component)
    TESRace* GetRace() const { return pRace; }

    char pad000[0x1b8];
    TESRace* pRace;   // 0x1b8
};

// BSTHashMap<unsigned int, int, BSTDefaultScatterTable>, as far as the lookup needs it.
class SliderAxisMap
{
public:
    struct Entry
    {
        unsigned int uiKey;   // 00
        int iValue;           // 04
        Entry* pNext;         // 08
    };

    const Entry* Find(unsigned int auiKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetValue(unsigned int auiKey, int& ariValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        const Entry* pEntry = Find(auiKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            ariValue = pEntry->iValue;
        return bFound;
    }

    char pad00[0xc];
    unsigned int uiCapacity;   // 0x0c
    unsigned int uiFree;       // 0x10
    unsigned int uiGood;       // 0x14
    Entry* pSentinel;          // 0x18
    char pad20[0x8];
    Entry* pEntries;           // 0x28
};

class BGSChargenUtils
{
public:
    float GetFacialBoneRegionSliderValue(unsigned int auiRegionID, BGSCharacterMorph::Axis aeAxis);

    char pad000[0x60];
    TESNPC* pTargetNPC;                 // 0x60
    char pad068[0x1e8 - 0x68];
    SliderAxisMap SliderAxisMapping;    // 0x1e8
};

// src: PC_PDB_2019 0x140cae550
float BGSChargenUtils::GetFacialBoneRegionSliderValue(unsigned int auiRegionID, BGSCharacterMorph::Axis aeAxis)
{
    const BGSCharacterMorph::FacialBoneRegion* pRegion = pTargetNPC->GetRace()->GetFacialBoneRegion(auiRegionID);
    unsigned int uiCount;
    if (pRegion && (uiCount = pRegion->SliderIDs.QSize()) != 0)
    {
        bool bNegative = false;
        int iAxis = 0;
        unsigned int uiSlider = 0xffffffff;
        const unsigned int* pIDs = pRegion->SliderIDs.QBuffer();
        const unsigned int* pEnd = pIDs + uiCount;
        // Q14: the walk uses the array's iterator against a plain end pointer (the iterator object takes the game's rbx)
        for (BSTArray<unsigned int, BSTArrayHeapAllocator>::const_iterator it(pIDs); it.p != pEnd; ++it)
        {
            unsigned int uiID = *it;
            if (SliderAxisMapping.GetValue(uiID, iAxis))
            {
                if (iAxis == aeAxis + 1)
                {
                    uiSlider = uiID;
                    break;
                }
                if (iAxis == -1 - aeAxis)
                {
                    bNegative = true;
                    uiSlider = uiID;
                    break;
                }
            }
        }
        if (iAxis)
        {
            float fValue = pTargetNPC->GetMorphSliderValue(uiSlider);
            if (bNegative)
                fValue *= -1.0f;
            return fValue;
        }
        return 0.0f;
    }
    return 0.0f;
}
}   // namespace f4m_140cae550

// @f4 0x140caea60
namespace f4m_140caea60 {
// BGSChargenUtils::GetFacialMorphPresetCount (0x140caea60): how many morph presets the region's morph group has.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

namespace BGSCharacterMorph
{
    struct Group;
    struct Preset;
}

template <class T>
class PresetArray
{
public:
    void* pData;                // 00
    unsigned int uiCapacity;    // 08
    unsigned int uiPad0c;
    unsigned int uiSize;        // 10
};

class BGSChargenUtils
{
public:
    unsigned int GetFacialMorphPresetCount(unsigned int auiRegionID) const;
    const BGSCharacterMorph::Group* GetMorphGroupFromBoneRegion(unsigned int auiRegionID) const;

    char cPad000[0x2f0];
    BSTHashMap<const BGSCharacterMorph::Group*, PresetArray<BGSCharacterMorph::Preset>*> MorphPresets;   // 2f0
};

// src: PC_PDB_2019 0x140caea60
unsigned int BGSChargenUtils::GetFacialMorphPresetCount(unsigned int auiRegionID) const
{
    unsigned int uiCount = 0;
    do
    {
        const BGSCharacterMorph::Group* pGroup = GetMorphGroupFromBoneRegion(auiRegionID);
        if (!pGroup)
            break;
        PresetArray<BGSCharacterMorph::Preset>* pPresets;
        if (MorphPresets.GetValue(pGroup, pPresets))
            uiCount = pPresets->uiSize;
    } while (false);
    return uiCount;
}
}   // namespace f4m_140caea60

// @f4 0x140caeb10
namespace f4m_140caeb10 {
namespace detail
{
    template <class T, bool B> class BSFixedString;
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& arString);

namespace BSCRC32
{
    void GenerateCRC(uint32_t& aCRC, uint64_t aData, uint32_t aSeed);
}

struct Owner_140caf370;
void* ScatterTableFindValue_140caf370(Owner_140caf370* apOwner, unsigned int auiRegionID);

struct Preset_140caeb10
{
    char name[0x20];                    // 0x00
};

struct PresetArray_140caeb10
{
    Preset_140caeb10* pData;            // 0x00
    char pad08[0x8];
    uint32_t uiSize;                    // 0x10
};

struct MapEntry_140caeb10
{
    void* key;                          // 0x00
    PresetArray_140caeb10* value;       // 0x08
    MapEntry_140caeb10* next;           // 0x10
};

struct MorphPresetMap_140caeb10
{
    char pad00[0xc];
    uint32_t uiCapacity;                // 0x0c
    char pad10[0x8];
    MapEntry_140caeb10* pSentinel;      // 0x18
    char pad20[0x8];
    MapEntry_140caeb10* pEntries;       // 0x28

    MapEntry_140caeb10* FindEntry(void* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key, 0);
        MapEntry_140caeb10* out = 0;
        if (pEntries)
        {
            MapEntry_140caeb10* entry = &pEntries[hash & (uiCapacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        out = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pSentinel);
            }
        }
        return out;
    }

    bool GetAt(void* const& key, PresetArray_140caeb10*& out) const
    {
        MapEntry_140caeb10* entry = FindEntry(key);
        bool found = entry != 0;
        if (found)
            out = entry->value;
        return found;
    }
};

class BGSChargenUtils_140caeb10
{
public:
    const char* FUN_140caeb10(unsigned int auiRegionID, unsigned int auiPresetIndex) const;

    char pad00[0x2f0];
    MorphPresetMap_140caeb10 MorphPresets;      // 0x2f0
};

// addr: 0x140caeb10
// src: reasoned from PC_PDB_2019 0x140caeb10 (BGSChargenUtils::GetFacialMorphPresetName)
const char* BGSChargenUtils_140caeb10::FUN_140caeb10(unsigned int auiRegionID, unsigned int auiPresetIndex) const
{
    const char* result = 0;
    void* pGroup = ScatterTableFindValue_140caf370((Owner_140caf370*)this, auiRegionID);
    if (pGroup)
    {
        PresetArray_140caeb10* presets;
        if (MorphPresets.GetAt(pGroup, presets))
        {
            if (auiPresetIndex <= presets->uiSize)
                result = GetTextAfterLocalizationId_1401b2e10(*reinterpret_cast<const detail::BSFixedString<char, true>*>(presets->pData[auiPresetIndex].name));
        }
    }
    return result;
}
}   // namespace f4m_140caeb10
