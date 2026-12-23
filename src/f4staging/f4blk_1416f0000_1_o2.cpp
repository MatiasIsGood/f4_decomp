// src/f4staging/f4blk_1416f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x1416f1190
namespace f4m_1416f1190 {
// A BSTArray of 8-byte items (heap block, then the count).
struct BSTPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

typedef bool (*BSTArrayItemCompare)(void* const& item, const void* key);

// Returns the index of the first item from startIndex on that the compare function matches against key, or -1.
// src: reasoned name (linear search with a caller-supplied compare function)
uint32_t BSTPointerArray_FindWith(BSTPointerArray* array, const void* key, uint32_t startIndex, BSTArrayItemCompare compare)
{
    uint32_t count = array->size;
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = startIndex; i < count && found == 0xFFFFFFFF; ++i) {
        if (compare(((void**)array->data)[i], key)) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_1416f1190

// @f4 0x1416f1360
namespace f4m_1416f1360 {
// src: PC_PDB_2019 (BSTTuple<First, Second>)
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.  src: PC_PDB_2019 (TupleUtils::FirstObjectSortingFunctor)
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const unsigned int iMid = ((iHigh - iLow) >> 1) + iLow;
            if (!arFunctor(arArray[iMid], arValue)) {
                if (arFunctor(arValue, arArray[iMid])) {
                    iHigh = iMid - 1;
                } else {
                    iFound = iMid;
                    arbFoundExact = true;
                }
            } else {
                iLow = iMid + 1;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}

namespace AnimationSpeedInformationTypes {
// src: PC_PDB_2019 (AnimationSpeedInformationTypes::RequestedSpeed; contents not used here)
struct RequestedSpeed { float fSpeed; };
}

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> SpeedTuple;

// src: PC_PDB_2019 0x1416f1360
template unsigned int FindFirstGreaterEqualSorted<SpeedTuple, TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator, SpeedTuple>(
    const BSTArray<SpeedTuple, BSTArrayHeapAllocator>& arArray, const SpeedTuple& arValue,
    const TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>& arFunctor, bool& arbFoundExact);
}   // namespace f4m_1416f1360

// @f4 0x1416f1480
namespace f4m_1416f1480 {
namespace BSSpeedSampleStateData
{
    struct DirectionSampleData
    {
        uint8_t cHeaderData[0x18];  // 0x00
        float fValue;               // 0x18
        uint8_t cTailData[0x4];     // 0x1c
    };
}

// Three-way comparison of a direction sample against a float query value.
struct DirectionSampleCompare
{
    int operator()(const BSSpeedSampleStateData::DirectionSampleData& arData, const float& arValue) const
    {
        if (arValue > arData.fValue)
            return 1;
        return (arData.fValue > arValue) ? -1 : 0;
    }
};

// src: PC_PDB_2019 0x1416f1480
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>& arArray,
    const float& arValue,
    const DirectionSampleCompare& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    if (!arArray.size)
        return 0;
    int iLow = 0;
    int iHigh = arArray.size - 1;
    while (iLow <= iHigh)
    {
        if (iFound != -1)
            return iFound;
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iCompare = arFunctor(
            static_cast<const BSSpeedSampleStateData::DirectionSampleData*>(arArray.data)[static_cast<unsigned int>(iMid)],
            arValue);
        if (iCompare > 0)
            iLow = iMid + 1;
        else if (iCompare < 0)
            iHigh = iMid - 1;
        else
        {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}
}   // namespace f4m_1416f1480

// @f4 0x1416f1520
namespace f4m_1416f1520 {
struct NiPoint2 { float x; float y; };

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed { float fRequestedSpeed; };
}

struct SpeedCompare {
    int operator()(const NiPoint2& e, const AnimationSpeedInformationTypes::RequestedSpeed& v) const
    {
        if (v.fRequestedSpeed > e.y) return 1;
        return v.fRequestedSpeed < e.y ? -1 : 0;
    }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t i) const { return ((const T*)data)[i]; }
};

// src: PC_PDB_2019 0x1416f1520
unsigned int FUN_1416f1520(const BSTArray<NiPoint2>& arArray, const AnimationSpeedInformationTypes::RequestedSpeed& arValue, const SpeedCompare& arFunctor)
{
    int iFound = -1;
    if (!arArray.GetSize())
        return 0;
    int iLow = 0;
    int iHigh = arArray.GetSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) return iFound;
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iResult = arFunctor(arArray[iMid], arValue);
        if (iResult > 0)
            iLow = iMid + 1;
        else if (iResult < 0)
            iHigh = iMid - 1;
        else
            iFound = iMid;
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}
}   // namespace f4m_1416f1520

