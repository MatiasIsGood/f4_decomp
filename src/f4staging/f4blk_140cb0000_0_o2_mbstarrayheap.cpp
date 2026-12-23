// src/f4staging/f4blk_140cb0000_0_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140cb04e0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140cb04e0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

class BGSColorForm;

namespace BGSCharacterTint
{
// A tint the actor has applied.  src: PC_PDB_2019 (class names); the color's offset is reasoned from the reads here
class Entry
{
public:
    virtual ~Entry();

    char pad08[0x10];
    unsigned int uiColor;  // 0x18
};

class Entries
{
public:
    Entry* GetEntryByID(unsigned short ausID) const;
};

namespace Template
{
enum ENTRY_TYPE
{
    ENTRY_TYPE_PALETTE_FIRST = 7,
    ENTRY_TYPE_PALETTE_LAST = 13,
    ENTRY_TYPE_PALETTE_SKIN = 15
};

class Entry
{
public:
    virtual ~Entry();
    virtual float GetDefaultValue() const;

    char pad08[0x10];
    unsigned int eType;   // 0x18
    unsigned short usID;  // 0x1C
};

class Palette : public Entry
{
public:
    // One color choice of the palette.  src: PC_PDB_2019 (struct name, 24 bytes); only the color form is read here
    struct ColorValue
    {
        const BGSColorForm* pColorForm;
        char pad08[0x10];
    };

    unsigned int GetDefaultColor() const;
    unsigned short GetDefaultSwatchID() const;
    unsigned int GetTintingSwatchIndex(unsigned short ausSwatchID) const;

    char pad20[0x10];
    BSTArray<ColorValue, BSTArrayHeapAllocator> ColorValuesA;  // 0x30
};
}
}

// src: PC_PDB_2019 (class name); only the color read here is declared
class BGSColorForm
{
public:
    unsigned int GetColor() const { return (iFlags & 2) ? 0 : uiColor; }

    char pad00[0x30];
    unsigned int uiColor;  // 0x30
    char pad34[0xC];
    unsigned int iFlags;   // 0x40
};

class TESNPC
{
public:
    char pad000[0x300];
    BGSCharacterTint::Entries* pTintingEntries;  // 0x300
};

class Actor
{
public:
    TESNPC* GetNPC() const;
};

class PlayerCharacter : public Actor
{
public:
    char pad000[0xD00];
    BGSCharacterTint::Entries* pTintingEntries;  // 0xD00
};

extern PlayerCharacter* DAT_145aa4388;

class BGSChargenUtils
{
public:
    unsigned int GetFaceExtraColorIndex(unsigned int aGroupIndex, unsigned int aEntryIndex) const;

    char pad000[0x58];
    Actor& rTargetActor;                                                                                     // 0x58
    TESNPC* pTargetNPC;                                                                                      // 0x60
    char pad068[0x370 - 0x68];
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator> FaceExtraEntriesA;  // 0x370
};

// src: PC_PDB_2019 0x140cb04e0
unsigned int BGSChargenUtils::GetFaceExtraColorIndex(unsigned int aGroupIndex, unsigned int aEntryIndex) const
{
    using namespace BGSCharacterTint::Template;
    unsigned int uiIndex = static_cast<unsigned int>(-1);
    if (aGroupIndex < FaceExtraEntriesA.GetSize())
    {
        const BSTArray<const Entry*, BSTArrayHeapAllocator>* pEntries = FaceExtraEntriesA[aGroupIndex];
        if (pEntries && aEntryIndex < pEntries->GetSize())
        {
            const Entry* pEntry = (*pEntries)[aEntryIndex];
            if (pEntry && ((pEntry->eType >= ENTRY_TYPE_PALETTE_FIRST && pEntry->eType <= ENTRY_TYPE_PALETTE_LAST) ||
                           pEntry->eType == ENTRY_TYPE_PALETTE_SKIN))
            {
                const Palette* pPalette = static_cast<const Palette*>(pEntry);
                unsigned int uiColor;
                if (DAT_145aa4388->GetNPC() == pTargetNPC)
                {
                    const BGSCharacterTint::Entries* pPlayerTints = DAT_145aa4388->pTintingEntries;
                    const BGSCharacterTint::Entry* pTint = pPlayerTints->GetEntryByID(pPalette->usID);
                    if (pTint)
                        uiColor = pTint->uiColor;
                    else if (pPalette->GetDefaultValue() > 0.0f)
                        uiColor = pPalette->GetDefaultColor();
                    else
                        uiColor = static_cast<unsigned int>(-1);
                }
                else
                {
                    const BGSCharacterTint::Entry* pTint =
                        pTargetNPC->pTintingEntries ? pTargetNPC->pTintingEntries->GetEntryByID(pPalette->usID) : 0;
                    uiColor = pTint ? pTint->uiColor : static_cast<unsigned int>(-1);
                }
                for (unsigned int i = 0; uiIndex == static_cast<unsigned int>(-1) && i < pPalette->ColorValuesA.GetSize(); ++i)
                {
                    if (uiColor == pPalette->ColorValuesA[i].pColorForm->GetColor())
                        uiIndex = i;
                }
                if (uiIndex == static_cast<unsigned int>(-1))
                    uiIndex = pPalette->GetTintingSwatchIndex(pPalette->GetDefaultSwatchID());
            }
        }
    }
    return uiIndex;
}
}   // namespace f4m_140cb04e0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
