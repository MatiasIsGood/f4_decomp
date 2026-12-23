// src/f4staging/f4blk_1422e0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422ed3d0
namespace f4m_1422ed3d0 {
namespace Scaleform {

typedef uint8_t UInt8;
typedef uint16_t UInt16;
typedef int16_t SInt16;
typedef uint32_t UInt32;
typedef size_t UPInt;

static const UPInt SF_MAX_UPINT = ~UPInt(0);

class MemoryHeap;

class String {
public:
    void* pData;
};

class StringDH {
public:
    void* pData;
    MemoryHeap* pHeap;
};

namespace Render {

struct Color {
    UInt32 Raw;
};

namespace Text {

class Allocator;

class TextFormat {
public:
    enum {
        PresentMask_Color = 1,
        PresentMask_FontSize = 8
    };

    TextFormat(MemoryHeap* pheap);
    ~TextFormat();
    TextFormat& operator=(const TextFormat& src);

    void SetBold(bool bold);
    void SetItalic(bool italic);
    void SetUnderline(bool underline);
    void SetFontName(const String& fontName);

    void SetColor(Color c) {
        ColorV = c.Raw;
        PresentMask |= PresentMask_Color;
    }
    void SetFontSize(float fontSize) {
        FontSize = (fontSize < 3276.8f) ? UInt16(fontSize * 20) : UInt16(65535);
        PresentMask |= PresentMask_FontSize;
    }

    Allocator* pAllocator;
    unsigned RefCount;
    StringDH FontList;
    StringDH Url;
    void* pImageDesc;
    void* pFontHandle;
    UInt32 ColorV;
    SInt16 LetterSpacing;
    UInt16 FontSize;
    UInt8 FormatFlags;
    UInt16 PresentMask;
};

class ParagraphFormat {
public:
    enum AlignType {
        Align_Left = 0,
        Align_Right = 1,
        Align_Justify = 2,
        Align_Center = 3
    };
    enum {
        PresentMask_Alignment = 1,
        Mask_Align = 0x600,
        Shift_Align = 9
    };

    ParagraphFormat()
        : pAllocator(0), RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0), LeftMargin(0),
          RightMargin(0), PresentMask(0) {}
    ~ParagraphFormat();
    ParagraphFormat& operator=(const ParagraphFormat& src);

    void SetAlignment(AlignType align) {
        PresentMask = UInt16((PresentMask & ~Mask_Align) | ((align << Shift_Align) & Mask_Align));
        PresentMask |= PresentMask_Alignment;
    }

    Allocator* pAllocator;
    unsigned RefCount;
    unsigned* pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    UInt16 PresentMask;
};

class StyledText {
public:
    void SetDefaultTextFormat(const TextFormat& defaultTextFmt);
    void SetDefaultParagraphFormat(const ParagraphFormat& defaultParagraphFmt);
};

class DocView {
public:
    enum ViewVAlignment {
        VAlign_None = 0,
        VAlign_Top = 1,
        VAlign_Bottom = 2,
        VAlign_Center = 3
    };
    enum {
        Flags_Multiline = 4,
        RTFlags_ReformatReq = 1
    };

    class DocumentText : public StyledText {
    };

    void SetTextFormat(const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = SF_MAX_UPINT);
    void SetParagraphFormat(const ParagraphFormat& fmt, UPInt startPos = 0, UPInt endPos = SF_MAX_UPINT);
    void SetWordWrap();

    void SetMultiline() { Flags |= Flags_Multiline; }
    void SetVAlignment(ViewVAlignment valign) {
        AlignProps = UInt8((AlignProps & ~0xC) | ((valign & 3) << 2));
        RTFlags |= RTFlags_ReformatReq;
    }
    StyledText* GetStyledText() const { return pDocument; }

    void* pVTable;
    UInt32 RefCount;
    DocumentText* pDocument;
    UInt8 Pad18[0x130];
    UInt8 Flags;
    UInt8 AlignProps;
    UInt8 FlagsEx;
    UInt8 RTFlags;
};

}
}

namespace GFx {

class DrawText {
public:
    enum Alignment {
        Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment {
        VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle {
        Normal,
        Bold,
        Italic,
        BoldItalic
    };
};

class DrawTextManagerImpl;

class DrawTextManager {
public:
    struct TextParams {
        Render::Color TextColor;
        DrawText::Alignment HAlignment;
        DrawText::VAlignment VAlignment;
        DrawText::FontStyle FontStyle;
        float FontSize;
        String FontName;
        bool Underline;
        bool Multiline;
        bool WordWrap;
    };

protected:
    void SetTextParams(Render::Text::DocView* pdoc, const TextParams& txtParams, const Render::Text::TextFormat* tfmt,
                       const Render::Text::ParagraphFormat* pfmt);

