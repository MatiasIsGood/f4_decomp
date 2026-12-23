// src/f4staging/f4blk_140ca0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <type_traits>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTEventSource.h"

// @f4 0x140caf1d0
namespace f4m_140caf1d0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

namespace BGSCharacterMorph {
struct Group;
}
namespace BGSCharacterTint {
namespace Template {
struct Group;
struct Entry {
  char pad[0x1e];
  unsigned char flags;
};
}
}

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
};

template <class K, class V> struct ScatterKernel {
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(const K &key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  __forceinline Entry *Find(const K &key) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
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
    return found;
  }
  __forceinline bool GetAt(const K &key, V &out) const {
    Entry *found = Find(key);
    if (found) {
      out = found->value;
      return true;
    }
    return false;
  }
};
template <class K, class V> struct ScatterMap {
  void *tableState;
  ScatterKernel<K, V> kernel;
};

class BGSChargenUtils {
public:
  typedef BGSCharacterTint::Template::Group TintGroup;
  typedef BGSCharacterTint::Template::Entry TintEntry;
  char eventSourceAndArrays[0x218];
  ScatterMap<unsigned int, const BGSCharacterMorph::Group *> RegionIDToMorphGroupMap;
  ScatterMap<unsigned int, const TintGroup *> RegionIDToTintGroupMap;
  char otherMaps[0x320 - 0x278];
  BSTArray<const TintGroup *> FacePartCustomizationGroupsA;
  BSTArray<BSTArray<const TintEntry *> *> FacePartCustomizationGroupEntriesA;
  bool GetFacialRegionSupportsIntensity(unsigned int auiRegionID) const;
};

// src: PC_PDB_2019 0x140caf1d0
bool BGSChargenUtils::GetFacialRegionSupportsIntensity(unsigned int auiRegionID) const {
  bool bSupports = false;
  const BGSCharacterMorph::Group *pmorphGroup;
  RegionIDToMorphGroupMap.kernel.GetAt(auiRegionID, pmorphGroup);
  if (pmorphGroup) {
    bSupports = true;
  } else {
    const TintGroup *ptintGroup;
    if (RegionIDToTintGroupMap.kernel.GetAt(auiRegionID, ptintGroup) && ptintGroup) {
      unsigned int uiIndex = 0xffffffff;
      for (unsigned int i = 0; i < FacePartCustomizationGroupsA.size && uiIndex == 0xffffffff; ++i)
        if (FacePartCustomizationGroupsA[i] == ptintGroup)
          uiIndex = i;
      if (uiIndex < 0xffffffff) {
        BSTArray<const TintEntry *> *pentries = FacePartCustomizationGroupEntriesA[uiIndex];
        if (pentries && pentries->size)
          bSupports = ((*pentries)[0]->flags & 1) <= 0;
      }
    }
  }
  return bSupports;
}
}   // namespace f4m_140caf1d0

// @f4 0x140caf370
namespace f4m_140caf370 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140caf370 { uint32_t key; void* value; Entry_140caf370* next; };

struct Table_140caf370 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140caf370* sentinel;
    uint8_t pad18[0x8];
    Entry_140caf370* entries;

    __forceinline Entry_140caf370* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_140caf370* result = 0;
        if (entries) {
            Entry_140caf370* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140caf370 {
    uint8_t pad0[0x220];
    Table_140caf370 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140caf370(Owner_140caf370* table, uint32_t key)
{
    void* value = 0;
    Entry_140caf370* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140caf370

// @f4 0x140caf400
namespace f4m_140caf400 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BGSCharacterMorph
{
public:
    struct Transform
    {
        float unknown000[3];
        float unknown00c[3];
        float unknown018[3];
    };
};

class TESNPC
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068(int);

    void SetFacialBoneRegionTransform(unsigned int region, const BGSCharacterMorph::Transform& transform);
};

class BGSChargenUtils
{
public:
    unsigned char unknown000[0x60];
    TESNPC* npc;
    unsigned char unknown068[0x4ad];
    uint8_t unknown515;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_140caf400(BGSChargenUtils* object, unsigned int region)
{
    BGSCharacterMorph::Transform transform;
    transform.unknown000[0] = DAT_145c08da0;
    transform.unknown000[1] = DAT_145c08da4;
    transform.unknown000[2] = DAT_145c08da8;
    transform.unknown00c[0] = DAT_145c08da0;
    transform.unknown00c[1] = DAT_145c08da4;
    transform.unknown00c[2] = DAT_145c08da8;
    transform.unknown018[0] = DAT_145c08da0;
    transform.unknown018[1] = DAT_145c08da4;
    transform.unknown018[2] = DAT_145c08da8;

    object->npc->SetFacialBoneRegionTransform(region, transform);
    object->unknown515 = 1;
    object->npc->unknown068(0x800);
}
}   // namespace f4m_140caf400

// @f4 0x140caf480
namespace f4m_140caf480 {
// src: PC_PDB_2019 0x140caf480
// BGSChargenUtils::ResetFacialBoneRegions (Game/Misc/ChargenUtils.cpp): puts every facial bone region of the target
// NPC's race (for the NPC's sex) back to the identity transform and flags the face for an update.

// src: PC_PDB_2019 (NiPoint3, reduced)
struct NiPoint3
{
    NiPoint3(const NiPoint3& arSrc) : x(arSrc.x), y(arSrc.y), z(arSrc.z) {}

    float x;   // 00
    float y;   // 04
    float z;   // 08
};

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::Transform)
    struct Transform
    {
        Transform() : Position(DAT_145c08da0), Rotation(DAT_145c08da0), Scale(DAT_145c08da0) {}

        NiPoint3 Position;   // 00
        NiPoint3 Rotation;   // 0C
        NiPoint3 Scale;      // 18
    };
}

enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray
{
public:
    T* begin() const
    {
        T* p = 0;
        if (uiSize)
            p = pData;
        return p;
    }

    T* end() const
    {
        T* p = 0;
        if (uiSize)
            p = pData + uiSize;
        return p;
    }

    T* pData;               // 00
    unsigned int uiCapacity;  // 08
    unsigned int uiPad0C;     // 0C
    unsigned int uiSize;      // 10
};

// src: PC_PDB_2019 (BGSFacialBoneRegion, reduced)
class BGSFacialBoneRegion
{
public:
    char unk00[0x88];
    unsigned int uiID;   // 88
};

// src: PC_PDB_2019 (TESRace::FaceRelatedData, reduced)
struct FaceRelatedData
{
    char unk00[0x40];
    BSTArray<BGSFacialBoneRegion*>* pFacialBoneRegionsA;   // 40
};

// src: PC_PDB_2019 (TESRace, reduced)
class TESRace
{
public:
    char unk00[0x698];
    FaceRelatedData* pFaceRelatedData[2];   // 698, indexed by SEX
};

// src: PC_PDB_2019 (TESNPC, reduced)
class TESNPC
{
public:
    enum
    {
        CHANGE_NPC_FACE = 0x800
    };

    virtual ~TESNPC();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual bool AddChange(unsigned int auiChangeFlags);   // 13 (TESForm)

    SEX GetSex();
    void SetFacialBoneRegionTransform(unsigned int auiRegionID, const BGSCharacterMorph::Transform& arTransform);

    char unk08[0x1B8 - 0x08];
    TESRace* pRace;   // 1B8 (TESRaceForm::formRace)
};

// src: PC_PDB_2019 (BGSChargenUtils, reduced)
class BGSChargenUtils
{
public:
    void ResetFacialBoneRegions();

    char unk00[0x60];
    TESNPC* pTargetNPC;                 // 60
    char unk68[0x515 - 0x68];
    bool bNeedsFaceUpdate;              // 515
};

void BGSChargenUtils::ResetFacialBoneRegions()
{
    BGSCharacterMorph::Transform kIdentity;
    TESRace* pRace = pTargetNPC->pRace;
    FaceRelatedData* pFaceData = pRace->pFaceRelatedData[pTargetNPC->GetSex()];
    if (pFaceData && pFaceData->pFacialBoneRegionsA)
    {
        BSTArray<BGSFacialBoneRegion*>& rRegions = *pFaceData->pFacialBoneRegionsA;
        for (BGSFacialBoneRegion** pIter = rRegions.begin(), **pLast = rRegions.end(); pIter != pLast; ++pIter)
        {
            pTargetNPC->SetFacialBoneRegionTransform((*pIter)->uiID, kIdentity);
        }
    }
    pTargetNPC->AddChange(TESNPC::CHANGE_NPC_FACE);
    bNeedsFaceUpdate = true;
}
}   // namespace f4m_140caf480

