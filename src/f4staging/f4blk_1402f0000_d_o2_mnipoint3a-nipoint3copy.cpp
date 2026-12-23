// src/f4staging/f4blk_1402f0000_d_o2_mnipoint3a-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x1402fd4c0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1402fd4c0 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; }
    const NiPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const NiPoint3A& operator=(const NiPoint3A& pt) { *reinterpret_cast<__m128*>(this) = pt; return *this; }
    const NiPoint3A& operator=(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; return *this; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    NiPoint3A operator-(NiPoint3A pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
    unsigned char pad_000c[0x4];
};
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESForm : public BaseFormComponent { public: uint8_t formFields[0x18]; };
class TESBoundObject;
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESObjectREFR
{
public:
    uint8_t headerState[0xb8];
    TESObjectCELL* pParentCell;
    struct OBJ_REFR
    {
        NiPoint3A Angle;
        NiPoint3A Location;
        TESBoundObject* pObjectReference;
    } data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
};


class TESBoundObject;

namespace BSCRC32
{
	void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiFlags);
}

extern const uint64_t DAT_1436e25e0; // src: sentinel used by scatter-table chains

struct BSTScatterTableDefaultKVStorage
{
};

template <class TKeyType>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class TKeyType, class TValueType, class TStorageType>
struct BSTScatterTableEntry
{
	TKeyType key;
	TValueType value;
	BSTScatterTableEntry<TKeyType, TValueType, TStorageType>* next;
};

template <class TEntryType>
struct BSTScatterTableHeapAllocator
{
};

template <class TKeyType, class TValueType, class TStorageType, class THashPolicyType, class TAllocatorType, unsigned int TParam>
struct BSTScatterTableTraits
{
	typedef TKeyType KeyType;
	typedef TValueType ValueType;
	typedef BSTScatterTableEntry<TKeyType, TValueType, TStorageType> EntryType;
};

template <class TMapKeyType, class TMapValueType, template <class, class> class TMapTableType>
class BSTHashMap;

template <class TTraitsType>
class BSTScatterTableBase
{
	template <class TMapKeyType, class TMapValueType, template <class, class> class TMapTableType>
	friend class BSTHashMap;

public:
	typedef typename TTraitsType::EntryType EntryType;

	BSTScatterTableBase()
	{
		uiTableSize = 0;
		uiFreeCount = 0;
		uiFreeIndex = 0;
		pEmptyEntry = &DAT_1436e25e0;
		pEntries = 0;
	}

private:
	void Rehash();

public:
	unsigned int allocatorState;
	unsigned int uiTableSize;
	unsigned int uiFreeCount;
	unsigned int uiFreeIndex;
	const void* pEmptyEntry;
	uint64_t allocatorStorage;
	EntryType* pEntries;
};

template <class TTraitsType>
class BSTScatterTableKernel : public BSTScatterTableBase<TTraitsType>
{
public:
	typedef TTraitsType TraitsType;

	struct NoOpPreviousValueFunctor
	{
		void operator()(const typename TTraitsType::ValueType&) const {}
	};

	template <class TFunctorType>
	bool SetAt(typename TTraitsType::EntryType* apEntries, unsigned int aiHash, const typename TTraitsType::KeyType& arKey, const typename TTraitsType::ValueType& arValue, TFunctorType& arFunctor);
	bool TrySetAt(unsigned int aiHash, const typename TTraitsType::KeyType& arKey, const typename TTraitsType::ValueType& arValue, NoOpPreviousValueFunctor& arFunctor)
	{
		return SetAt(this->pEntries, aiHash, arKey, arValue, arFunctor);
	}
};


