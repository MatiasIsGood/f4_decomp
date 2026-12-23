// src/f4staging/f4blk_1423f0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cstddef>

// @f4 0x1423f1e20
namespace f4m_1423f1e20 {
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry;
class EntryData;
class Context;
} } }
namespace Scaleform { namespace Render { namespace TreeText {
class NodeData;
} } }

Scaleform::Render::ContextImpl::Entry* FUN_1423f1e20(
    Scaleform::Render::TreeText::NodeData* source,
    Scaleform::Render::ContextImpl::Context* context);

namespace Scaleform { namespace Render { namespace ContextImpl {

class Allocator {
public:
    virtual void* slot00() = 0;
    virtual void* slot01() = 0;
    virtual void* slot02() = 0;
    virtual void* slot03() = 0;
    virtual void* slot04() = 0;
    virtual void* slot05() = 0;
    virtual void* slot06() = 0;
    virtual void* slot07() = 0;
    virtual void* slot08() = 0;
    virtual void* slot09() = 0;
    virtual void* Alloc(std::size_t size, std::size_t align) = 0;
};

class Context {
public:
    Allocator* allocator;

private:
    Entry* createEntryHelper(EntryData* data);
    friend Entry* f4m_1423f1e20::FUN_1423f1e20(TreeText::NodeData*, Context*);
};

template <class T>
struct NonlocalCloneArg {
    T* source;
    explicit NonlocalCloneArg(T* s) : source(s) {}
    NonlocalCloneArg(const NonlocalCloneArg& other) : source(other.source) {}
};

} } }

namespace Scaleform { namespace Render { namespace TreeText {

class NodeData {
public:
    NodeData(ContextImpl::NonlocalCloneArg<NodeData> arg);
};

} } }

Scaleform::Render::ContextImpl::Entry* FUN_1423f1e20(
    Scaleform::Render::TreeText::NodeData* source,
    Scaleform::Render::ContextImpl::Context* context)
{
    Scaleform::Render::ContextImpl::NonlocalCloneArg<
        Scaleform::Render::TreeText::NodeData> arg(source);
    Scaleform::Render::ContextImpl::Allocator* allocator = context->allocator;
    void* memory = allocator->Alloc(0xb0, 0);
    Scaleform::Render::TreeText::NodeData* clone =
        static_cast<Scaleform::Render::TreeText::NodeData*>(memory);
    if (clone) {
        ::new (static_cast<void*>(clone))
            Scaleform::Render::TreeText::NodeData(arg);
    }
    return context->createEntryHelper(
        reinterpret_cast<Scaleform::Render::ContextImpl::EntryData*>(clone));
}
}   // namespace f4m_1423f1e20

// @f4 0x1423f1f50
namespace f4m_1423f1f50 {
// src: PC_PDB_2019 0x1423f1f50
// TreeText reports the alignment of the paragraph format of the text it renders. TreeText objects live in 4 KB
// pages whose 0x38-byte header is followed by one 56-byte slot per object, so the object's slot index follows
// from its address inside the page. A page slot carries the text object of the page's tree (at 0x90), and the
// text object holds the styled text (at 0x10) the paragraph format is read from.

namespace Scaleform { namespace Render {

namespace Text
{
    class TextFormat;

    class ParagraphFormat
    {
    public:
        void*    pTextFormat;   // 0x00
        int      RefCount;      // 0x08
        uint64_t Param0;        // 0x10
        uint64_t Param1;        // 0x18
        uint16_t Leading;       // 0x20
        uint16_t Flags;         // 0x22: bit 0 = alignment set, bits 9-10 = alignment kind
        uint16_t Reserved;      // 0x24

        ParagraphFormat()
            : pTextFormat(0), RefCount(1), Param0(0), Param1(0), Leading(0), Flags(0) {}
        ~ParagraphFormat();
    };

    class StyledText
    {
    public:
        void GetTextAndParagraphFormat(TextFormat* pformat, ParagraphFormat* pparaformat,
                                       uint64_t start, uint64_t end);
    };
}

class TreeNode
{
public:
    unsigned char Data[0x38];
};

class TreeTextObject
{
public:
    unsigned char Reserved[0x10];
    Text::StyledText* pStyledText;  // 0x10
};

class TreeTextSlot
{
public:
    unsigned char Reserved[0x90];
    TreeTextObject* pTextObject;    // 0x90
};

class TreeTextSlotList
{
public:
    unsigned char Reserved[0x28];
    TreeTextSlot* Slots[1];         // 0x28
};

class TreeTextPage
{
public:
    unsigned char Reserved[0x20];
    TreeTextSlotList* pSlots;       // 0x20
};

class TreeText : public TreeNode
{
public:
    enum Alignment
    {
        Align_Left = 0,
        Align_Center = 1,
        Align_Right = 2,
        Align_Justify = 3
    };

    Alignment GetAlignment() const;
};

TreeText::Alignment TreeText::GetAlignment() const
{
    uintptr_t address = reinterpret_cast<uintptr_t>(this);
    uintptr_t pageAddress = address & ~static_cast<uintptr_t>(0xFFF);
    unsigned slotIndex = static_cast<unsigned>((static_cast<intptr_t>(address - pageAddress) - 0x38)
                                             / static_cast<intptr_t>(sizeof(TreeText)));

    TreeTextSlot* pslot = reinterpret_cast<const TreeTextPage*>(pageAddress)->pSlots->Slots[slotIndex];
    if (pslot->pTextObject)
    {
        Text::ParagraphFormat parafmt;
        pslot->pTextObject->pStyledText->GetTextAndParagraphFormat(0, &parafmt, 0, static_cast<uint64_t>(-1));

        Alignment alignment = Align_Center;
        if (parafmt.Flags & 1)
        {
            switch ((parafmt.Flags >> 9) & 3)
            {
            case 1:
                break;
            case 2:
                alignment = Align_Justify;
                break;
            case 3:
                alignment = Align_Right;
                break;
            default:
                alignment = Align_Left;
                break;
            }
        }
        else
            alignment = Align_Left;
        return alignment;
    }
    return Align_Left;
}

}}
}   // namespace f4m_1423f1f50