// @f4 0x140caf570
namespace f4m_140caf570 {
// src: PC_PDB_2019 for the iterator type; reasoned name for its current element.
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : current(nullptr) {}
    explicit BSTArrayIterator(T* element) : current(element) {}

    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const
    {
        return current != other.current;
    }

private:
    T* current;
};

// src: PC_PDB_2019 for BSTArray and its iterator members.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        BSTArrayIterator<T> first;
        if (size) {
            first = BSTArrayIterator<T>(static_cast<T*>(data));
        }
        return first;
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size ? static_cast<T*>(data) + size : nullptr);
    }
};

// src: PC_PDB_2019
enum SEX : int;

namespace BGSCharacterMorph {
    // src: PC_PDB_2019 for the type and reasoned names for its components.
    struct Transform {
        NiPoint3 translation;
        NiPoint3 rotation;
        NiPoint3 scale;
    };

    // src: PC_PDB_2019 for the type and reasoned names for the region data.
    class FacialBoneRegion {
    public:
        std::aligned_storage<0x88, 8>::type boneRegionData;
        unsigned int regionID;
    };

    class Group;
    struct Preset;
}

class BGSColorForm;
class BGSHeadPart;
class BGSTextureSet;
class Actor;
class ChargenCharacterUpdateEvent;

namespace BSRandom {
    float FloatNeg1To1();  // src: PC_PDB_2019 0x141b12f30
}

// src: PC_PDB_2019 for the types and reasoned names for the face data.
class TESRace : public TESForm {
public:
    class FaceRelatedData {
    public:
        std::aligned_storage<0x40, 8>::type faceCustomizationData;
        BSTArray<BGSCharacterMorph::FacialBoneRegion*>* facialBoneRegions;
    };

    std::aligned_storage<0x678, 8>::type raceData;
    FaceRelatedData* faceRelatedData[2];
};

// src: PC_PDB_2019 for the class and member functions.
class TESNPC : public TESForm {
public:
    SEX GetSex();  // src: PC_PDB_2019 0x1405a2560
    void SetFacialBoneRegionTransform(unsigned int regionID,
                                      const BGSCharacterMorph::Transform& transform);  // src: PC_PDB_2019 0x1405b4890

    std::aligned_storage<0x198, 8>::type actorBaseData;
    TESRace* race;
};

// src: PC_PDB_2019 for the event source base and character generation fields.
template <class Event>
class BSTEventSource {
    std::aligned_storage<0x58, 8>::type eventSourceData;
};

class BGSChargenUtils : public BSTEventSource<ChargenCharacterUpdateEvent> {
public:
    void RandomizeFacialBoneRegions();

private:
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*>* pCharacterPresetsA;
    BSTArray<BGSColorForm*> HairColorsA;
    const BSTArray<BGSTextureSet*>* pComplexionsA;
    BSTArray<BGSHeadPart*> HeadPartsA[10];
    std::aligned_storage<48, 8>::type FacialBoneRegionAxisRemapping;
    std::aligned_storage<48, 8>::type TextureValueToFacialBoneRegionMap;
    std::aligned_storage<48, 8>::type SliderAxisMapping;
    std::aligned_storage<48, 8>::type RegionIDToMorphGroupMap;
    std::aligned_storage<48, 8>::type RegionIDToTintGroupMap;
    std::aligned_storage<48, 8>::type HeadPartTypeToRegionIDMap;
    std::aligned_storage<48, 8>::type RegionIDToEventTypeMap;
    BSTArray<const BGSCharacterMorph::Group*> MorphGroupsA;
    std::aligned_storage<48, 8>::type MorphPresets;
    std::aligned_storage<24, 8>::type FacePartCustomizationGroupsA;
    std::aligned_storage<24, 8>::type FacePartCustomizationGroupEntriesA;
    const void* pSkinToneCustomizationPalette;
    std::aligned_storage<24, 8>::type FaceExtraGroupsA;
    std::aligned_storage<24, 8>::type FaceExtraEntriesA;
    unsigned int uiTempFaceExtra;
    std::aligned_storage<112, 8>::type kUndoData;
    std::aligned_storage<112, 8>::type kSaveData;
    std::aligned_storage<112, 8>::type DetailUndoData;
    std::aligned_storage<48, 8>::type MorphSliderDeltas;
    unsigned int uiLastCharacterPreset;
    bool bNeedsCustomizationUpdate;
    bool bNeedsFaceUpdate;
};

