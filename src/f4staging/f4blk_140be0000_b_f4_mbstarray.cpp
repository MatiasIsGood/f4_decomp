// src/f4staging/f4blk_140be0000_b_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140beb980
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140beb980 {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140beb980 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

class TESForm;
class BGSPerk;

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType first;
    SecondType second;
};

// src: PDB 1.10.155 (the shared value's union; its members are not used here)
class BGSTypedFormValuePair
{
public:
    union SharedVal;
};

union BGSTypedFormValuePair::SharedVal
{
    uint8_t unknown000[0x4];
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types and its default constructor)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
};

// src: PDB 1.10.155 (CalcRequiredItemListForTier and its parameters)
class BGSConstructibleObject
{
public:
    void CalcRequiredItemListForTier(
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>*& arpRequiredItemA,
        unsigned int auiTier) const;
};

// src: PDB 1.10.155 (the nested choice type); a private stand-in until include/ has it
class WorkbenchMenuBase
{
public:
    struct ModChoiceData;
};

// src: PDB 1.10.155 (members, the constructor, FillPerkRankInfo); a private stand-in until include/ has it
struct WorkbenchMenuBase::ModChoiceData
{
    ModChoiceData(BGSConstructibleObject* apRecipe, BGSMod::Attachment::Mod* apMod, unsigned char acRank);

    void FillPerkRankInfo();

    union
    {
        BGSMod::Attachment::Mod* pMod;
        uint8_t unknown000[0x8];
    };
    const BGSConstructibleObject* pRecipe;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItems;
    BSTArray<BSTTuple<BGSPerk*, unsigned int>, BSTArrayHeapAllocator> RequiredPerksA;
    unsigned char cRank;
    unsigned char Index;
};

// A choice of a mod at a rank, with no index yet: the recipe's required items for that rank are built when there is a
// recipe, then the perks the mod's ranks need are filled in.
WorkbenchMenuBase::ModChoiceData::ModChoiceData(BGSConstructibleObject* apRecipe, BGSMod::Attachment::Mod* apMod,
                                                unsigned char acRank)
    : pMod(apMod), pRecipe(apRecipe), pRequiredItems(0), cRank(acRank), Index(0xFF)
{
    if (pRecipe)
        pRecipe->CalcRequiredItemListForTier(pRequiredItems, cRank);
    FillPerkRankInfo();
}
}   // namespace f4m_140beb980
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140bebb30
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140bebb30 {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140bebb30 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

class TESForm;
class BGSPerk;

class TESBoundObject;

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType first;
    SecondType second;
};

// src: PDB 1.10.155 (the shared value's union; its members are not used here)
class BGSTypedFormValuePair
{
public:
    union SharedVal;
};

union BGSTypedFormValuePair::SharedVal
{
    uint8_t unknown000[0x4];
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types and its default constructor)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
};

// src: PDB 1.10.155 (CalcRequiredItemListForTier and its parameters)
class BGSConstructibleObject
{
public:
    void CalcRequiredItemListForTier(
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>*& arpRequiredItemA,
        unsigned int auiTier) const;
};

// src: PDB 1.10.155 (the nested choice type); a private stand-in until include/ has it
class WorkbenchMenuBase
{
public:
    struct ModChoiceData;
};

// src: PDB 1.10.155 (members, the constructor, FillPerkRankInfo); a private stand-in until include/ has it
struct WorkbenchMenuBase::ModChoiceData
{
    ModChoiceData(BGSConstructibleObject* apRecipe, TESBoundObject* apObj, unsigned char acRank, unsigned char aIndex);

    void FillPerkRankInfo();

    union
    {
        TESBoundObject* pObj;
        uint8_t unknown000[0x8];
    };
    const BGSConstructibleObject* pRecipe;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItems;
    BSTArray<BSTTuple<BGSPerk*, unsigned int>, BSTArrayHeapAllocator> RequiredPerksA;
    unsigned char cRank;
    unsigned char Index;
};

// A choice of an object at a rank and an index: the recipe's required items for that rank are built when there is a
// recipe, then the perks its ranks need are filled in.
WorkbenchMenuBase::ModChoiceData::ModChoiceData(BGSConstructibleObject* apRecipe, TESBoundObject* apObj,
                                                unsigned char acRank, unsigned char aIndex)
    : pObj(apObj), pRecipe(apRecipe), pRequiredItems(0), cRank(acRank), Index(aIndex)
{
    if (pRecipe)
        pRecipe->CalcRequiredItemListForTier(pRequiredItems, cRank);
    FillPerkRankInfo();
}
}   // namespace f4m_140bebb30
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