// @f4 0x1416f15b0
namespace f4m_1416f15b0 {
struct NiPoint2 {
    float x;
    float y;
};

struct RequestedSpeed {
    float f;
};

class DirectionalSpeedSorter {
public:
    int operator()(const RequestedSpeed& aSpeed, const NiPoint2& aPoint) const {
        return aSpeed.f > aPoint.y ? 1 : (aPoint.y > aSpeed.f ? -1 : 0);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(data)[auiIndex];
    }
};

unsigned int FUN_1416f15b0(const BSTArray<NiPoint2, BSTArrayHeapAllocator>& arArray,
                           const RequestedSpeed& arValue,
                           const DirectionalSpeedSorter& arFunctor,
                           bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiFound = 0xffffffff;
    if (arArray.size == 0) {
        return 0;
    }
    int iLow = 0;
    int iHigh = (int)arArray.size - 1;
    while (iLow <= iHigh && uiFound == 0xffffffff) {
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iCmp = arFunctor(arValue, arArray[(uint32_t)iMid]);
        if (iCmp > 0) {
            iLow = iMid + 1;
        } else if (iCmp < 0) {
            iHigh = iMid - 1;
        } else {
            uiFound = (unsigned int)iMid;
            arbFoundExact = true;
        }
    }
    if (uiFound != 0xffffffff) {
        return uiFound;
    }
    return (unsigned int)iLow;
}
}   // namespace f4m_1416f15b0