extern const NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x140caf570
void BGSChargenUtils::RandomizeFacialBoneRegions()
{
    const NiPoint3& initial = DAT_145c08da0;
    BGSCharacterMorph::Transform ktransform = {
        { initial.x, initial.y, initial.z },
        { initial.x, initial.y, initial.z },
        { initial.x, initial.y, initial.z }
    };

    TESRace* race = pTargetNPC->race;
    TESRace::FaceRelatedData* faceData = race->faceRelatedData[pTargetNPC->GetSex()];
    if (faceData && faceData->facialBoneRegions) {
        for (BGSCharacterMorph::FacialBoneRegion* region : *faceData->facialBoneRegions) {
            ktransform.translation.x = BSRandom::FloatNeg1To1();
            ktransform.translation.y = BSRandom::FloatNeg1To1();
            ktransform.translation.z = BSRandom::FloatNeg1To1();
            ktransform.rotation.x = BSRandom::FloatNeg1To1();
            ktransform.rotation.y = BSRandom::FloatNeg1To1();
            ktransform.rotation.z = BSRandom::FloatNeg1To1();
            ktransform.scale.x = ktransform.scale.y = ktransform.scale.z = BSRandom::FloatNeg1To1();
            pTargetNPC->SetFacialBoneRegionTransform(region->regionID, ktransform);
        }
    }

    pTargetNPC->AddChange(0x800);
    bNeedsFaceUpdate = true;
}
}   // namespace f4m_140caf570

// @f4 0x140caf6d0
namespace f4m_140caf6d0 {
void FUN_1405b43e0(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140caf6d0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x60));
    FUN_1405b43e0(value1);
    *reinterpret_cast<uint8_t*>((arg0 + 0x518)) = 0x1;
}
}   // namespace f4m_140caf6d0

// @f4 0x140caf700
namespace f4m_140caf700 {
// BGSChargenUtils::RandomizeFacialMorphSliders: resets the target NPC's morph sliders, then gives every slider of
// every morph group a random value and applies one random preset of each group.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMin, unsigned int auiMax);
    float FloatNeg1To1();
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
        bool operator!=(const const_iterator& r) const { return p != r.p; }
    };
    const T* QBegin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
    const_iterator begin() const { return const_iterator(QBegin()); }
    const_iterator end() const { return const_iterator(QEnd()); }
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
};

namespace BGSCharacterMorph
{
    class Group
    {
    public:
        const BSTArray<unsigned int, BSTArrayHeapAllocator>& QSliderIDs() const { return *reinterpret_cast<const BSTArray<unsigned int, BSTArrayHeapAllocator>*>(reinterpret_cast<const char*>(this) + 0x20); }
    };

    class Preset
    {
    public:
        unsigned int QID() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x1c); }
    private:
        char cBytes[0x20];
    };
}

typedef BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator> PresetArray;

// The presets of each morph group (a BSTHashMap: capacity +4, end marker +0x10, entries +0x20 of the table at +8).
class PresetMap
{
public:
    struct Entry
    {
        const BGSCharacterMorph::Group* pKey;   // 00
        PresetArray* pValue;                    // 08
        Entry* pNext;                           // 10
    };

    unsigned int QCapacity() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0xc); }
    Entry* QSentinel() const { return *reinterpret_cast<Entry* const*>(reinterpret_cast<const char*>(this) + 0x18); }
    Entry* QEntries() const { return *reinterpret_cast<Entry* const*>(reinterpret_cast<const char*>(this) + 0x28); }

    const Entry* Find(const BGSCharacterMorph::Group* apKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (QEntries())
        {
            const Entry* pEntry = &QEntries()[auiHash & (QCapacity() - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->pKey == apKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != QSentinel());
            }
        }
        return pFound;
    }

    bool GetValue(const BGSCharacterMorph::Group* apKey, PresetArray*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(apKey), 0);
        const Entry* pEntry = Find(apKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            arpValue = pEntry->pValue;
        return bFound;
    }
};

class TESNPC
{
public:
    void ResetMorphSliderValues();
    void SetMorphSliderValue(unsigned int auiID, float afValue);
};

class BGSChargenUtils
{
public:
    void RandomizeFacialMorphSliders();

    TESNPC* QTargetNPC() const { return *reinterpret_cast<TESNPC* const*>(reinterpret_cast<const char*>(this) + 0x60); }
    const BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator>& QMorphGroups() const { return *reinterpret_cast<const BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator>*>(reinterpret_cast<const char*>(this) + 0x2d8); }
    const PresetMap& QMorphPresets() const { return *reinterpret_cast<const PresetMap*>(reinterpret_cast<const char*>(this) + 0x2f0); }
    bool& QNeedsFullUpdate() { return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x518); }
};

// src: PC_PDB_2019 0x140caf700
void BGSChargenUtils::RandomizeFacialMorphSliders()
{
    QTargetNPC()->ResetMorphSliderValues();
    QNeedsFullUpdate() = true;
    typedef BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator>::const_iterator GroupIt;
    for (GroupIt itGroup = QMorphGroups().begin(), itGroupEnd = QMorphGroups().end(); itGroup != itGroupEnd; ++itGroup)
    {
        const BGSCharacterMorph::Group* pGroup = *itGroup;
        typedef BSTArray<unsigned int, BSTArrayHeapAllocator>::const_iterator SliderIt;
        for (SliderIt it = pGroup->QSliderIDs().begin(), itEnd = pGroup->QSliderIDs().end(); it != itEnd; ++it)
        {
            unsigned int uiID = *it;
            float fValue = BSRandom::FloatNeg1To1();
            QTargetNPC()->SetMorphSliderValue(uiID, fValue);
        }
        PresetArray* pPresets;
        if (QMorphPresets().GetValue(pGroup, pPresets))
        {
            unsigned int uiID = (*pPresets)[BSRandom::UnsignedInt(0, pPresets->size) - 1].QID();
            float fValue = BSRandom::FloatNeg1To1();
            QTargetNPC()->SetMorphSliderValue(uiID, fValue);
        }
    }
    QNeedsFullUpdate() = true;
}
}   // namespace f4m_140caf700

