// src/f4staging/f4blk_140ca0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <type_traits>
#include <new>

// @f4 0x140cae6b0
namespace f4m_140cae6b0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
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

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const Key& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<const BSFixedString&>
{
    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return uiCRC;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue,
                            const typename Traits::key_type& aKey) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const typename Traits::key_type& aKey,
               const typename Traits::value_type& aValue, PreviousValueFunctor& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    bool GetAtImpl(const typename Traits::key_type& aKey, typename Traits::value_type& arValue) const
    {
        const typename Traits::entry_type* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    bool SetAtImpl(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        const unsigned int uiHash = this->Hash(aKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kPrevious;
        while (!BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, aKey, aValue, kPrevious))
            Rehash();
        return true;
    }

    typename Traits::entry_type* pTable;

private:
    void Rehash();
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapTraits<Key, Value, Table<Key, Value> >, public Table<Key, Value>
{
public:
    bool GetAt(const Key& aKey, Value& arValue) const { return this->GetAtImpl(aKey, arValue); }
    bool SetAt(const Key& aKey, const Value& aValue) { return this->SetAtImpl(aKey, aValue); }
};

namespace BGSCharacterMorph
{
    enum Axis
    {
    };

    class FacialBoneRegion;
    struct Slider;
}

class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int auiRegionID) const;
    BGSCharacterMorph::Slider* GetMorphSlider(unsigned int auiSliderID) const;
};

// src: PC_PDB_2019 (TESNPC: the race from TESRaceForm at 0x1b8; the members this function uses)
class TESNPC : public TESForm
{
public:
    float GetMorphSliderValue(unsigned int auiSliderID) const;
    void SetMorphSliderValue(unsigned int auiSliderID, float afValue);
    // src: reasoned name (the race from the NPC's race form component)
    TESRace* GetRace() const { return pRace; }

    uint8_t pad_020[0x1b8 - 0x20];   // the actor-base components before TESRaceForm's race
    TESRace* pRace;                   // 0x1b8
};

namespace BGSCharacterMorph
{
    class FacialBoneRegion
    {
    public:
        uint8_t unknown000[0x70];   // the region's transforms, not used here
        BSTArray<unsigned int, BSTArrayHeapAllocator> AssociatedMorphSlidersA;   // 0x70
    };

    // src: PC_PDB_2019 (Slider: the two morph names first)
    struct Slider
    {
        BSFixedString pMorphNamesA[2];
    };
}

class Actor;

class BGSChargenUtils
{
public:
    void SetFacialBoneRegionSliderValue(unsigned int auiRegionID, BGSCharacterMorph::Axis aeAxis, float afValue);

    uint8_t unknown000[0x58];   // BSTEventSource<ChargenCharacterUpdateEvent>
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    uint8_t unknown068[0x1e8 - 0x68];
    BSTHashMap<unsigned int, int, BSTDefaultScatterTable> SliderAxisMapping;
    uint8_t unknown218[0x4e0 - 0x218];
    BSTHashMap<const BSFixedString&, float, BSTDefaultScatterTable> MorphSliderDeltas;
    unsigned int uiLastCharacterPreset;
    bool bNeedsCustomizationUpdate;
    bool bNeedsFaceUpdate;
    bool bNeedsBodyUpdate;
    bool bNeedsMorphUpdate;
};

