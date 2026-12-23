// src/f4staging/f4blk_1403f0000_7_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x1403f72a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403f72a0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSKeyword;
class TBO_InstanceData;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (IKeywordFormBase: CollectAllKeywords in vtable slot 2)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;          // slot 1
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apData) const = 0;   // slot 2
};

// src: PC_PDB_2019 (the form part of a reference up to its IKeywordFormBase base at 0x50: in-game form flags at 0x18)
class TESObjectREFRFormPart
{
public:
    virtual ~TESObjectREFRFormPart();

    // In-game form flag 5: the reference takes part in keyword attraction.
    bool QKeywordAttraction() const { return (sInGameFormFlags >> 5) & 1; }

    char cForm[0x10];
    unsigned short sInGameFormFlags;
    char cBases[0x50 - 0x1a];
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes)
class TESObjectREFR : public TESObjectREFRFormPart, public IKeywordFormBase
{
public:
    const BGSKeyword* CheckKeywordAttraction(const TESObjectREFR& arCheckRef) const;
};

// The lambda of CheckKeywordAttraction: finds a keyword of the reference that attracts the other reference.
struct KeywordAttractionLambda
{
    const TESObjectREFR* pThis;
    const TESObjectREFR& rCheckRef;
    const BGSKeyword*& rpAttractKeyword;
};

void FUN_14041bd90(const BSScrapArray<const BGSKeyword*>& arKeywords, const KeywordAttractionLambda& arLambda);   // BSTArray<const BGSKeyword*,BSScrapArrayAllocator>::ForEach<lambda>

// The keyword of this reference that attracts the other reference, or null.
// src: PC_PDB_2019 0x1403f72a0
const BGSKeyword* TESObjectREFR::CheckKeywordAttraction(const TESObjectREFR& arCheckRef) const
{
    const BGSKeyword* pattractKeyword = 0;
    if (QKeywordAttraction() && arCheckRef.QKeywordAttraction())
    {
        BSScrapArray<const BGSKeyword*> keywordA;
        CollectAllKeywords(keywordA, 0);
        const KeywordAttractionLambda kLambda = { this, arCheckRef, pattractKeyword };
        FUN_14041bd90(keywordA, kLambda);
    }
    return pattractKeyword;
}
}   // namespace f4m_1403f72a0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