// @f4 0x140caf880
namespace f4m_140caf880 {
struct Obj {
    char m_pad_0x0[0x350];
    char* m_value;
};

int FUN_140caf880(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x40) : 0; }
}   // namespace f4m_140caf880

// @f4 0x140caf8a0
namespace f4m_140caf8a0 {
struct FUN_140caf8a0_Entry
{
    void*   value;
    uint8_t unk08[0x10];
};

struct FUN_140caf8a0_Data
{
    uint8_t              unk00[0x30];
    FUN_140caf8a0_Entry* entries; // 0x30
    uint8_t              unk38[8];
    uint32_t             count;   // 0x40
};

// Reasoned: the value of an entry of the data (0x350), none when out of range.
struct FUN_140caf8a0_Object
{
    void* FUN_140caf8a0(uint32_t index) const;

    uint8_t             unk00[0x350];
    FUN_140caf8a0_Data* data; // 0x350
};

void* FUN_140caf8a0_Object::FUN_140caf8a0(uint32_t index) const
{
    if (data && index < data->count)
        return data->entries[index].value;
    return NULL;
}
}   // namespace f4m_140caf8a0

// @f4 0x140caf8d0
namespace f4m_140caf8d0 {
__int64 FUN_1402a4780(__int64, int);

int FUN_140caf8d0(__int64 obj)
{
    __int64 ptr;
    unsigned int result;
    unsigned int value;
    unsigned int value2;
    __int64 value3;
    __int64 ptr2;
    __int64 ptr3;
    unsigned int value4;
    __int64 value5;
    unsigned int value6;
    __int64 ptr4;
    unsigned int value7;
    ptr = *(__int64*)((char*)obj + 0x350);
    result = value | -1;
    if (ptr != 0) {
        value2 = *(unsigned short*)((char*)ptr + 0x1c);
        value3 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x60) + 0x300);
        if (value3 == 0) goto done;
        ptr2 = FUN_1402a4780(value3, value2);
        if (ptr2 == 0) goto done;
        ptr3 = *(__int64*)((char*)obj + 0x350);
        value4 = *(int*)((char*)ptr2 + 0x18);
        value5 = 0;
        value6 = *(int*)((char*)ptr3 + 0x40);
        again:
        if ((unsigned int)value5 < value6) {
            ptr4 = *(__int64*)((char*)*(__int64*)((char*)ptr3 + 0x30) + (value5 + (value5 << 1)) * 8);
            if (ptr4 != 0) {
                if ((*(unsigned char*)((char*)ptr4 + 0x40) & 2) != 0) {
                    value7 = 0;
                } else {
                    value7 = *(int*)((char*)ptr4 + 0x30);
                }
                result = value7 == value4 ? (unsigned int)value5 : result;
            }
            value5 = (unsigned int)value5 + 1;
            if (result == -1) goto again;
        }
    }
    return result;
    done:
    return (unsigned int)*(int*)((char*)*(__int64*)((char*)obj + 0x350) + 0x28);
}
}   // namespace f4m_140caf8d0

// @f4 0x140caf980
namespace f4m_140caf980 {
extern void* DAT_1459d6fd0;
extern const float DAT_142c4b198;
extern const float DAT_142c48d60;

class Actor
{
public:
    char reserved[8];
};

template <class T>
class BSTArray
{
public:
    T* pData;
    void* pAllocator;
    unsigned int uiCount;
    unsigned int uiCapacity;
};

namespace BGSCharacterTint {

class Entry;

class Entries : public BSTArray<Entry*>
{
public:
    Entry* GetEntryByID(unsigned short auiID) const;
};

class Entry
{
public:
    void* pVTable;
    void* pTemplate;
    unsigned short usIDLink;
    unsigned char cTintingValue;
};

} // namespace BGSCharacterTint

void FUN_1402a4740(BSTArray<BGSCharacterTint::Entry*>* apDestination, BSTArray<BGSCharacterTint::Entry*>* apSource);

namespace BGSCharacterTint {
namespace Template {

class PaletteEntry
{
public:
    char reserved30[0x30];
    unsigned int uiValue;
    char reserved34[0xc];
    unsigned char ucFlags;
};

struct ColorValue
{
    PaletteEntry* pPaletteEntry;
    float fColor;
    unsigned int uiBlendOp;
    unsigned short usSwatchID;
    unsigned short reserved16;
};

class Palette
{
public:
    char reserved00[0x1c];
    unsigned short usPaletteID;
    char reserved1e[0x12];
    ColorValue* pColorValues;
    char reserved38[8];
    unsigned int uiColorCount;
    char reserved44[4];
};

} // namespace Template
} // namespace BGSCharacterTint

struct PlayerCharacterData
{
    char reserved[0xd00];
    BGSCharacterTint::Entries* pTintEntries;
};

extern PlayerCharacterData* volatile DAT_145aa4388;

class TESNPC
{
public:
    virtual void resize0() = 0;
    virtual void resize1() = 0;
    virtual void resize2() = 0;
    virtual void resize3() = 0;
    virtual void resize4() = 0;
    virtual void resize5() = 0;
    virtual void resize6() = 0;
    virtual void resize7() = 0;
    virtual void resize8() = 0;
    virtual void resize9() = 0;
    virtual void resize10() = 0;
    virtual void resize11() = 0;
    virtual void resize12() = 0;
    virtual void updateTintingData(unsigned int auiFlags) = 0;

    void SetTintingData(unsigned short auiID, float afValue, unsigned int auiExtra);

    char reserved08[0x2f8];
    BGSCharacterTint::Entries* pTintEntries;
    char reserved308[0x4f8];
};

void FUN_140eb8aa0();

class BGSChargenUtils
{
public:
    void SetSkinToneColorIndex(unsigned int auiIndex);

