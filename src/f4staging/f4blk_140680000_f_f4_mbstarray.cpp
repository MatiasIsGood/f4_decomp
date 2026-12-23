// src/f4staging/f4blk_140680000_f_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

// @f4 0x14068fe40
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14068fe40 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiColor: r, g, b)
class NiColor
{
public:
    NiColor(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f) { r = fR; g = fG; b = fB; }
    NiColor operator*(float fScalar) const
    {
        NiColor result = *this;
        result.r *= fScalar;
        result.g *= fScalar;
        result.b *= fScalar;
        return result;
    }
    NiColor operator+(const NiColor& c) const
    {
        NiColor result = *this;
        result.r += c.r;
        result.g += c.g;
        result.b += c.b;
        return result;
    }

    float r;
    float g;
    float b;
};

class TESNPC;

namespace BGSCharacterTint
{
    enum EntrySlot { kSlot_SkinTone = 12 };

    namespace Template { class Groups; }

    // src: reasoned (a tint layer; the colour sits at +0x18)
    class Entry
    {
    public:
        virtual ~Entry();
        char cPad08[0x10];
        uint32_t uiColor;   // 0x18
    };

    // src: PC_PDB_2019 (Entries: the array of tint layers)
    class Entries : public BSTArray<Entry*, BSTArrayHeapAllocator>
    {
    public:
        Entries() { size = 0; }
        ~Entries()
        {
            Clear();
            // the base array's own release
            if (data)
            {
                Deallocate();
                size = 0;
            }
        }
        // @f4-second-body 0x1402aa9c0
        void Clear()
        {
            Entry** ppBegin = static_cast<Entry**>(data);
            if (!size)
                ppBegin = 0;
            Entry** ppEnd = 0;
            if (size)
                ppEnd = static_cast<Entry**>(data) + size;
            for (Entry** pp = ppBegin; pp != ppEnd; ++pp)
                delete *pp;
            if (data)
            {
                Deallocate();
                size = 0;
            }
        }
        void CopyFrom(const Entries& arSource);
        void MakeContiguous(const Template::Groups* apGroups);
        Entry* GetFirstEntryForSlot(const Template::Groups* apGroups, EntrySlot aeSlot) const;
    };
}

class TESNPC
{
public:
    const BGSCharacterTint::Template::Groups* GetTintingTemplate() const;
    char cPad[0x300];
    BGSCharacterTint::Entries* pTintingData;   // 0x300
};

class Actor
{
public:
    TESNPC* GetNPC() const;
};

class PlayerCharacter : public Actor
{
public:
    char cPad[0xd00];
    BGSCharacterTint::Entries* pTintingData;   // 0xd00
};

extern PlayerCharacter* DAT_145aa4388;   // the player
extern float DAT_143734258;    // the share of the first NPC's skin tone (0.5)

namespace BSFaceGenUtils
{
    NiColor GetBlendedSkinTone(const TESNPC& arNPC1, const TESNPC& arNPC2);
}

// src: PC_PDB_2019 0x14068fe40
NiColor BSFaceGenUtils::GetBlendedSkinTone(const TESNPC& arNPC1, const TESNPC& arNPC2)
{
    BGSCharacterTint::Entries ktintEntries1;
    if (&arNPC1 == DAT_145aa4388->GetNPC())
        ktintEntries1.CopyFrom(*DAT_145aa4388->pTintingData);
    else if (arNPC1.pTintingData)
        ktintEntries1.CopyFrom(*arNPC1.pTintingData);
    ktintEntries1.MakeContiguous(arNPC1.GetTintingTemplate());

    BGSCharacterTint::Entries ktintEntries2;
    if (&arNPC2 == DAT_145aa4388->GetNPC())
        ktintEntries2.CopyFrom(*DAT_145aa4388->pTintingData);
    else if (arNPC2.pTintingData)
        ktintEntries2.CopyFrom(*arNPC2.pTintingData);
    ktintEntries2.MakeContiguous(arNPC2.GetTintingTemplate());

    BGSCharacterTint::Entry* pEntry1 = ktintEntries1.GetFirstEntryForSlot(arNPC1.GetTintingTemplate(), BGSCharacterTint::kSlot_SkinTone);
    BGSCharacterTint::Entry* pEntry2 = ktintEntries2.GetFirstEntryForSlot(arNPC2.GetTintingTemplate(), BGSCharacterTint::kSlot_SkinTone);

    uint32_t uiColor1 = pEntry1 ? pEntry1->uiColor : pEntry2 ? pEntry2->uiColor : 0xFFFFFFFF;
    uint32_t uiColor2 = 0xFFFFFFFF;
    if (pEntry2)
        uiColor2 = pEntry2->uiColor;
    else if (pEntry1)
        uiColor2 = pEntry1->uiColor;
    NiColor kColor1((uiColor1 & 0xff) * (1.0f / 255.0f), ((uiColor1 >> 8) & 0xff) * (1.0f / 255.0f), ((uiColor1 >> 16) & 0xff) * (1.0f / 255.0f));
    NiColor kColor2((uiColor2 & 0xff) * (1.0f / 255.0f), ((uiColor2 >> 8) & 0xff) * (1.0f / 255.0f), ((uiColor2 >> 16) & 0xff) * (1.0f / 255.0f));
    return kColor1 * DAT_143734258 + kColor2 * (1.0f - DAT_143734258);
}
}   // namespace f4m_14068fe40
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
