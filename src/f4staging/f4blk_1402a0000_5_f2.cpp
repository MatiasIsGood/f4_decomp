// src/f4staging/f4blk_1402a0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include "BSTArray.h"

// @f4 0x1402a5700
namespace f4m_1402a5700 {
struct TintValue
{
    virtual void Destroy();
    virtual float GetOpacity() const;
};

struct TintEntry
{
    std::aligned_storage<0x12, 2>::type entryState;
    uint8_t opacityPercent;
};

bool FUN_1402a5700(const TintEntry* entry, const TintValue* value)
{
    const float opacity = static_cast<float>(entry->opacityPercent);
    if (opacity == value->GetOpacity() * 100.0f)
        return true;
    return false;
}
}   // namespace f4m_1402a5700

// @f4 0x1402a5a80
namespace f4m_1402a5a80 {
class BGSColorForm
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t color;
    uint32_t unk34;
    uint64_t unk38;
    uint32_t flags;
};

namespace BGSCharacterTint
{
    namespace Template
    {
        struct ColorValue
        {
            BGSColorForm* color;
            float alpha;
            uint32_t unk0C;
            uint16_t templateIndex;
            uint16_t unk12;
            uint32_t unk14;
        };

        struct ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase
        {
        };

        // A template's tint entry (the palette layout: default colour index and colour list).
        class Entry
        {
        public:
            virtual ~Entry();
            virtual float GetDefaultValue() const;

            uint64_t unk08;
            uint64_t unk10;
            int32_t slot;
            uint32_t unk1C;
            uint64_t unk20;
            uint32_t defaultColor;
            uint32_t unk2C;
            ColorValueArray colors;

            uint32_t GetColor() const
            {
                uint32_t result = 0xffffff;
                if (defaultColor < colors.size)
                {
                    BGSColorForm* form = static_cast<const ColorValue*>(colors.data)[defaultColor].color;
                    if (form)
                    {
                        if (form->flags & 2)
                            result = 0;
                        else
                            result = form->color;
                    }
                }
                return result;
            }
            uint16_t GetTemplateIndex() const
            {
                uint16_t result = 0xffff;
                if (defaultColor < colors.size)
                    result = static_cast<const ColorValue*>(colors.data)[defaultColor].templateIndex;
                return result;
            }
        };
    }

    class Entry
    {
    public:
        virtual ~Entry();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual bool FUN_1402a5a80(const Template::Entry* templ);
        virtual int32_t GetType() const;

        uint64_t unk08;
        uint16_t unk10;
        uint8_t value;
    };

    class PaletteEntry : public Entry
    {
    public:
        bool FUN_1402a5a80(const Template::Entry* templ);

        uint32_t color;
        uint16_t colorID;
    };
}

// Slot ranges of the template entries: below 7, 7 to 20, and 21 and up.
inline int32_t GetSlotType(int32_t slot)
{
    int32_t type = 0;
    if (slot >= 7)
        type = (slot >= 21) + 1;
    return type;
}

// True when this palette entry still holds the template's defaults: same entry
// type, same value (percent of the default), same colour and colour index.
bool BGSCharacterTint::PaletteEntry::FUN_1402a5a80(const Template::Entry* templ)
{
    if (GetType() == GetSlotType(templ->slot) && value == templ->GetDefaultValue() * 100.0f &&
        color == templ->GetColor() && colorID == templ->GetTemplateIndex())
        return true;
    return false;
}
}   // namespace f4m_1402a5a80