    char reserved08[0x58];
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    char reserved68[0x2e8];
    const BGSCharacterTint::Template::Palette* pSkinToneCustomizationPalette;
    char reserved358[0x1bc];
    bool bNeedsCustomizationUpdate;
    char reserved515[0x33];
};

// src: PC_PDB_2019 0x140caf980
void BGSChargenUtils::SetSkinToneColorIndex(unsigned int auiIndex)
{
    const BGSCharacterTint::Template::Palette* pPalette = pSkinToneCustomizationPalette;
    if (!pPalette || auiIndex >= pPalette->uiColorCount)
        return;

    const BGSCharacterTint::Template::PaletteEntry* pPaletteEntry = pPalette->pColorValues[auiIndex].pPaletteEntry;
    unsigned int uiExtra;
    if (pPaletteEntry && !(pPaletteEntry->ucFlags & 2))
        uiExtra = pPaletteEntry->uiValue;
    else
        uiExtra = 0;

    const unsigned short usPaletteID = pPalette->usPaletteID;

    BGSCharacterTint::Entries* pTintEntries;
    if (&rTargetActor == DAT_1459d6fd0)
        pTintEntries = DAT_145aa4388->pTintEntries;
    else
        pTintEntries = pTargetNPC->pTintEntries;

    BGSCharacterTint::Entry* pEntry = pTintEntries ? pTintEntries->GetEntryByID(usPaletteID) : 0;
    float fTintValue = pEntry ? static_cast<float>(pEntry->cTintingValue) * DAT_142c4b198 : DAT_142c48d60;

    pTargetNPC->SetTintingData(usPaletteID, fTintValue, uiExtra);

    if (&rTargetActor == DAT_1459d6fd0)
    {
        TESNPC* pNPC = pTargetNPC;
        PlayerCharacterData* pPlayerData = DAT_145aa4388;
        pNPC->pTintEntries ? FUN_1402a4740(pPlayerData->pTintEntries, pNPC->pTintEntries) : FUN_140eb8aa0();
    }

    pTargetNPC->updateTintingData(0x800);
    bNeedsCustomizationUpdate = true;
}
}   // namespace f4m_140caf980

// @f4 0x140cafaa0
namespace f4m_140cafaa0 {
namespace BGSCharacterTint {

struct Entry {
    char pad0[0x18];
    unsigned int uiTintValue;
};

namespace Template {

struct ColorValue {
    char pad0[0x30];
    unsigned int uiValue;
    char pad1[0x0C];
    unsigned char uiFlags;
};

struct PaletteColor {
    ColorValue* color;
    uint32_t parameters[4];
};

struct Palette {
    char pad0[0x1C];
    unsigned short usUniqueID;
    char pad1[0x0A];
    unsigned int uiDefaultIndex;
    char pad2[0x04];
    PaletteColor* pColorValues;
};

} // namespace Template
} // namespace BGSCharacterTint

struct TESNPC {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void AddChange(unsigned int uiFlags) = 0;

    char pad0[0x2F8];
    void* pTintingData;
};

struct PlayerCharacter {
    char pad0[0xD00];
    void* pTintingData;
};

struct BGSChargenUtils {
    char pad0[0x58];
    void* rTargetActor;
    TESNPC* pTargetNPC;
    char pad1[0x350 - 0x68];
    BGSCharacterTint::Template::Palette* pSkinToneCustomizationPalette;
    char pad2[0x514 - 0x358];
    bool bNeedsCustomizationUpdate;

    void SetSkinToneValue(float afValue);
};

extern "C" {
extern void* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;

void FUN_1402a4740(void* pDestination, void* pSource);
BGSCharacterTint::Entry* FUN_1402a4780(void* pEntries, unsigned short usUniqueID);
void FUN_1405bdd00(TESNPC* pNPC, unsigned short usUniqueID, float afValue, unsigned int uiValue);
void FUN_140eb8aa0(PlayerCharacter* pPlayer);
}

void BGSChargenUtils::SetSkinToneValue(float afValue) // src: PC_PDB_2019 0x140cafaa0
{
    if (pSkinToneCustomizationPalette != nullptr)
    {
        unsigned short usUniqueID = pSkinToneCustomizationPalette->usUniqueID;

        void* pTintingData;
        if (rTargetActor == DAT_1459d6fd0)
            pTintingData = DAT_145aa4388->pTintingData;
        else
            pTintingData = pTargetNPC->pTintingData;

        unsigned int uiTintValue;
        BGSCharacterTint::Entry* pEntry;
        if (pTintingData != nullptr && (pEntry = FUN_1402a4780(pTintingData, usUniqueID)) != nullptr)
        {
            uiTintValue = pEntry->uiTintValue;
        }
        else
        {
            BGSCharacterTint::Template::ColorValue* pColor =
                pSkinToneCustomizationPalette->pColorValues[pSkinToneCustomizationPalette->uiDefaultIndex].color;
            if ((pColor->uiFlags & 2) != 0)
                uiTintValue = 0;
            else
                uiTintValue = pColor->uiValue;
        }

        FUN_1405bdd00(pTargetNPC, usUniqueID, afValue, uiTintValue);

        if (rTargetActor == DAT_1459d6fd0)
        {
            void* pTargetTint = pTargetNPC->pTintingData;
            if (pTargetTint != nullptr)
                FUN_1402a4740(DAT_145aa4388->pTintingData, pTargetTint);
            else
                FUN_140eb8aa0(DAT_145aa4388);
        }

        pTargetNPC->AddChange(0x800);
        bNeedsCustomizationUpdate = true;
    }
}
}   // namespace f4m_140cafaa0

// @f4 0x140cafbc0
namespace f4m_140cafbc0 {
uint64_t FUN_1401b2e10(uint64_t);

uint64_t FUN_140cafbc0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x330);
    if (!(static_cast<uint32_t>(arg2) >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x320);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        return FUN_1401b2e10(value3);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140cafbc0

// @f4 0x140cafbf0
namespace f4m_140cafbf0 {
uint32_t FUN_140cafbf0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x348);
    if (!(static_cast<uint32_t>(arg2) >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x338);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x10);
        return value4;
    }
    return 0;
}
}   // namespace f4m_140cafbf0