template <class TTraitsType>
template <class TFunctorType>
bool BSTScatterTableKernel<TTraitsType>::SetAt(typename TTraitsType::EntryType* apEntries, unsigned int aiHash, const typename TTraitsType::KeyType& arKey, const typename TTraitsType::ValueType& arValue, TFunctorType& arFunctor)
{
    typedef typename TTraitsType::EntryType EntryType;
    if (!apEntries || !this->uiTableSize)
        return false;
    EntryType* pIdeal = &apEntries[aiHash & (this->uiTableSize - 1)];
    if (!pIdeal->next)
    {
        pIdeal->key = arKey;
        pIdeal->value = arValue;
        pIdeal->next = reinterpret_cast<EntryType*>(const_cast<void*>(this->pEmptyEntry));
        --this->uiFreeCount;
        return true;
    }
    EntryType* pCur = pIdeal;
    while (pCur && pCur != this->pEmptyEntry)
    {
        if (pCur->key == arKey)
        {
            arFunctor(pCur->value);
            pCur->value = arValue;
            return true;
        }
        pCur = pCur->next;
    }
    if (!this->uiFreeCount)
        return false;
    EntryType* pFree = 0;
    unsigned int uiScan = this->uiFreeIndex;
    const unsigned int uiMask = this->uiTableSize - 1;
    for (unsigned int i = 0; i < this->uiTableSize; ++i)
    {
        if (!apEntries[uiScan].next)
        {
            pFree = &apEntries[uiScan];
            this->uiFreeIndex = uiScan;
            break;
        }
        uiScan = (uiScan + 1) & uiMask;
    }
    if (!pFree)
        return false;
    unsigned int uiIdealHash = 0;
    BSCRC32::GenerateCRC(uiIdealHash, reinterpret_cast<unsigned __int64>(pIdeal->key), 0);
    EntryType* pIdealHome = &apEntries[uiIdealHash & uiMask];
    if (pIdealHome == pIdeal)
    {
        pFree->key = arKey;
        pFree->value = arValue;
        pFree->next = pIdeal->next;
        pIdeal->next = pFree;
        --this->uiFreeCount;
        return true;
    }
    EntryType* pPrev = pIdealHome;
    while (pPrev && pPrev != this->pEmptyEntry && pPrev->next != pIdeal)
        pPrev = pPrev->next;
    if (!pPrev || pPrev == this->pEmptyEntry)
        return false;
    typename TTraitsType::KeyType dispKey = pIdeal->key;
    typename TTraitsType::ValueType dispVal = pIdeal->value;
    pPrev->next = pIdeal->next;
    pIdeal->key = arKey;
    pIdeal->value = arValue;
    pIdeal->next = reinterpret_cast<EntryType*>(const_cast<void*>(this->pEmptyEntry));
    return SetAt(apEntries, uiIdealHash, dispKey, dispVal, arFunctor);
}

class BGSStaticCollection;

template <class TKeyType, class TValueType>
struct BSTDefaultScatterTable : public BSTScatterTableKernel<BSTScatterTableTraits<TKeyType, TValueType, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TKeyType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TKeyType, TValueType, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class TKeyType, class TValueType, template <class, class> class TTableType>
class BSTHashMap
{
public:
	typedef BSTScatterTableEntry<TKeyType, TValueType, BSTScatterTableDefaultKVStorage> EntryType;
	typedef BSTScatterTableKernel<BSTScatterTableTraits<TKeyType, TValueType, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TKeyType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TKeyType, TValueType, BSTScatterTableDefaultKVStorage> >, 8> > KernelType;

	static void* operator new(size_t uiSize)
	{
		return MemoryManager::Instance().Allocate(uiSize, 0, false);
	}

	bool Get(TKeyType apKey, TValueType& arValue) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(apKey), 0);

		EntryType* pEntry = 0;
		EntryType* pCurrent = 0;
		if (scatterTable.pEntries)
			pCurrent = &scatterTable.pEntries[uiHash & (scatterTable.uiTableSize - 1)];
		if (pCurrent && pCurrent->next)
		{
				do
				{
					if (pCurrent->key == apKey)
					{
						pEntry = pCurrent;
						break;
					}
					pCurrent = pCurrent->next;
				} while (pCurrent && pCurrent != scatterTable.pEmptyEntry);
		}

		const bool bFound = pEntry != 0;
		if (bFound)
			arValue = pEntry->value;
		return bFound;
	}

	bool SetAt(TKeyType apKey, const TValueType& arValue)
	{
		KernelType* table = &scatterTable;
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(apKey), 0);

		const unsigned int hash = uiHash;
		typename KernelType::NoOpPreviousValueFunctor functor;
		while (!table->TrySetAt(hash, apKey, arValue, functor))
			table->Rehash();
		return true;
	}

