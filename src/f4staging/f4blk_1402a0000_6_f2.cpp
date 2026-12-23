// src/f4staging/f4blk_1402a0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x1402a6450
namespace f4m_1402a6450 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        const T* operator->() const { return pCurrent; }
        const T& operator*() const { return *pCurrent; }

        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BGSColorForm: the colour at 0x30, the flags at 0x40)
class BGSColorForm
{
public:
    unsigned int GetColor() const { return (uiFlags & 2) ? 0 : uiColor; }

    char cFormData[0x30];
    unsigned int uiColor;   // 0x30
    char cColorData[0x0c];
    unsigned int uiFlags;   // 0x40
};

namespace BGSCharacterTint
{
    namespace Template
    {
        // src: PC_PDB_2019 (BGSCharacterTint::Template::Entry; only its size is needed here)
        class Entry
        {
        public:
            char cEntryData[0x20];
        };

        // src: PC_PDB_2019 (BGSCharacterTint::Template::Palette, 72 bytes)
        class Palette : public Entry
        {
        public:
            // One colour of the palette: its colour form, lookup value and id (24 bytes; field names assumed).
            struct ColorValue
            {
                BGSColorForm* pColor;
                float fValue;
                unsigned int uiBlendOperation;
                unsigned short usID;
            };

            unsigned short GetSwatchIDForColor(unsigned int auiColor, float aLookupValue) const;

            BSFixedString cMaskTextureName;            // 0x20
            unsigned int uiDefaultIndex;               // 0x28
            BSTArray<ColorValue> ColorValuesA;         // 0x30
        };

        // The id of the palette entry with this colour (the last one with the colour when none also has the lookup value),
        // or 0xffff.
        // src: PC_PDB_2019 0x1402a6450
        unsigned short Palette::GetSwatchIDForColor(unsigned int auiColor, float aLookupValue) const
        {
            unsigned short usID = 0xffff;
            for (BSTArray<ColorValue>::const_iterator it = ColorValuesA.begin(), itEnd = ColorValuesA.end(); it != itEnd; ++it)
            {
                if (it->pColor && it->pColor->GetColor() == auiColor)
                {
                    usID = it->usID;
                    if (aLookupValue == it->fValue)
                        break;
                }
            }
            return usID;
        }
    }
}
}   // namespace f4m_1402a6450

// @f4 0x1402a64c0
namespace f4m_1402a64c0 {
// src: RTTI
class BGSColorForm
{
public:
    // src: modding community
    enum { kRemapping = 1 << 1 };

    // src: reasoned names from the form layout
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    unsigned int color;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3C;
    unsigned int colorFlags;

    unsigned int GetColor() const
    {
        return (colorFlags & kRemapping) != 0 ? 0 : color;
    }
};

// src: PC_PDB_2019 0x1402ab1f0
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(const T* item) : item(item) {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    const T* operator->() const { return item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    const T* item; // src: reasoned name for the current array item
};

// src: PC_PDB_2019 0x1402a64c0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> const_iterator;

    const_iterator begin() const
    {
        return this->size == 0 ? nullptr : static_cast<const T*>(this->data);
    }

    const_iterator end() const
    {
        return this->size == 0 ? nullptr : static_cast<const T*>(this->data) + this->size;
    }
};

// src: PC_PDB_2019 0x1402a64c0
namespace BGSCharacterTint
{
    enum BlendOp
    {
        kDefaultBlendOp = 0 // src: reasoned name for the fallback blend operation
    };

    namespace Template
    {
        class Entry
        {
            // src: reasoned names from the base layout
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
        };

        class Palette : public Entry
        {
        public:
            struct ColorValue
            {
                // src: reasoned names from palette color matching
                BGSColorForm* colorForm;
                float lookupValue;
                BlendOp blendOp;
                uint64_t unk10;
            };

            BlendOp GetBlendOpForColor(unsigned int aColor, float aLookupValue) const;

        private:
            const char* cMaskTextureName;
            unsigned int uiDefaultIndex;
            BSTArray<ColorValue, BSTArrayHeapAllocator> ColorValuesA;
        };
    }
}

// src: PC_PDB_2019 0x1402a64c0
BGSCharacterTint::BlendOp BGSCharacterTint::Template::Palette::GetBlendOpForColor(
    unsigned int aColor, float aLookupValue) const
{
    BlendOp blendOp = kDefaultBlendOp;
    auto colorValue = ColorValuesA.begin();
    const auto end = ColorValuesA.end();
    for (; colorValue != end; ++colorValue)
    {
        if (colorValue->colorForm && colorValue->colorForm->GetColor() == aColor)
        {
            blendOp = colorValue->blendOp;
            if (aLookupValue == colorValue->lookupValue)
                break;
        }
    }
    return blendOp;
}
}   // namespace f4m_1402a64c0