// @f4 0x140cafc20
namespace f4m_140cafc20 {
// One element of a row: its identifier sits at +0x8.
struct TextEntry {
    uint64_t unk00;
    void* id;
};

// A row of entry pointers: the element array at +0x0, the element count at +0x10.
struct TextRow {
    TextEntry** entries;
    uint8_t unk08[8];
    uint32_t count;
};

// The table: the row array at +0x338, the row count at +0x348.
struct TextTable {
    uint8_t unk000[0x338];
    TextRow** rows;
    uint8_t unk340[8];
    uint32_t rowCount;
};
const char* FUN_1401b2e10(const void* id);

const char* FUN_140cafc20(TextTable* table, uint32_t rowIndex, uint32_t entryIndex) {
    if (rowIndex < table->rowCount) {
        TextRow* row = table->rows[rowIndex];
        if (entryIndex < row->count) {
            TextEntry* entry = row->entries[entryIndex];
            if (entry != nullptr) {
                return FUN_1401b2e10(&entry->id);
            }
        }
    }
    return nullptr;
}
}   // namespace f4m_140cafc20

// @f4 0x140cafc60
namespace f4m_140cafc60 {
uint32_t FUN_140cafc60(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x348);
    if (!(static_cast<uint32_t>(arg2) >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x338);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x10);
        if (!(static_cast<uint32_t>(arg3) >= value4)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + (static_cast<uint64_t>(static_cast<uint32_t>(arg3)) * 8));
            if (!(value6 == 0)) {
                const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value6 + 0x18);
                return value7;
            }
            return 0x1a;
        }
        return 0x1a;
    }
    return 0x1a;
}
}   // namespace f4m_140cafc60

// @f4 0x140cafca0
namespace f4m_140cafca0 {
// src: PC_PDB_2019 0x140cafca0
// Game/Misc/ChargenUtils.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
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
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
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
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey, typename Traits::hash_policy()(kKey)); }

protected:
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

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QBuffer() const { return (T*)this->data; }
    T& operator[](unsigned int uiIndex) const { return QBuffer()[uiIndex]; }
};

template <class Event>
class BSTEventSink;

// src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    BSSpinLock kLock;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> SinksA;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> PendingRegisterA;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> PendingUnregisterA;
    bool bNotifying;
};

class Actor;
class TESNPC;
class BGSColorForm;
class BGSTextureSet;
class BGSHeadPart
{
public:
    enum HeadPartType
    {
    };
};

namespace BGSCharacterMorph
{
    class Group;
    struct Preset;
}

namespace BGSCharacterTint
{
    namespace Template
    {
        class Group;
        class Entry;
        class Palette;
    }
}

namespace LooksMenuEvent
{
    enum EventType
    {
    };
}

struct ChargenCharacterUpdateEvent;

// Members after FacePartCustomizationGroupEntriesA are not modelled.
class BGSChargenUtils : public BSTEventSource<ChargenCharacterUpdateEvent>
{
public:
    struct AxisRemappingData;

    unsigned int GetFacePartCustomizationGroupIndexFromBoneRegion(unsigned int aRegionID) const;

    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*, BSTArrayHeapAllocator>* pCharacterPresetsA;
    BSTArray<BGSColorForm*, BSTArrayHeapAllocator> HairColorsA;
    const BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>* pComplexionsA;
    BSTArray<BGSHeadPart*, BSTArrayHeapAllocator> HeadPartsA[10];
    BSTHashMap<unsigned int, AxisRemappingData, BSTDefaultScatterTable> FacialBoneRegionAxisRemapping;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> TextureValueToFacialBoneRegionMap;
    BSTHashMap<unsigned int, int, BSTDefaultScatterTable> SliderAxisMapping;
    BSTHashMap<unsigned int, const BGSCharacterMorph::Group*, BSTDefaultScatterTable> RegionIDToMorphGroupMap;
    BSTHashMap<unsigned int, const BGSCharacterTint::Template::Group*, BSTDefaultScatterTable> RegionIDToTintGroupMap;
    BSTHashMap<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable> HeadPartTypeToRegionIDMap;
    BSTHashMap<unsigned int, LooksMenuEvent::EventType, BSTDefaultScatterTable> RegionIDToEventTypeMap;
    BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator> MorphGroupsA;
    BSTHashMap<const BGSCharacterMorph::Group*, BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>*, BSTDefaultScatterTable> MorphPresets;
    BSTArray<const BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator> FacePartCustomizationGroupsA;
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator> FacePartCustomizationGroupEntriesA;
};

unsigned int BGSChargenUtils::GetFacePartCustomizationGroupIndexFromBoneRegion(unsigned int aRegionID) const
{
    const BGSCharacterTint::Template::Group* pGroup = 0;
    RegionIDToTintGroupMap.GetValue(aRegionID, pGroup);
    unsigned int uiIndex = 0xFFFFFFFF;
    for (unsigned int i = 0; i < FacePartCustomizationGroupsA.size && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (FacePartCustomizationGroupsA[i] == pGroup)
            uiIndex = i;
    }
    return uiIndex;
}
}   // namespace f4m_140cafca0

// @f4 0x140cafd70
namespace f4m_140cafd70 {
// A refcounted element with a virtual value accessor.  src: reasoned name
class Element
{
public:
    virtual void Slot0();          // 0x00
    virtual float GetValue();      // 0x08

    uint8_t m_auUnk008[0x14];      // 0x08
    uint16_t m_uiAt1C;             // 0x1c
};

// One level of the element array.  src: reasoned name
struct ElementLevel
{
    Element** m_apElements;        // 0x00
    uint8_t m_auUnk008[8];         // 0x08
    uint32_t m_uiCount;            // 0x10
};

// The inner object with the lookup table at 0x300.  src: reasoned name
struct InnerObject
{
    uint8_t m_auUnk000[0x300];
    void* m_pTable;                // 0x300
};

// The outer object with the levels and the inner pointer.  src: reasoned name
struct OuterObject
{
    uint8_t m_auUnk000[0x60];
    InnerObject* m_pInner;         // 0x60
    uint8_t m_auUnk068[0x2d0];
    ElementLevel** m_apLevels;     // 0x338
    uint8_t m_auUnk340[8];         // 0x340
    uint32_t m_uiLevelCount;       // 0x348
};

// Looks up a record by the element's word key.  src: reasoned name
extern "C" void* FUN_1402a4780(void* pTable, uint16_t uiKey);

// The scale applied to the looked-up byte.  src: reasoned name
extern "C" float DAT_142c4b198;

// Returns the element's scaled value or its virtual fallback.  src: reasoned name
float FUN_140cafd70(OuterObject* pOuter, uint32_t iLevel, uint32_t iIndex)
{
    if (iLevel >= pOuter->m_uiLevelCount ||
        iIndex >= pOuter->m_apLevels[iLevel]->m_uiCount)
        return 0.0f;

    ElementLevel* pLevel = pOuter->m_apLevels[iLevel];
    Element* pElement = pLevel->m_apElements[iIndex];
    if (pElement != NULL)
    {
        void* pTable = pOuter->m_pInner->m_pTable;
        if (pTable != NULL)
        {
            void* pRecord = FUN_1402a4780(pTable, pElement->m_uiAt1C);
            if (pRecord != NULL)
                return (float)*(uint8_t*)((char*)pRecord + 0x12) * DAT_142c4b198;
        }

        return pElement->GetValue();
    }
    return 0.0f;
}
}   // namespace f4m_140cafd70