// @f4 0x1416f1660
namespace f4m_1416f1660 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntryf1660
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntryf1660* m_next;     // 10

	ScatterEntryf1660(const BSFixedString& a_key, void* const& a_value, ScatterEntryf1660* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1416f27b0(ScatterEntryf1660* a_entry, ScatterEntryf1660* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTablef1660
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntryf1660* m_eolPtr;   // 10

	ScatterEntryf1660* FUN_1416f2b00(ScatterEntryf1660* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntryf1660* Find(ScatterEntryf1660* a_start, const BSFixedString& a_key) const
	{
		ScatterEntryf1660* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1416f1660(ScatterEntryf1660* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
// src: PC_PDB_2019 0x1416f1660
bool ScatterTablef1660::FUN_1416f1660(ScatterEntryf1660* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntryf1660* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntryf1660(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntryf1660* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntryf1660* freeEntry = FUN_1416f2b00(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntryf1660* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1416f27b0(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntryf1660* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntryf1660), entry, sizeof(ScatterEntryf1660));
						prev->m_next = freeEntry;
						FUN_1416f27b0(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1416f1660

// @f4 0x1416f17d0
namespace f4m_1416f17d0 {
extern "C" {
void FUN_141b10830(unsigned int* outSlot, void*, unsigned int);
unsigned char FUN_1416f1660(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void FUN_1416f2c90(void* self);
}

struct EntryOwner_1416f17d0
{
    char pad_0[0x318];
    void* entryList_318;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_1416f17d0(EntryOwner_1416f17d0* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    FUN_141b10830(&slot, *item, 0);
    index = slot;
    result = FUN_1416f1660(self, self->entryList_318, index, item, arg3, arg4);
    while (result == 0)
    {
        FUN_1416f2c90(self);
        result = FUN_1416f1660(self, self->entryList_318, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_1416f17d0

// @f4 0x1416f1870
namespace f4m_1416f1870 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FUN_1416f12e0(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void FUN_1416f2ba0(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t FUN_1416f1870(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FUN_1416f12e0(entries, entry, compare);
    if (index != -1)
        FUN_1416f2ba0(entries, index, entry);
    return index;
}
}   // namespace f4m_1416f1870

// @f4 0x1416f18b0
namespace f4m_1416f18b0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142dc16d8[];
extern const void* const DAT_142dc16f8[];

struct FixedString1416f18b0 {
    const char* data;
};

struct FactoryManager1416f18b0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1416f18b0* FUN_1416ee690();
// Register a creator under a name.
void FUN_1416f2ef0(void* factories, const FixedString1416f18b0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1416f18b0 {
    const void* const* vftable;

    AutoRegisterCreator1416f18b0* FUN_1416f18b0(const FixedString1416f18b0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1416f18b0* AutoRegisterCreator1416f18b0::FUN_1416f18b0(const FixedString1416f18b0& name)
{
    vftable = DAT_142dc16d8;
    void* self = this;
    FUN_1416f2ef0(FUN_1416ee690()->factories, name, self);
    vftable = DAT_142dc16f8;
    return this;
}
}   // namespace f4m_1416f18b0

// @f4 0x1416f1900
namespace f4m_1416f1900 {
class AnimationSpeedContour;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IndividualClipAnimationSpeedContour;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1416f2ef0(BSFixedString& key, IBSTCreator<AnimationSpeedContour>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_1416ee690();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > : public BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<AnimationSpeedContour>* creator = this;
        FUN_1416ee690()->creators.FUN_1416f2ef0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<IndividualClipAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<IndividualClipAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >(key)
{
}
}   // namespace f4m_1416f1900

// @f4 0x1416f1950
namespace f4m_1416f1950 {
class AnimationSpeedContour;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class SpeedSampledAnimationSpeedContour;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1416f2ef0(BSFixedString& key, IBSTCreator<AnimationSpeedContour>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_1416ee690();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > : public BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<AnimationSpeedContour>* creator = this;
        FUN_1416ee690()->creators.FUN_1416f2ef0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<SpeedSampledAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<SpeedSampledAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >(key)
{
}
}   // namespace f4m_1416f1950

// @f4 0x1416f19a0
namespace f4m_1416f19a0 {
class AnimationSpeedContour;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CollectionAnimationSpeedContour;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1416f2ef0(BSFixedString& key, IBSTCreator<AnimationSpeedContour>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_1416ee690();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CollectionAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<AnimationSpeedContour>* creator = this;
    FUN_1416ee690()->creators.FUN_1416f2ef0(key, creator);
}
}   // namespace f4m_1416f19a0

// @f4 0x1416f19f0
namespace f4m_1416f19f0 {
class AnimationSpeedContour;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IndividualClipAnimationSpeedContour;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1416f2ef0(BSFixedString& key, IBSTCreator<AnimationSpeedContour>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_1416ee690();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<AnimationSpeedContour>* creator = this;
    FUN_1416ee690()->creators.FUN_1416f2ef0(key, creator);
}
}   // namespace f4m_1416f19f0

// @f4 0x1416f1a40
namespace f4m_1416f1a40 {
struct FixedString;
struct FactoryRegistry;
struct AnimationContourRegistration;

extern const void* const DAT_142dc1678[];

struct FactoryManager
{
    const void* dispatch;
    FactoryRegistry& Registry()
    {
        return *reinterpret_cast<FactoryRegistry*>(this + 1);
    }
};

FactoryManager* FUN_1416ee690();
void FUN_1416f2ef0(FactoryRegistry& registry, const FixedString& name,
                   AnimationContourRegistration* const& creator);

struct AnimationContourRegistration
{
    const void* dispatch;

    AnimationContourRegistration* FUN_1416f1a40(const FixedString& name);
};

AnimationContourRegistration* AnimationContourRegistration::FUN_1416f1a40(const FixedString& name)
{
    dispatch = DAT_142dc1678;
    AnimationContourRegistration* creator = this;
    FUN_1416f2ef0(FUN_1416ee690()->Registry(), name, creator);
    return this;
}
}   // namespace f4m_1416f1a40

// @f4 0x1416f1a90
namespace f4m_1416f1a90 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1416f1a90(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1416f1a90

// @f4 0x1416f1ab0
namespace f4m_1416f1ab0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1416f1ab0: construct the array allocator and base, then return it.
void* FUN_1416f1ab0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1416f1ab0

// @f4 0x1416f1b30
namespace f4m_1416f1b30 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1416f1b30(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1416f1b30

// @f4 0x1416f1b60
namespace f4m_1416f1b60 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct FUN_1416f1b60
{
	BSFixedString kName;
	void* pB;
	void* pA;
	FUN_1416f1b60(void* apA, const BSFixedString& aName, void* const& apB);
};

FUN_1416f1b60::FUN_1416f1b60(void* apA, const BSFixedString& aName, void* const& apB) :
	kName(aName),
	pB(apB),
	pA(apA)
{
}
}   // namespace f4m_1416f1b60

// @f4 0x1416f1bb0
namespace f4m_1416f1bb0 {
// A member object whose layout is not known yet.
struct Member_1416f1bb0
{
    uint8_t unk00;
};

void FUN_1416eb4d0(Member_1416f1bb0* member); // constructor

struct Object_1416f1bb0
{
    Object_1416f1bb0* FUN_1416f1bb0();

    uint32_t unk00;
    Member_1416f1bb0 member; // 0x04
};

// Constructor: builds the member at 0x04.
Object_1416f1bb0* Object_1416f1bb0::FUN_1416f1bb0()
{
    FUN_1416eb4d0(&member);
    return this;
}
}   // namespace f4m_1416f1bb0

// @f4 0x1416f1be0
namespace f4m_1416f1be0 {
// The engine's interned string; its copy constructor lives in the shared
// symbol map.  src: reasoned name (shared symbol map)
class BSFixedString
{
public:
    void* data;  // 0x00

    __declspec(nothrow) BSFixedString(const BSFixedString& aOther);
};

// The initialised record.  src: reasoned name
struct Self : BSFixedString
{
    float m_f8;            // 0x08
    unsigned char m_b0c;   // 0x0c
    unsigned char m_b0d;   // 0x0d

    Self(const BSFixedString& aName, float aValue);
};

// Initialises the record from the name and value.
// src: reasoned name
Self::Self(const BSFixedString& aName, float aValue)
    : BSFixedString(aName)
{
    m_f8 = aValue;
    unsigned char* p = &m_b0c;
    p[0] = 1;
    p[1] = 1;
}
}   // namespace f4m_1416f1be0

// @f4 0x1416f1c80
namespace f4m_1416f1c80 {
struct BSTTupleFloatFloat;  // BSTTuple<float,float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,float>, BSTArrayHeapAllocator>
struct BSTTupleFloatFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1416f1c80();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatFloatArray::FUN_1416f1c80()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1416f1c80

// @f4 0x1416f1cc0
namespace f4m_1416f1cc0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Inner_1416f1cc0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Inner_1416f1cc0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    uint64_t unknown18;
};

class Outer_FUN_1416f1cc0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Outer_FUN_1416f1cc0() throw();
};

Outer_FUN_1416f1cc0::~Outer_FUN_1416f1cc0() throw()
{
    Inner_1416f1cc0* items = (Inner_1416f1cc0*)data;
    if (items)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t n = count;
            do
            {
                items->~Inner_1416f1cc0();
                ++items;
                --n;
            } while (n != 0);
        }
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1416f1cc0

// @f4 0x1416f1d50
namespace f4m_1416f1d50 {
struct RefCountedObject
{
    virtual ~RefCountedObject();

    long refCount;
};

struct ObjectPointer
{
    RefCountedObject* object;

    ~ObjectPointer()
    {
        RefCountedObject* value = object;
        if (value && _InterlockedDecrement(&value->refCount) == 0)
        {
            delete value;
        }
    }
};

struct ObjectArray
{
    ObjectPointer* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

void FUN_141b111f0(ObjectArray* array);
void FUN_141b11250(ObjectArray* array);
void FUN_141b10fc0(uint32_t* count);

void FUN_1416f1d50(ObjectArray* array)
{
    ObjectPointer* entry = array->entries;
    if (entry)
    {
        const uint32_t entryCount = array->count;
        if (entryCount)
            for (size_t remaining = entryCount; remaining; --remaining, ++entry)
                entry->~ObjectPointer();
        FUN_141b111f0(array);
        array->count = 0;
    }
    FUN_141b10fc0(&array->count);
    FUN_141b11250(array);
}
}   // namespace f4m_1416f1d50

// @f4 0x1416f1dd0
namespace f4m_1416f1dd0 {
struct NiPoint2;  // NiPoint2
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPoint2, BSTArrayHeapAllocator>
struct NiPoint2Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1416f1dd0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPoint2Array::FUN_1416f1dd0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1416f1dd0

// @f4 0x1416f1e90
namespace f4m_1416f1e90 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1416f1e90();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_1416f1e90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1416f1e90
