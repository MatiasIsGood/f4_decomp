// src/f4staging/f4blk_140050000_2_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "TESForm.h"

// @f4 0x1400521e0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1400521e0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1400521e0 (function name and the parameters)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template over the kit's allocator and base: the index operator)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (base, member, the restricted-keyword test; the size, 0x28)
class BGSKeyword : public TESForm
{
public:
    bool QRestrictedKeyword() const { return ((iFormFlags >> 15) & 1) ? true : false; }

    BSFixedString cFormEditorID;  // 20
};

// src: PDB 1.10.155 (struct, members, GetKeywordChance with its parameter; the size, 0x28)
struct INSTANCE_FILTER
{
    unsigned int GetKeywordChance(BGSKeyword* apKeyword) const;

    unsigned int uiLevelOverride;      // 00
    unsigned char cTierStartLevel;     // 04
    unsigned char cAltLevelsPerTier;   // 05
    bool bEpic;                        // 06
    unsigned char unknown007;          // 07
    uint8_t unknown008[0x20];          // 08
};

// src: PDB 1.10.155 (base, virtual slots 7 and 8, member; the size, 0x10)
class TESFullName : public BaseFormComponent
{
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;

    uint8_t unknown008[0x8];  // 08
};

class lambda_00bed3d4bc4d503c5df92f8c14dfc872;

namespace BGSMod
{
    // src: PDB 1.10.155 (the BSTDataBuffer<2, BSDataBufferHeapAllocator> base's members; the size, 0x10)
    class Container
    {
    public:
        void* pBuffer;             // 00
        unsigned int uiSize;       // 08
        uint8_t unknown00c[0x4];   // 0c
    };

    namespace Template
    {
        class Items;

        // src: PDB 1.10.155 (bases, the destructor, GetParentItem, members at their offsets; the size, 0x38)
        class Item : public TESFullName, public Container
        {
        public:
            virtual ~Item();

            Item* GetParentItem() const;

            // BGSMod::Template::Item::ForNameKeyword<<lambda_00bed3d4bc4d503c5df92f8c14dfc872> > (src: PDB 1.10.155 0x1400521e0): the
            // shared map has no name for this template instance, so it is reached through its placeholder.
            void FUN_1400521e0(lambda_00bed3d4bc4d503c5df92f8c14dfc872 aFunctor, bool abRecurse) const;

            Items* pParentTemplate;         // 20
            BGSKeyword** pNameKeywordA;     // 28
            unsigned short usParent;        // 30
            unsigned char cLevelMin;        // 32
            unsigned char cLevelMax;        // 33
            unsigned char cKeywords;        // 34
            unsigned char cTierStartLevel;  // 35
            unsigned char cAltLevelsPerTier;  // 36
            bool bDefault : 1;              // 37 bit 0
            bool bFullNameEditorOnly : 1;   // 37 bit 1
        };

        // src: PDB 1.10.155 (base, member; the size, 0x20)
        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Item*, BSTArrayHeapAllocator> ItemA;  // 08
        };
    }
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BGSMod::Template::Item::PassesFilter. It records whether the keyword passes the filter and stops the iteration when it does not.
// src: PDB 1.10.155 (the closure's captures and its call operator with its parameter)
class lambda_00bed3d4bc4d503c5df92f8c14dfc872
{
public:
    lambda_00bed3d4bc4d503c5df92f8c14dfc872(bool& _Bpasses, const INSTANCE_FILTER& _ArFilter) : bpasses(_Bpasses), arFilter(_ArFilter) {}

    BSContainer::ForEachResult operator()(BGSKeyword* apKey) const
    {
        if (apKey && apKey->QRestrictedKeyword())
            bpasses = arFilter.GetKeywordChance(apKey) != 0;
        return bpasses ? BSContainer::Continue : BSContainer::Stop;
    }

    bool& bpasses;                      // 00
    const INSTANCE_FILTER& arFilter;    // 08
};

// src: PC_PDB_2019 0x140050bd0
inline BGSMod::Template::Item* BGSMod::Template::Item::GetParentItem() const
{
    if (pParentTemplate && usParent != 0xffff)
        return pParentTemplate->ItemA[usParent];
    return 0;
}

// src: PDB 1.10.155 0x1400521e0
void BGSMod::Template::Item::FUN_1400521e0(lambda_00bed3d4bc4d503c5df92f8c14dfc872 aFunctor, bool abRecurse) const
{
    if (cKeywords)  // Q14: a redundant test of the key count (the loop below already ends at zero), kept for the bytes; without it the target DIFFERS (measured)
    {
        for (unsigned int uiKeyword = 0; uiKeyword < cKeywords; ++uiKeyword)
        {
            if (aFunctor(pNameKeywordA[uiKeyword]) != BSContainer::Continue)
                return;
        }
    }

    Item* pParentItem = 0;
    if (abRecurse)
    {
        pParentItem = abRecurse ? GetParentItem() : 0;  // Q14: abRecurse is already known here, tested again for the bytes; without it the target DIFFERS (measured)
        if (pParentItem)
            pParentItem->FUN_1400521e0(aFunctor, abRecurse);
    }
}
}   // namespace f4m_1400521e0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