// @f4 0x140cafe10
namespace f4m_140cafe10 {
// src: PC_PDB_2019 0x140cafe10

namespace BGSCharacterTint {

enum EntryType { EntryType_Unknown = 0, EntryType_Value = 1 };
enum EntrySlot { EntrySlot_Unknown = 0 };

class Entry {
public:
    char pad0[0x18];
    unsigned int value;
    unsigned short id;
};

class Entries {
public:
    Entry* GetEntryByID(unsigned short) const;
};

EntryType GetEntryType(EntrySlot);

} // namespace BGSCharacterTint

struct ValueItem {
    char pad0[0x30];
    unsigned int value;
    char pad1[0x0c];
    unsigned int flags;
};

struct CustomizationEntry {
    char pad0[0x18];
    BGSCharacterTint::EntrySlot slot;
    unsigned short id;
    char pad2[0x0a];
    unsigned int arrayIndex;
    ValueItem** values;
    char pad3[0x08];
    unsigned int flags;
};

class TESNPC {
public:
    char pad0[0x300];
    BGSCharacterTint::Entries* tintEntries;
    void SetTintingData(unsigned short, float, unsigned int);
};

class Actor {
public:
    TESNPC* GetNPC() const;
};

class PlayerCharacter : public Actor {
public:
    void SetTintingData(unsigned short, float, unsigned int);
};

extern "C" PlayerCharacter* DAT_145aa4388;

struct GroupArray {
    void* data;
    char pad0[8];
    unsigned int size;
};

class BGSChargenUtils {
    char pad0[0x60];
    TESNPC* pTargetNPC;
    char pad1[0x2d0];
    GroupArray** pGroups;
    char pad2[8];
    unsigned int groupCount;
    char pad3[0x1c8];
    bool bNeedsFaceUpdate;
public:
    void SetFacePartCustomizationEntryValue(unsigned int auiGroupIndex,
        unsigned int auiEntryIndex, float afValue);
};

void BGSChargenUtils::SetFacePartCustomizationEntryValue(unsigned int auiGroupIndex,
    unsigned int auiEntryIndex, float afValue)
{
    if (auiGroupIndex >= groupCount)
        return;

    GroupArray* group = pGroups[auiGroupIndex];
    if (auiEntryIndex >= group->size)
        return;

    CustomizationEntry* entry = ((CustomizationEntry**)group->data)[auiEntryIndex];
    if (!entry)
        return;

    BGSCharacterTint::Entries* entries = pTargetNPC->tintEntries;
    BGSCharacterTint::Entry* tintEntry;
    if (entries)
        tintEntry = entries->GetEntryByID(entry->id);
    else
        tintEntry = 0;

    unsigned int value = 0xffffffff;
    if (BGSCharacterTint::GetEntryType(entry->slot) == BGSCharacterTint::EntryType_Value
        && afValue > 0.0f) {
        if (tintEntry)
            value = tintEntry->value;
        else if (entry->flags) {
            size_t index = entry->arrayIndex;
            ValueItem* item = entry->values[index * 3];
            if (item->flags & 2)
                value = 0;
            else
                value = item->value;
        }
    }

    if (DAT_145aa4388->GetNPC() == pTargetNPC)
        DAT_145aa4388->SetTintingData(entry->id, afValue, value);
    pTargetNPC->SetTintingData(entry->id, afValue, value);

    void** vtable = *(void***)pTargetNPC;
    ((void (*)(TESNPC*, unsigned int))vtable[13])(pTargetNPC, 0x800);
    bNeedsFaceUpdate = true;
}
}   // namespace f4m_140cafe10

// @f4 0x140caff40
namespace f4m_140caff40 {
class Actor;
class BGSColorForm;
class BGSHeadPart;
class BGSTextureSet;
class TESFile;
class TESForm;
class TESNPC;
struct ChargenCharacterUpdateEvent;

namespace BSStreamer
{
    class ScrapStreamer;
}

namespace BGSCharacterMorph
{
    struct Group;
}

namespace BGSCharacterTint
{
    class Entries;
    class Entry;

    enum EntrySlot
    {
        Slot_Masks_Start = 0,
        Slot_ForeheadMask = 0,
        Slot_EyesMask = 1,
        Slot_NoseMask = 2,
        Slot_EarsMask = 3,
        Slot_CheeksMask = 4,
        Slot_MouthMask = 5,
        Slot_NeckMask = 6,
        Slot_Palettes_Start = 7,
        Slot_LipColor = 7,
        Slot_CheekColor = 8,
        Slot_Eyeliner = 9,
        Slot_EyeSocketUpper = 10,
        Slot_EyeSocketLower = 11,
        Slot_SkinTone = 12,
        Slot_Paint = 13,
        Slot_Laugh_Lines = 14,
        Slot_Cheek_Color_Lower = 15,
        Slot_Nose = 0x10,
        Slot_Chin = 0x11,
        Slot_Neck = 0x12,
        Slot_Forehead = 0x13,
        Slot_Dirt = 0x14,
        Slot_Textures_Start = 0x15,
        Slot_Scars = 0x15,
        Slot_FaceDetail = 0x16,
        Slot_Brow = 0x17,
        Slot_Wrinkles = 0x18,
        Slot_Beard = 0x19,
        Slot_Count = 0x1a
    };