    void* pVTable;
    UInt32 RefCount;
    void* pStateBag;
    DrawTextManagerImpl* pImpl;
    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x1422ed3d0
void DrawTextManager::SetTextParams(Render::Text::DocView* pdoc, const TextParams& txtParams,
                                    const Render::Text::TextFormat* tfmt, const Render::Text::ParagraphFormat* pfmt)
{
    Render::Text::TextFormat textFmt(pHeap);
    Render::Text::ParagraphFormat paraFmt;
    if (tfmt)
        textFmt = *tfmt;
    if (pfmt)
        paraFmt = *pfmt;

    textFmt.SetColor(txtParams.TextColor);
    switch (txtParams.FontStyle) {
    case DrawText::Normal:
        textFmt.SetBold(false);
        textFmt.SetItalic(false);
        break;
    case DrawText::Bold:
        textFmt.SetBold(true);
        textFmt.SetItalic(false);
        break;
    case DrawText::Italic:
        textFmt.SetBold(false);
        textFmt.SetItalic(true);
        break;
    case DrawText::BoldItalic:
        textFmt.SetBold(true);
        textFmt.SetItalic(true);
        break;
    }
    textFmt.SetFontName(txtParams.FontName);
    textFmt.SetFontSize(txtParams.FontSize);
    textFmt.SetUnderline(txtParams.Underline);

    Render::Text::ParagraphFormat::AlignType align;
    switch (txtParams.HAlignment) {
    case DrawText::Align_Right:
        align = Render::Text::ParagraphFormat::Align_Right;
        break;
    case DrawText::Align_Center:
        align = Render::Text::ParagraphFormat::Align_Center;
        break;
    case DrawText::Align_Justify:
        align = Render::Text::ParagraphFormat::Align_Justify;
        break;
    default:
        align = Render::Text::ParagraphFormat::Align_Left;
    }
    paraFmt.SetAlignment(align);

    Render::Text::DocView::ViewVAlignment valign;
    switch (txtParams.VAlignment) {
    case DrawText::VAlign_Center:
        valign = Render::Text::DocView::VAlign_Center;
        break;
    case DrawText::VAlign_Bottom:
        valign = Render::Text::DocView::VAlign_Bottom;
        break;
    default:
        valign = Render::Text::DocView::VAlign_Top;
    }
    pdoc->SetVAlignment(valign);

    if (txtParams.Multiline) {
        pdoc->SetMultiline();
        if (txtParams.WordWrap)
            pdoc->SetWordWrap();
    }
    pdoc->SetTextFormat(textFmt);
    pdoc->SetParagraphFormat(paraFmt);
    pdoc->GetStyledText()->SetDefaultTextFormat(textFmt);
    pdoc->GetStyledText()->SetDefaultParagraphFormat(paraFmt);
}

}
}
}   // namespace f4m_1422ed3d0

// @f4 0x1422ed8f0
namespace f4m_1422ed8f0 {
extern void* DAT_142ee89d0;

namespace Scaleform {

// src: PC_PDB_2019
class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore() {}

    volatile int RefCount;
};

namespace GFx {

class LoadProcess;
struct TagInfo;

// src: PC_PDB_2019 0x1421369a0
bool RegisterTagLoader(unsigned tagType, void (*loader)(LoadProcess*, const TagInfo&));

namespace AS3 {
// src: PC_PDB_2019 0x1422eed60
void SymbolClassLoader(LoadProcess* p, const TagInfo& tag);
// src: PC_PDB_2019 0x1422ee9b0
void DoAbcLoader(LoadProcess* p, const TagInfo& tag);
}

// Support state shared by the script back ends; the state type lives after the count.
// src: PC_PDB_2019
class ASSupport : public RefCountImplCore
{
public:
    int SType;
};

// src: PC_PDB_2019
class AS3Support : public ASSupport
{
public:
    AS3Support();
};

// src: PC_PDB_2019 0x1422ed8f0
AS3Support::AS3Support()
{
    SType = 0x27;
    *reinterpret_cast<void**>(this) = &DAT_142ee89d0;
    RegisterTagLoader(76, AS3::SymbolClassLoader);
    RegisterTagLoader(82, AS3::DoAbcLoader);
}

}
}
}   // namespace f4m_1422ed8f0

// @f4 0x1422ed980
namespace f4m_1422ed980 {
extern void* DAT_142ee8a58[];
void FUN_142122aa0(void*, void*, int, int);
void FUN_1421236f0(void*);

namespace Scaleform {
class RefCountImplCore {
public:
    volatile int RefCount;
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};
}

struct Object_2ed980 : public Scaleform::RefCountImplCore
{
    unsigned char m10;
    uint8_t pad11[0x7];
    int m18;
    unsigned char m1c;
    uint8_t pad1d[0x3];
    unsigned char m20;
    Object_2ed980(void* apArg2, int apArg3, int apArg4);
};
Object_2ed980::Object_2ed980(void* apArg2, int apArg3, int apArg4)
{
        *(void***)this = DAT_142ee8a58;
        FUN_142122aa0(&m10, apArg2, apArg3, apArg4);
        m18 = apArg4;
        m1c = (unsigned char)apArg3;
        FUN_1421236f0(&m20);
}
}   // namespace f4m_1422ed980