// src: PC_PDB_2019 0x140cae6b0
void BGSChargenUtils::SetFacialBoneRegionSliderValue(unsigned int auiRegionID, BGSCharacterMorph::Axis aeAxis,
                                                     float afValue)
{
    const BGSCharacterMorph::FacialBoneRegion* pRegion = pTargetNPC->GetRace()->GetFacialBoneRegion(auiRegionID);
    unsigned int uiCount;
    if (!pRegion || (uiCount = pRegion->AssociatedMorphSlidersA.QSize()) == 0)
        return;

    bool bInverted = false;
    int iAxis = 0;
    unsigned int uiSliderID = 0xFFFFFFFF;
    const unsigned int* pIDs = pRegion->AssociatedMorphSlidersA.QBuffer();
    const unsigned int* pEnd = pIDs + uiCount;
    // Q14: the walk uses the array's iterator against a plain end pointer (as the verified GetFacialBoneRegionSliderValue 0x140cae550)
    for (BSTArray<unsigned int, BSTArrayHeapAllocator>::const_iterator it(pIDs); it.p != pEnd; ++it)
    {
        unsigned int uiID = *it;
        if (SliderAxisMapping.GetAt(uiID, iAxis))
        {
            if (iAxis == aeAxis + 1)
            {
                uiSliderID = uiID;
                break;
            }
            if (iAxis == -1 - aeAxis)
            {
                bInverted = true;
                uiSliderID = uiID;
                break;
            }
        }
    }
    if (!iAxis)
        return;

    float fOldValue = pTargetNPC->GetMorphSliderValue(uiSliderID);
    if (bInverted)
        afValue = -afValue;
    if (fOldValue == afValue)
        return;

    BGSCharacterMorph::Slider* pSlider = pTargetNPC->GetRace()->GetMorphSlider(uiSliderID);
    float leftDelta = 0.0f;
    float rightDelta = 0.0f;
    if (fOldValue < 0.0f)
        leftDelta = afValue < 0.0f ? fOldValue - afValue : fOldValue;
    else if (afValue < 0.0f)
        leftDelta = -afValue;
    if (fOldValue > 0.0f)
        rightDelta = afValue <= 0.0f ? -fOldValue : afValue - fOldValue;
    else if (afValue > 0.0f)
        rightDelta = afValue;
    const float rightValue = rightDelta;  // Q14: copy of rightDelta for its test, kept for the bytes (the PDB lists no such local)
    if ((leftDelta < 0.0f ? -leftDelta : leftDelta) > 0.0f)
        MorphSliderDeltas.SetAt(pSlider->pMorphNamesA[0], leftDelta);
    if ((rightValue < 0.0f ? -rightValue : rightValue) > 0.0f)
        MorphSliderDeltas.SetAt(pSlider->pMorphNamesA[1], rightDelta);

    pTargetNPC->SetMorphSliderValue(uiSliderID, afValue);
    pTargetNPC->AddChange(0x800);
    bNeedsMorphUpdate = true;
}
}   // namespace f4m_140cae6b0

// @f4 0x140caebe0
namespace f4m_140caebe0 {
class TESNPC {
public:
    float GetMorphSliderValue(unsigned int sliderID) const;
};

struct Owner_140caf370;
void* ScatterTableFindValue_140caf370(Owner_140caf370* owner, unsigned int regionID);

namespace BSCRC32 {
void GenerateCRC(unsigned int& result, uint64_t value, unsigned int seed);
}

struct FacialMorphPreset {
    char presetData[0x1c];
    unsigned int sliderID;
};

class FacialMorphPresetArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const FacialMorphPreset& operator[](size_t index) const
    {
        return static_cast<const FacialMorphPreset*>(data)[index];
    }
};

class FacialMorphPresetTable {
    struct Entry {
        const void* region;
        const FacialMorphPresetArray* presets;
        const Entry* next;
    };

public:
    bool GetAt(const void* region, const FacialMorphPresetArray*& presets) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(region), 0);
        const Entry* entry = FindEntry(hash, region);
        const bool found = entry != 0;
        if (found)
            presets = entry->presets;
        return found;
    }

private:
    const Entry* FindEntry(unsigned int hash, const void* region) const
    {
        const Entry* result = 0;
        if (entries) {
            const Entry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->region == region) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return result;
    }

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    char allocatorData[8];
    const Entry* entries;
};

class BGSChargenUtils {
public:
    float GetFacialMorphPresetValue(unsigned int regionID, unsigned int& activePreset) const;

private:
    const void* FindRegion(unsigned int regionID) const
    {
        return ScatterTableFindValue_140caf370(reinterpret_cast<Owner_140caf370*>(
                                                     const_cast<BGSChargenUtils*>(this)),
                                                 regionID);
    }

    char characterData[0x60];
    const TESNPC* npc;
    char regionData[0x290];
    FacialMorphPresetTable facialMorphPresets;
};

// src: PC_PDB_2019 0x140caebe0
float BGSChargenUtils::GetFacialMorphPresetValue(unsigned int regionID, unsigned int& activePreset) const
{
    activePreset = 0;
    float value = 0.0f;
    const void* region = FindRegion(regionID);
    if (region) {
        const FacialMorphPresetArray* presets;
        if (facialMorphPresets.GetAt(region, presets)) {
            const unsigned int count = presets->size;
            for (unsigned int index = 0; index < count; ++index) {
                const unsigned int sliderID = (*presets)[index].sliderID;
                value = npc->GetMorphSliderValue(sliderID);
                if (value != 0.0f) {
                    activePreset = index;
                    break;
                }
            }
        }
    }
    return value;
}
}   // namespace f4m_140caebe0