    namespace Template
    {
        class Entry;
        class Group;
        class Palette;
    }

    class Entry
    {
    public:
        virtual ~Entry();
        virtual bool GetIsIdentical(const Entry& arOther) const;
        virtual void CopyData(const Entry& arCopy);
        virtual void SetFromTemplateDefault(const Template::Entry& arEntry);
        virtual bool GetMatchesTemplateDefault(const Entry& arEntry) const;
        virtual unsigned int GetType() const = 0;
        virtual void LoadFromImpl(BSStreamer::ScrapStreamer& arStreamer);

        float GetValue() const { return cTintingValue * 0.01f; }

        Template::Entry* pTemplate;
        const unsigned short usIDLink;
        unsigned char cTintingValue;
        unsigned char pad13[0x5];
    };

    class Entries
    {
    public:
        Entry* GetEntryByID(unsigned short ausID) const;

        BSTArray<Entry*, BSTArrayHeapAllocator> EntriesA;
    };

    namespace Template
    {
        class Entry
        {
        public:
            virtual ~Entry();
            virtual float GetDefaultValue() const;
            virtual void InitItem(TESForm* apOwner);
            virtual void CopyData(const Entry& arCopy);
            virtual void LoadImpl(TESFile* apFile) = 0;

            unsigned short QID() const { return usUniqueID; }

            void* pNameData;
            void* pChargenConditions;
            BGSCharacterTint::EntrySlot eSlot;
            const unsigned short usUniqueID;
            unsigned char cFlags;
            unsigned char pad1F;
        };
    }
}

class TESNPC
{
public:
    uint64_t unk000[0x60];
    BGSCharacterTint::Entries* pTintingData;
};

class BGSChargenUtils : public BSTEventSource<ChargenCharacterUpdateEvent>
{
public:
    unsigned int GetFacePartCustomizationEntryCount(unsigned int auiGroupIndex) const
    {
        unsigned int uiEntryCount = 0;
        if (auiGroupIndex < FacePartCustomizationGroupEntriesA.size)
        {
            const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* const* ppGroups =
                static_cast<const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* const*>(
                    FacePartCustomizationGroupEntriesA.data);
            uiEntryCount = ppGroups[auiGroupIndex]->size;
        }
        return uiEntryCount;
    }

    bool GetFacePartCustomizationTemplateEntry(
        unsigned int auiGroupIndex,
        unsigned int auiEntryIndex,
        const BGSCharacterTint::Template::Entry*& arpOut) const
    {
        if (auiGroupIndex < FacePartCustomizationGroupEntriesA.size)
        {
            const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* const* ppGroups =
                static_cast<const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* const*>(
                    FacePartCustomizationGroupEntriesA.data);
            const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* pEntries =
                ppGroups[auiGroupIndex];
            if (auiEntryIndex < pEntries->size)
            {
                const BGSCharacterTint::Template::Entry* const* ppEntries =
                    static_cast<const BGSCharacterTint::Template::Entry* const*>(pEntries->data);
                arpOut = ppEntries[auiEntryIndex];
                return arpOut != 0;
            }
        }
        return false;
    }

    unsigned int GetActiveFacePartCustomizationEntry(unsigned int aGroupIndex);

    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*, BSTArrayHeapAllocator>* pCharacterPresetsA;
    BSTArray<BGSColorForm*, BSTArrayHeapAllocator> HairColorsA;
    const BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>* pComplexionsA;
    BSTArray<BGSHeadPart*, BSTArrayHeapAllocator> HeadPartsA[10];
    uint64_t FacialBoneRegionAxisRemapping[6];
    uint64_t TextureValueToFacialBoneRegionMap[6];
    uint64_t SliderAxisMapping[6];
    uint64_t RegionIDToMorphGroupMap[6];
    uint64_t RegionIDToTintGroupMap[6];
    uint64_t HeadPartTypeToRegionIDMap[6];
    uint64_t RegionIDToEventTypeMap[6];
    BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator> MorphGroupsA;
    uint64_t MorphPresets[6];
    BSTArray<const BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator> FacePartCustomizationGroupsA;
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
        FacePartCustomizationGroupEntriesA;
    const BGSCharacterTint::Template::Palette* pSkinToneCustomizationPalette;
    BSTArray<const BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator> FaceExtraGroupsA;
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
        FaceExtraEntriesA;
    unsigned int uiTempFaceExtra;
    uint64_t kUndoData[14];
    uint64_t kSaveData[14];
    uint64_t DetailUndoData[14];
    uint64_t MorphSliderDeltas[6];
    unsigned int uiLastCharacterPreset;
    bool bNeedsCustomizationUpdate;
    bool bNeedsFaceUpdate;
    bool bNeedsBodyUpdate;
    bool bNeedsMorphUpdate;
    bool bNeedsFullUpdate;
    bool bPlayableOnly;
    uint64_t CharacterCustomizationTextureArraysHandles[4];
    void* spCustomizationData;
};

// src: PC_PDB_2019 0x140caff40
unsigned int BGSChargenUtils::GetActiveFacePartCustomizationEntry(unsigned int aGroupIndex)
{
    unsigned int uiActiveIndex = 0xffffffff;
    unsigned int uiResultIndex = 0xffffffff;
    unsigned int uiEntryCount = GetFacePartCustomizationEntryCount(aGroupIndex);
    for (unsigned int uiIndex = 0; uiIndex < uiEntryCount && uiActiveIndex == 0xffffffff; ++uiIndex)
    {
        const BGSCharacterTint::Template::Entry* pEntry = 0;
        if (GetFacePartCustomizationTemplateEntry(aGroupIndex, uiIndex, pEntry))
        {
            BGSCharacterTint::Entries* pTints = pTargetNPC->pTintingData;
            BGSCharacterTint::Entry* pTintEntry = pTints ? pTints->GetEntryByID(pEntry->QID()) : 0;
            if (pTintEntry && pTintEntry->GetValue() > 0.0f)
                uiActiveIndex = uiIndex;
            else if (pEntry->GetDefaultValue() > 0.0f)
                uiResultIndex = uiIndex;
        }
    }
    return uiActiveIndex < 0xffffffff ? uiActiveIndex : uiResultIndex;
}
}   // namespace f4m_140caff40
