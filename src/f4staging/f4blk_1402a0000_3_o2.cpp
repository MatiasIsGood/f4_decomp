// src/f4staging/f4blk_1402a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>

// @f4 0x1402a3300
namespace f4m_1402a3300 {
// src: PC_PDB_2019 0x1402a3300

namespace BGSCharacterMorph
{

struct Transform
{
    NiPoint3 kPosition;
    NiPoint3 kRotation;
    NiPoint3 kScale;
};

struct TransformMinMax
{
    Transform Minima;
    Transform Maxima;

    void CalcWeightedTransform(Transform& arResult, Transform const& arWeights, float aIntensity) const;
};

}

extern "C"
{

    extern const float DAT_1436dfcd8;  // DEG_TO_RAD
}

static inline void ScaleRad(NiPoint3& p, float f) throw()
{
    p.x = p.x * f;
    p.y = p.y * f;
    p.z = p.z * f;
}

// A positive weight selects the maximum, otherwise the minimum is used with
// its sign flipped.
static inline float Weighted(float aWeight, float aMin, float aMax)
{
    if (aWeight > 0.0f)
        return aWeight * aMax;
    return -(aWeight * aMin);
}

void BGSCharacterMorph::TransformMinMax::CalcWeightedTransform(BGSCharacterMorph::Transform& arResult, BGSCharacterMorph::Transform const& arWeights, float aIntensity) const
{
    arResult.kPosition.x = Weighted(arWeights.kPosition.x, Minima.kPosition.x, Maxima.kPosition.x) * aIntensity;
    arResult.kPosition.y = Weighted(arWeights.kPosition.y, Minima.kPosition.y, Maxima.kPosition.y) * aIntensity;
    arResult.kPosition.z = Weighted(arWeights.kPosition.z, Minima.kPosition.z, Maxima.kPosition.z) * aIntensity;

    arResult.kRotation.x = Weighted(arWeights.kRotation.x, Minima.kRotation.x, Maxima.kRotation.x) * aIntensity;
    arResult.kRotation.y = Weighted(arWeights.kRotation.y, Minima.kRotation.y, Maxima.kRotation.y) * aIntensity;
    float rotationZ = Weighted(arWeights.kRotation.z, Minima.kRotation.z, Maxima.kRotation.z);
    float degreesToRadians = DAT_1436dfcd8;
    arResult.kRotation.z = rotationZ * aIntensity;

    ScaleRad(arResult.kRotation, degreesToRadians);

    arResult.kScale.x = Weighted(arWeights.kScale.x, Minima.kScale.x, Maxima.kScale.x) * aIntensity;
    arResult.kScale.y = Weighted(arWeights.kScale.x, Minima.kScale.y, Maxima.kScale.y) * aIntensity;
    arResult.kScale.z = Weighted(arWeights.kScale.x, Minima.kScale.z, Maxima.kScale.z) * aIntensity;
}
}   // namespace f4m_1402a3300

// @f4 0x1402a35e0
namespace f4m_1402a35e0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::TransformMinMax: the minimum and maximum transforms, nine floats each)
    struct TransformMinMax
    {
        float fMin[9];   // 0x00
        float fMax[9];   // 0x24
    };
}

// A hash map: 24-byte entries (key, value, next); a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Visits the entries until the functor stops.
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        iterator it = begin();
        const iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->kKey, it->kValue);
        return eResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
    unsigned __int64 uiPad18;   // 0x18
    Entry* pEntries;            // 0x20
};

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion: its bones at 0x48; layout from its use)
    class FacialBoneRegion
    {
    public:
        unsigned int GetEffectiveAxes() const;

        char cData00[0x40];
        unsigned __int64 uiMapPad40;                                  // 0x40 (the map's first 8 bytes)
        BSTHashMap<BSFixedString, TransformMinMax*> BoneMinMaxMap;    // 0x48 (the map's scatter table; the PDB map starts at 0x40)
    };

    namespace
    {
        // The captures of the lambda that adds the axes each bone moves to the result.
        struct AxesCollector;
    }
}