private:
	uint64_t allocatorState;
	TTableType<TKeyType, TValueType> scatterTable;
};

// src: PC_PDB_2019 base layout and bound-object component names
class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
    struct Bounds
    {
        int16_t minX, minY, minZ;
        int16_t maxX, maxY, maxZ;
    };

    struct ObjectTemplateItems
    {
        void* items;
        void* properties;
        unsigned int itemCount;
    };

    struct PreviewTransform
    {
        void* component;
        void* transform;
    };

    struct SoundTagComponent
    {
        void* component;
        void* tags;
    };

    Bounds boundData;
    ObjectTemplateItems objectTemplate;
    PreviewTransform previewTransform;
    SoundTagComponent soundTagComponent;
};

// src: PC_PDB_2019 base layout and model component names
class TESModel : public BaseFormComponent
{
    BSFixedString model;
    void* textureIDs;
    void* materialIDs;
    void* addonIDs;
    unsigned int modelFlags;
};

class BGSMaterialSwap;

class BGSModelMaterialSwap : public TESModel
{
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
};

static_assert(sizeof(TESBoundObject) == 0x68, "Bound object layout");
static_assert(sizeof(BGSModelMaterialSwap) == 0x40, "Model material swap layout");

class BGSStaticCollection : public TESBoundObject, public BGSModelMaterialSwap
{
public:
	struct REF_COL_DATA
	{
		REF_COL_DATA()
		{
			Location = NiPoint3::ZERO;
			Angle = NiPoint3::ZERO;
			fScale = -1.0f;
		}
		REF_COL_DATA(const NiPoint3& loc, const NiPoint3& ang, float scale)
			: Location(loc), Angle(ang), fScale(scale) {}

		NiPoint3 Location;
		NiPoint3 Angle;
		float fScale;
	};

	typedef BSTHashMap<TESBoundObject*, BSSimpleList<REF_COL_DATA>*, BSTDefaultScatterTable> DataMapType;

	void AddRefToDataMap(TESObjectREFR* apRef, const NiPoint3& aPivot);

	DataMapType* pDataMap;
};

// src: PC_PDB_2019 0x140303dc0
typedef BSSimpleList<BGSStaticCollection::REF_COL_DATA> RefList;
void FUN_140303dc0(RefList* list, const BGSStaticCollection::REF_COL_DATA& item,
                  RefList* (*allocate)(BGSStaticCollection::REF_COL_DATA, void*), void* context);

// src: PC_PDB_2019 0x1402fd4c0
void BGSStaticCollection::AddRefToDataMap(TESObjectREFR* apRef, const NiPoint3& aPivot)
{
	if (!apRef)
		return;

	if (!pDataMap)
		pDataMap = new DataMapType();

	BSSimpleList<REF_COL_DATA>* plist;
	if (!pDataMap->Get(apRef->data.pObjectReference, plist) || !plist)
	{
		RefList* storage = static_cast<RefList*>(MemoryManager::Instance().Allocate(sizeof(RefList), 0, false));
		if (storage)
		{
			plist = storage;
			new (storage) RefList;
			plist->m_pkNext = 0;
		}
		else
			plist = 0;

		pDataMap->SetAt(apRef->data.pObjectReference, plist);
	}

	FUN_140303dc0(plist, REF_COL_DATA(apRef->data.Location - aPivot, apRef->data.Angle, static_cast<float>(apRef->usRefScale) * 0.01f), 0, 0);
}
}   // namespace f4m_1402fd4c0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