// @f4 0x140caed00
namespace f4m_140caed00 {
inline bool operator==(const BSFixedString &a, const BSFixedString &b) { return a.pData == b.pData; }
class BGSTextureSet;
namespace BGSCharacterMorph {
struct Group;
struct Preset {
    const char *name;
    BSFixedString morph;
    BGSTextureSet *textureSet;
    signed char flags;
    unsigned id;
};
} // namespace BGSCharacterMorph

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
extern void FUN_140cba1d0(void *);
inline unsigned __int64 KeyValue(const BGSCharacterMorph::Group *group) { return (unsigned __int64)group; }
inline unsigned __int64 KeyValue(const BSFixedString &key) { return (unsigned __int64)key.pData; }
struct NoOpPreviousValueFunctor {};
template <class K, class V> struct ScatterKernel {
    struct Entry {
        K key;
        V value;
        Entry *next;
        Entry(K k, const V &v, Entry *n) : key(k), value(v), next(n) {}
    };
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    typedef typename std::remove_reference<K>::type Key;
    static unsigned Hash(const Key &key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, KeyValue(key), 0);
        return hash;
    }
    __forceinline Entry *Find(const Key &key) const {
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
    __forceinline bool GetAt(const Key &key, V &out) const {
        Entry *found = Find(key);
        bool hit = found != 0;
        if (hit)
            out = found->value;
        return hit;
    }
    __forceinline bool Lookup(const Key &key, V &out) const {
        Entry *found = Find(key);
        Entry *result = 0;
        if (found)
            result = found;
        bool hit = result != 0;
        if (hit)
            out = result->value;
        return hit;
    }
    void SetAt(const Key &key, const V &value);
};

typedef ScatterKernel<const BSFixedString &, float> SliderKernel;
typedef SliderKernel::Entry SliderEntry;
extern SliderEntry *FUN_140cb9700(SliderKernel *, SliderEntry *);

// The kernel is the first argument, followed by its entry array.
// @f4-second-body 0x140cb51c0
bool FUN_140cb51c0(SliderKernel *self, SliderEntry *apTable, unsigned auiHashValue, const BSFixedString &aKey,
                   const float &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler) {
    bool result = false;
    if (apTable) {
        SliderEntry *bucket = &apTable[auiHashValue & (self->capacity - 1)];
        if (!bucket->next) {
            new (bucket) SliderEntry(aKey, aValue, self->sentinel);
            --self->freeCount;
            result = true;
        } else {
            SliderEntry *entry = bucket;
            do {
                if (entry->key == aKey) {
                    entry->value = aValue;
                    result = true;
                    // A hit skips insertion.
                    goto done;
                }
                entry = entry->next;
            } while (entry != self->sentinel);
            SliderEntry *freeEntry = FUN_140cb9700(self, apTable);
            if (freeEntry) {
                SliderEntry *home = &apTable[SliderKernel::Hash(bucket->key) & (self->capacity - 1)];
                if (bucket == home) {
                    new (freeEntry) SliderEntry(aKey, aValue, bucket->next);
                    bucket->next = freeEntry;
                } else {
                    while (home->next != bucket)
                        home = home->next;
                    memcpy_s(freeEntry, sizeof(SliderEntry), bucket, sizeof(SliderEntry));
                    home->next = freeEntry;
                    new (bucket) SliderEntry(aKey, aValue, self->sentinel);
                }
                result = true;
            } else
                result = false;
        }
    }
done:
    return result;
}

template <class K, class V> __forceinline void ScatterKernel<K, V>::SetAt(const Key &key, const V &value) {
    unsigned hashValue = Hash(key);
    NoOpPreviousValueFunctor previous;
    while (!FUN_140cb51c0(this, entries, hashValue, key, value, previous))
        FUN_140cba1d0(this);
}
template <class K, class V> struct ScatterMap {
    void *tableState;
    ScatterKernel<K, V> kernel;
};
class TESNPC {
  public:
    struct Operations {
        void *formOperations[13];
        void (*addChange)(TESNPC *, unsigned);
    } *methods;
    float GetMorphSliderValue(unsigned) const;
    void SetMorphSliderValue(unsigned, float);
};
class BGSChargenUtils {
  public:
    char updateAndActor[0x60];
    TESNPC *pTargetNPC;
    char regionsAndGroups[0x2f0 - 0x68];
    typedef BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator> PresetArray;
    ScatterMap<const BGSCharacterMorph::Group *, PresetArray *> MorphPresets;
    char customizationAndUndo[0x4e0 - 0x320];
    ScatterMap<const BSFixedString &, float> MorphSliderDeltas;
    unsigned uiLastCharacterPreset;
    bool bNeedsCustomizationUpdate, bNeedsFaceUpdate, bNeedsBodyUpdate, bNeedsMorphUpdate;
    const BGSCharacterMorph::Group *GetMorphGroupFromBoneRegion(unsigned) const;
    void SetFacialMorphPresetValue(unsigned, unsigned, float);
};

// The region lookup passes the object as the first argument.
// @f4-second-body 0x140caebe0
float FUN_140caebe0(const BGSChargenUtils *self, unsigned auiRegionID, unsigned &aruiActivePresetIndex) {
    using namespace BGSCharacterMorph;
    float result = 0;
    aruiActivePresetIndex = 0;
    const Group *group = self->GetMorphGroupFromBoneRegion(auiRegionID);
    if (group) {
        BGSChargenUtils::PresetArray *presets;
        if (self->MorphPresets.kernel.GetAt(group, presets)) {
            unsigned count = presets->size;
            for (unsigned index = 0; index < count; ++index) {
                result =
                    self->pTargetNPC->GetMorphSliderValue(static_cast<Preset *>(presets->data)[index].id);
                if (result != 0.0f) {
                    aruiActivePresetIndex = index;
                    break;
                }
            }
        }
    }
    return result;
}

// src: PC_PDB_2019 0x140caed00
void BGSChargenUtils::SetFacialMorphPresetValue(unsigned auiRegionID, unsigned auiPresetIndex,
                                                float afValue) {
    using namespace BGSCharacterMorph;
    const Group *group = GetMorphGroupFromBoneRegion(auiRegionID);
    if (!group)
        return;
    PresetArray *presets;
    if (!MorphPresets.kernel.GetAt(group, presets) || auiPresetIndex > presets->size)
        return;
    unsigned activePresetIndex = 0;
    float oldValue = FUN_140caebe0(this, auiRegionID, activePresetIndex);
    Preset *active = static_cast<Preset *>(presets->data) + activePresetIndex;
    float fvalue;
    if (auiPresetIndex == activePresetIndex) {
        if (!auiPresetIndex || afValue == oldValue)
            return;
        fvalue = 0;
        MorphSliderDeltas.kernel.Lookup(active->morph, fvalue);
        fvalue += (afValue - oldValue);
        MorphSliderDeltas.kernel.SetAt(active->morph, fvalue);
        pTargetNPC->SetMorphSliderValue(active->id, afValue);
        pTargetNPC->methods->addChange(pTargetNPC, 0x800);
        bNeedsMorphUpdate = true;
        bNeedsCustomizationUpdate = true;
    } else {
        Preset *selected = static_cast<Preset *>(presets->data) + auiPresetIndex;
        if (active) {
            fvalue = 0;
            MorphSliderDeltas.kernel.Lookup(active->morph, fvalue);
            fvalue -= oldValue;
            MorphSliderDeltas.kernel.SetAt(active->morph, fvalue);
            pTargetNPC->SetMorphSliderValue(active->id, 0.0f);
            pTargetNPC->methods->addChange(pTargetNPC, 0x800);
        }
        if (selected) {
            fvalue = 0;
            MorphSliderDeltas.kernel.Lookup(selected->morph, fvalue);
            fvalue += afValue;
            MorphSliderDeltas.kernel.SetAt(selected->morph, fvalue);
            pTargetNPC->SetMorphSliderValue(selected->id, afValue);
            pTargetNPC->methods->addChange(pTargetNPC, 0x800);
        }
        bNeedsMorphUpdate = true;
        bNeedsCustomizationUpdate = !active || !selected || active->textureSet != selected->textureSet;
    }
}
}   // namespace f4m_140caed00
