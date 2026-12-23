// src/f4staging/f4blk_140690000_0_o2_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x1406905e0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1406905e0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS


// src: PDB 1.10.155 (class, member, method, enumeration and template names, layouts of the stand-ins)
namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1,
		SkipChildren = 2
	};
}

enum SEX
{
	SEX_NONE = -1,
	SEX_MALE = 0,
	SEX_FEMALE = 1,
	SEX_COUNT = 2
};

// src: PDB 1.10.155 (class, member and method names)
template <class T>
class BSTArrayConstIterator
{
public:
	bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
	const T& operator*() const { return *pCurrent; }
	BSTArrayConstIterator& operator++()
	{
		++pCurrent;
		return *this;
	}

protected:
	BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
	template <class TElement, class TAllocator>
	friend class BSTArray;

	const T* pCurrent;
};

// src: PDB 1.10.155 (class template and its begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
	BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
	BSTArrayConstIterator<T> end() const
	{
		return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
	}
};

struct BGSCharacterMorphSliderDummy;

namespace BGSCharacterMorph
{
	struct Preset;

	// src: PDB 1.10.155 (class, members and the equality)
	struct Slider
	{
		bool operator==(const Slider& arOther) const
		{
			return pMorphNamesA[0].pData == arOther.pMorphNamesA[0].pData && pMorphNamesA[1].pData == arOther.pMorphNamesA[1].pData;
		}

		BSFixedString pMorphNamesA[2];
		const unsigned int uiUniqueID;
	};

	// src: PDB 1.10.155 (class and members)
	struct Group
	{
		BSFixedString Name;
		BSTArray<Preset, BSTArrayHeapAllocator> PresetsA;
		BSTArray<unsigned int, BSTArrayHeapAllocator> SlidersA;
		unsigned short usPresetMaskID;
		uint8_t unknown03A[0x6];
	};
}

class TESRace;
class TESNPC;

// src: PDB 1.10.155 (class and GetSex)
class TESActorBase
{
public:
	SEX GetSex() const;
};

// src: PDB 1.10.155 (class and the morph slider value methods)
class TESNPC : public TESActorBase
{
public:
	float GetMorphSliderValue(unsigned int auiSliderID) const;
	void SetMorphSliderValue(unsigned int auiSliderID, float afValue);
};

// src: PDB 1.10.155 (class and the morph group and slider methods)
class TESRace
{
public:
	BGSCharacterMorph::Group* GetMorphGroup(SEX aeSex, const BSFixedString& arName, bool abMale);
	// TESRace::GetMorphSlider (src: PDB 1.10.155): the shared map binds this address under its placeholder name
	const BGSCharacterMorph::Slider* FUN_140604490(unsigned int auiSliderID) const;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BSFaceGenUtils::ApplyGeneticsToActor.
// src: PDB 1.10.155 (the lambda type and its captures)
class lambda_320eee73c544e869c5506fb460641dbc
{
public:
	TESRace*& prace;
	const TESNPC& arNPC1;
	TESNPC& arFaceNPC;

	BSContainer::ForEachResult operator()(const BGSCharacterMorph::Group* apGroup) const;
};

// src: PDB 1.10.155 0x1406905e0
BSContainer::ForEachResult lambda_320eee73c544e869c5506fb460641dbc::operator()(const BGSCharacterMorph::Group* apGroup) const
{
	BGSCharacterMorph::Group* pMorphGroup = prace->GetMorphGroup(arNPC1.GetSex(), apGroup->Name, false);
	if (pMorphGroup)
	{
		for (unsigned int uiSliderID : apGroup->SlidersA)
		{
			const BGSCharacterMorph::Slider* pSlider = prace->FUN_140604490(uiSliderID);
			float fValue = arNPC1.GetMorphSliderValue(uiSliderID);
			bool bSetValue = true;
			for (unsigned int uiMorphSliderID : pMorphGroup->SlidersA)
			{
				if (*pSlider == *prace->FUN_140604490(uiMorphSliderID))
				{
					if (uiMorphSliderID != 0xffffffff)
						bSetValue = false;
					break;
				}
			}
			if (bSetValue)
				arFaceNPC.SetMorphSliderValue(uiSliderID, fValue);
		}
	}
	return BSContainer::Continue;
}
}   // namespace f4m_1406905e0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