// The body of that lambda (the game's lambda operator()), compiled as its own function: marks each axis that the
// minimum or the maximum moves.
static BSContainer::ForEachResult FUN_1402a3730(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax);

namespace BGSCharacterMorph
{
    namespace
    {
        struct AxesCollector
        {
            BSContainer::ForEachResult operator()(const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax) const
            {
                return FUN_1402a3730(this, arBoneName, apMinMax);
            }

            unsigned int* puiAxes;
        };
    }
}

static BSContainer::ForEachResult FUN_1402a3730(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax)
{
    if (apMinMax)
    {
        if (apMinMax->fMin[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMax[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMin[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMax[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMin[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMax[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMin[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMax[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMin[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMax[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMin[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMax[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMin[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMax[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMin[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMax[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMin[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
        if (apMinMax->fMax[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
    }
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x1402a35e0
unsigned int BGSCharacterMorph::FacialBoneRegion::GetEffectiveAxes() const
{
    unsigned int uiAxes = 0;
    const AxesCollector kCollector = { &uiAxes };
    BoneMinMaxMap.ForEach(kCollector);
    return uiAxes;
}
}   // namespace f4m_1402a35e0

// @f4 0x1402a3690
namespace f4m_1402a3690 {
extern const char* const DAT_1436dfd08[];

// src: Thin, Muscular and Fat entries used in character bone-scale filenames.
const char* GetBodyMorphName(int morphIndex)
{
    return DAT_1436dfd08[morphIndex];
}
}   // namespace f4m_1402a3690

// @f4 0x1402a36b0
namespace f4m_1402a36b0 {
extern void* DAT_1436dfce0[];

void* FUN_1402a36b0(int32_t index)
{
    return DAT_1436dfce0[index];
}
}   // namespace f4m_1402a36b0

// @f4 0x1402a36d0
namespace f4m_1402a36d0 {
void* FUN_1402a36d0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1402a36d0

// @f4 0x1402a36e0
namespace f4m_1402a36e0 {
// Holds a pointer to a scale factor.
struct ScaledRate_1402a36e0
{
	float* m_scale;  // 00

	float FUN_1402a36e0(float a_negative, float a_positive, float a_amount);
};

// For a positive amount, the positive rate times the amount; otherwise minus the negative rate times the amount;
// either way times the scale factor.
float ScaledRate_1402a36e0::FUN_1402a36e0(float a_negative, float a_positive, float a_amount)
{
	return (a_amount > 0.0f ? a_positive * a_amount : -(a_negative * a_amount)) * *m_scale;
}
}   // namespace f4m_1402a36e0

// @f4 0x1402a3720
namespace f4m_1402a3720 {
void* FUN_1402a3720(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1402a3720

// @f4 0x1402a3840
namespace f4m_1402a3840 {
struct S_1402a3840 { char pad0[0x10]; char* p; };
S_1402a3840* FUN_1402a3840(S_1402a3840* self, float v)
{
    char* b = (char*)&v;
    *self->p++ = b[0];
    *self->p++ = b[1];
    *self->p++ = b[2];
    *self->p++ = b[3];
    return self;
}
}   // namespace f4m_1402a3840

// @f4 0x1402a3890
namespace f4m_1402a3890 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1402a38a0(void*);

void FUN_1402a3890(Object* apArg1)
{
    FUN_1402a38a0(&apArg1->m8);
}
}   // namespace f4m_1402a3890

// @f4 0x1402a38a0
namespace f4m_1402a38a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::TransformMinMax: the minimum and maximum transforms, nine floats each)
    struct TransformMinMax
    {
        float fMin[9];   // 0x00
        float fMax[9];   // 0x24
    };
}

// A hash map: 24-byte entries (key, value, next); a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Visits the entries until the functor stops.
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        iterator it = begin();
        const iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->kKey, it->kValue);
        return eResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
    unsigned __int64 uiPad18;   // 0x18
    Entry* pEntries;            // 0x20
};

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion: its bones at 0x48; layout from its use)
    class FacialBoneRegion
    {
    public:
        unsigned int GetEffectiveAxes() const;

        char cData00[0x40];
        unsigned __int64 uiMapPad40;                                  // 0x40 (the map's first 8 bytes)
        BSTHashMap<BSFixedString, TransformMinMax*> BoneMinMaxMap;    // 0x48 (the map's scatter table; the PDB map starts at 0x40)
    };

    namespace
    {
        // The captures of the lambda that adds the axes each bone moves to the result.
        struct AxesCollector;
    }
}

// The body of that lambda (the game's lambda operator()), compiled as its own function: marks each axis that the
// minimum or the maximum moves.
static BSContainer::ForEachResult FUN_1402a3730(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax);

namespace BGSCharacterMorph
{
    namespace
    {
        struct AxesCollector
        {
            BSContainer::ForEachResult operator()(const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax) const
            {
                return FUN_1402a3730(this, arBoneName, apMinMax);
            }

            unsigned int* puiAxes;
        };
    }
}

static BSContainer::ForEachResult FUN_1402a3730(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax)
{
    if (apMinMax)
    {
        if (apMinMax->fMin[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMax[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMin[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMax[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMin[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMax[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMin[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMax[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMin[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMax[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMin[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMax[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMin[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMax[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMin[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMax[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMin[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
        if (apMinMax->fMax[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
    }
    return BSContainer::kContinue;
}

// The bone map's ForEachImpl with the effective-axes lambda, compiled out of line (in the original a member
// template, BSTScatterTableBase<...>::ForEachImpl<lambda>(const lambda& aFunctor) const; the map comes first here).
// src: PC_PDB_2019 0x1402a38a0
BSContainer::ForEachResult FUN_1402a38a0(const BSTHashMap<BSFixedString, BGSCharacterMorph::TransformMinMax*>& arMap, const BGSCharacterMorph::AxesCollector& aFunctor)
{
    return arMap.ForEach(aFunctor);
}
}   // namespace f4m_1402a38a0

// @f4 0x1402a3930
namespace f4m_1402a3930 {
struct Key;
struct Value;

struct HashEntry
{
    const Key* key;
    Value* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeSearchIndex;
    HashEntry* chainEnd;

    HashEntry* Find(HashEntry* entries, uint32_t hash, const Key* const* key) const
    {
        HashEntry* found = 0;
        if (entries)
        {
            HashEntry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next)
            {
                const Key* wanted = *key;
                do
                {
                    if (entry->key == wanted)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                }
                while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool FUN_1402a3930(const HashTable* table, HashEntry* entries, uint32_t hash,
    const Key* const* key, Value** value)
{
    HashEntry* entry = table->Find(entries, hash, key);
    const bool found = entry != 0;
    if (found)
        *value = entry->value;
    return found;
}
}   // namespace f4m_1402a3930

// @f4 0x1402a39a0
namespace f4m_1402a39a0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1402a39a0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1402a39a0* m_next;     // 10

	ScatterEntry_1402a39a0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1402a39a0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1402a3e80(ScatterEntry_1402a39a0* a_entry, ScatterEntry_1402a39a0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1402a39a0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1402a39a0* m_eolPtr;   // 10

	ScatterEntry_1402a39a0* FUN_1402a4050(ScatterEntry_1402a39a0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1402a39a0* Find(ScatterEntry_1402a39a0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1402a39a0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1402a39a0(ScatterEntry_1402a39a0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1402a39a0::FUN_1402a39a0(ScatterEntry_1402a39a0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1402a39a0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1402a39a0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1402a39a0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1402a39a0* freeEntry = FUN_1402a4050(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1402a39a0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1402a3e80(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1402a39a0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1402a39a0), entry, sizeof(ScatterEntry_1402a39a0));
						prev->m_next = freeEntry;
						FUN_1402a3e80(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1402a39a0

// @f4 0x1402a3b10
namespace f4m_1402a3b10 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1402a4180(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1402a39a0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1402a3b10(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402a39a0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1402a4180(table);
    }
}
}   // namespace f4m_1402a3b10

// @f4 0x1402a3ba0
namespace f4m_1402a3ba0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1402a3ba0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1402a3ba0

// @f4 0x1402a3bd0
namespace f4m_1402a3bd0 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1402a3bd0(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1402a3bd0(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1402a3bd0

// @f4 0x1402a3ca0
namespace f4m_1402a3ca0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
struct V18_1402a3ca0 { float f[18]; };
V18_1402a3ca0* FUN_1402a3ca0(V18_1402a3ca0* self)
{
    self->f[0] = DAT_145c08da0; self->f[1] = DAT_145c08da4; self->f[2] = DAT_145c08da8;
    self->f[3] = DAT_145c08da0; self->f[4] = DAT_145c08da4; self->f[5] = DAT_145c08da8;
    self->f[6] = DAT_145c08da0; self->f[7] = DAT_145c08da4; self->f[8] = DAT_145c08da8;
    self->f[9] = DAT_145c08da0; self->f[10] = DAT_145c08da4; self->f[11] = DAT_145c08da8;
    self->f[12] = DAT_145c08da0; self->f[13] = DAT_145c08da4; self->f[14] = DAT_145c08da8;
    self->f[15] = DAT_145c08da0; self->f[16] = DAT_145c08da4; self->f[17] = DAT_145c08da8;
    return self;
}
}   // namespace f4m_1402a3ca0

// @f4 0x1402a3d90
namespace f4m_1402a3d90 {
void FUN_141b41e60();

void FUN_1402a3d90(void)
{
    FUN_141b41e60();
    return;
}
}   // namespace f4m_1402a3d90

// @f4 0x1402a3da0
namespace f4m_1402a3da0 {
// Does nothing (an empty override or callback).
void FUN_1402a3da0()
{
}
}   // namespace f4m_1402a3da0

// @f4 0x1402a3db0
namespace f4m_1402a3db0 {
// Does nothing (an empty override or callback).
void FUN_1402a3db0()
{
}
}   // namespace f4m_1402a3db0

// @f4 0x1402a3dc0
namespace f4m_1402a3dc0 {
// An object holding one pointer at +0x0.
struct PointerHolder_1402a3dc0
{
	void* m_pointer;  // 00

	bool FUN_1402a3dc0(const PointerHolder_1402a3dc0& a_other) const;
};

// True when the two hold different pointers.
bool PointerHolder_1402a3dc0::FUN_1402a3dc0(const PointerHolder_1402a3dc0& a_other) const
{
	return m_pointer != a_other.m_pointer;
}
}   // namespace f4m_1402a3dc0

// @f4 0x1402a3dd0
namespace f4m_1402a3dd0 {
struct Elem_1402a3dd0 { char pad0[0x10]; void* p; };
struct It_1402a3dd0 { Elem_1402a3dd0* cur; Elem_1402a3dd0* end; };
It_1402a3dd0* FUN_1402a3dd0(It_1402a3dd0* it)
{
    Elem_1402a3dd0* end = it->end;
    do {
        it->cur = (Elem_1402a3dd0*)((char*)it->cur + 0x18);
    } while (it->cur < end && it->cur->p == 0);
    return it;
}
}   // namespace f4m_1402a3dd0

// @f4 0x1402a3df0
namespace f4m_1402a3df0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax*>: one slot of the hash table.
struct BSFixedStringBGSCharacterMorph_TransformMinMaxEntry {
    void* key;
    void* value;
    BSFixedStringBGSCharacterMorph_TransformMinMaxEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax*>>
struct BSFixedStringBGSCharacterMorph_TransformMinMaxEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1402a3df0(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBGSCharacterMorph_TransformMinMaxEntryAllocator::FUN_1402a3df0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSFixedStringBGSCharacterMorph_TransformMinMaxEntry), 0, false);
}
}   // namespace f4m_1402a3df0

// @f4 0x1402a3e80
namespace f4m_1402a3e80 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_1402a3e80(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1402a3e80

// @f4 0x1402a3ed0
namespace f4m_1402a3ed0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402a3ed0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402a3ed0

// @f4 0x1402a3f50
namespace f4m_1402a3f50 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1402a3f50(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1402a3f50(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1402a3f50

// @f4 0x1402a3fb0
namespace f4m_1402a3fb0 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_1402a3fb0(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1402a3fb0
