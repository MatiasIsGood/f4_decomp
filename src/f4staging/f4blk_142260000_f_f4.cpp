// src/f4staging/f4blk_142260000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14226fb00
namespace f4m_14226fb00 {
namespace Scaleform {

class RefCountNTSImplCore {
protected:
    mutable int refCount;
public:
    virtual ~RefCountNTSImplCore() {}
};

class RefCountNTSImpl : public RefCountNTSImplCore {
public:
    void AddRef() const { ++refCount; }
    void Release() const;  // 0x14210ecb0
};

struct StringData {
    uint64_t data;
    uint64_t sizeAndFlags;
};

template <class C>
class Ptr {
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(C* pobj) {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src) {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() {
        if (pObject) pObject->Release();
    }
    operator C*() const { return pObject; }
};

namespace Render {
namespace Text {

struct HTMLImageTagDesc : RefCountNTSImpl {
    uint8_t reservedRest[112 - 16];
};

struct FontHandle {};

class TextFormat {
public:
    void* pAllocator;                    // 0
    unsigned int refCount;               // 8
    uint32_t pad0;                        // 12
    StringData FontList;                  // 16
    StringData Url;                       // 32
    Ptr<HTMLImageTagDesc> pImageDesc;     // 48
    Ptr<FontHandle> pFontHandle;          // 56
    unsigned long ColorV;                 // 64
    short LetterSpacing;                  // 68
    unsigned short FontSize;              // 70
    unsigned char FormatFlags;            // 72
    uint8_t pad1;                         // 73
    unsigned short PresentMask;           // 74
    uint8_t pad2[4];                      // 76

    bool IsImageDescSet() const { return (PresentMask & 0x200) != 0; }
    HTMLImageTagDesc* GetImageDesc() const;
};

HTMLImageTagDesc* TextFormat::GetImageDesc() const  // src: PC_PDB_2019 0x14226fb00
{
    return (IsImageDescSet()) ? pImageDesc : NULL;
}

}  // namespace Text
}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_14226fb00

// @f4 0x14226fdc0
namespace f4m_14226fdc0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Core.cpp, ParagraphFormat::Intersection
// src: PC_PDB_2019 0x14226fdc0

typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;
typedef short SInt16;

extern "C" void* memcpy(void* dest, const void* src, UPInt count);
extern "C" int memcmp(const void* a, const void* b, UPInt count);

namespace Scaleform {

class GlobalHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(UPInt size, void* info);
    virtual void* v0b();
    virtual void Free(void* p);
};

namespace Render { namespace Text {
class ParagraphFormat;
}}
}

extern Scaleform::GlobalHeap* DAT_146577eb0;

namespace Scaleform { namespace Render { namespace Text {

class ParagraphFormatSet {
public:
    void FUN_14226dd80(ParagraphFormat* const& key);
};

class FormatAllocator {
public:
    char pad[0x18];
    ParagraphFormatSet ParagraphFormatStorage;

    void Remove(ParagraphFormat* pfmt)
    {
        ParagraphFormatStorage.FUN_14226dd80(pfmt);
    }
};

class ParagraphFormat {
public:
    enum AlignType
    {
        Align_Left      = 0,
        Align_Right     = 1,
        Align_Justify   = 2,
        Align_Center    = 3
    };
    enum DisplayType
    {
        Display_Inline = 0,
        Display_Block  = 1,
        Display_None   = 2
    };
private:
    FormatAllocator* pAllocator;
    mutable unsigned RefCount;
protected:
    unsigned*  pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    enum
    {
        PresentMask_Alignment     = 0x01,
        PresentMask_BlockIndent   = 0x02,
        PresentMask_Indent        = 0x04,
        PresentMask_Leading       = 0x08,
        PresentMask_LeftMargin    = 0x10,
        PresentMask_RightMargin   = 0x20,
        PresentMask_TabStops      = 0x40,
        PresentMask_Bullet        = 0x80,
        PresentMask_Display       = 0x100,

        Mask_Align      = 0x600,
        Shift_Align     = 9,
        Mask_Display    = 0x1800,
        Shift_Display   = 11,
        Mask_Bullet     = 0x8000
    };
    UInt16 PresentMask;
public:
    ParagraphFormat() :
        pAllocator(0),
        RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0),
        LeftMargin(0), RightMargin(0), PresentMask(0)
    {}

    ParagraphFormat(const ParagraphFormat& src, FormatAllocator* allocator = 0) :
        pAllocator(allocator),
        RefCount(1), pTabStops(0),
        BlockIndent(src.BlockIndent), Indent(src.Indent), Leading(src.Leading),
        LeftMargin(src.LeftMargin), RightMargin(src.RightMargin),
        PresentMask(src.PresentMask)
    {
        CopyTabStops(src.pTabStops);
    }
    ~ParagraphFormat()
    {
        if (pAllocator)
            pAllocator->Remove(this);
        FreeTabStops();
    }

    void SetAlignment(AlignType align)
    {
        PresentMask = (UInt16)((PresentMask & (~Mask_Align)) | ((align << Shift_Align) & Mask_Align));
        PresentMask |= PresentMask_Alignment;
    }
    bool IsAlignmentSet() const        { return (PresentMask & PresentMask_Alignment) != 0; }
    AlignType GetAlignment() const     { return (AlignType)((PresentMask & Mask_Align) >> Shift_Align); }

    void SetBullet(bool bullet = true)
    {
        if (bullet)
            PresentMask |= Mask_Bullet;
        else
            PresentMask &= ~Mask_Bullet;
        PresentMask |= PresentMask_Bullet;
    }
    bool IsBulletSet() const           { return (PresentMask & PresentMask_Bullet) != 0; }
    bool IsBullet() const              { return IsBulletSet() && (PresentMask & Mask_Bullet) != 0; }

    void SetBlockIndent(unsigned value)    { BlockIndent = (UInt16)value; PresentMask |= PresentMask_BlockIndent; }
    unsigned GetBlockIndent() const        { return BlockIndent; }
    bool IsBlockIndentSet() const      { return (PresentMask & PresentMask_BlockIndent) != 0; }

    void SetIndent(int value)     { Indent = (SInt16)value; PresentMask |= PresentMask_Indent; }
    int  GetIndent() const        { return Indent; }
    bool IsIndentSet() const      { return (PresentMask & PresentMask_Indent) != 0; }

    void SetLeading(int value)    { Leading = (SInt16)value; PresentMask |= PresentMask_Leading; }
    int  GetLeading() const        { return Leading; }
    bool IsLeadingSet() const      { return (PresentMask & PresentMask_Leading) != 0; }

    void SetLeftMargin(unsigned value)    { LeftMargin = (UInt16)value; PresentMask |= PresentMask_LeftMargin; }
    unsigned GetLeftMargin() const        { return LeftMargin; }
    bool IsLeftMarginSet() const      { return (PresentMask & PresentMask_LeftMargin) != 0; }

    void SetRightMargin(unsigned value)    { RightMargin = (UInt16)value; PresentMask |= PresentMask_RightMargin; }
    unsigned GetRightMargin() const        { return RightMargin; }
    bool IsRightMarginSet() const      { return (PresentMask & PresentMask_RightMargin) != 0; }

    void  SetTabStops(const unsigned* psrcTabStops)
    {
        if (psrcTabStops && psrcTabStops[0] > 0)
        {
            CopyTabStops(psrcTabStops);
            PresentMask |= PresentMask_TabStops;
        }
        else
            ClearTabStops();
    }
    const unsigned* GetTabStops() const { return pTabStops; }
    void ClearTabStops()            { FreeTabStops(); PresentMask &= ~PresentMask_TabStops; }
    bool IsTabStopsSet() const      { return (PresentMask & PresentMask_TabStops) != 0; }

    void SetDisplay(DisplayType display)
    {
        PresentMask = (UInt16)((PresentMask & (~Mask_Display)) | ((display << Shift_Display) & Mask_Display));
        PresentMask |= PresentMask_Display;
    }
    bool IsDisplaySet() const            { return (PresentMask & PresentMask_Display) != 0; }
    DisplayType GetDisplay() const       { return (DisplayType)((PresentMask & Mask_Display) >> Shift_Display); }

    ParagraphFormat Intersection(const ParagraphFormat& fmt) const;

protected:
    void AllocTabStops(unsigned num)
    {
        FreeTabStops();
        pTabStops = (unsigned*)DAT_146577eb0->Alloc((num + 1) * sizeof(unsigned), 0);
        pTabStops[0] = num;
    }
    void FreeTabStops()
    {
        DAT_146577eb0->Free(pTabStops);
        pTabStops = 0;
    }
    void CopyTabStops(const unsigned* psrcTabStops);
    bool TabStopsEqual(const unsigned* psrcTabStops) const
    {
        if (pTabStops == psrcTabStops)
            return true;
        if (pTabStops && psrcTabStops)
        {
            unsigned c1 = pTabStops[0];
            unsigned c2 = psrcTabStops[0];
            if (c1 == c2)
            {
                return (memcmp(pTabStops + 1, psrcTabStops + 1, sizeof(unsigned) * c1) == 0);
            }
        }
        return false;
    }
};

ParagraphFormat ParagraphFormat::Intersection(const ParagraphFormat& fmt) const
{
    ParagraphFormat result;
    if (IsAlignmentSet() && fmt.IsAlignmentSet() && GetAlignment() == fmt.GetAlignment())
        result.SetAlignment(fmt.GetAlignment());
    if (IsBulletSet() && fmt.IsBulletSet() && IsBullet() == fmt.IsBullet())
        result.SetBullet(fmt.IsBullet());
    if (IsBlockIndentSet() && fmt.IsBlockIndentSet() && GetBlockIndent() == fmt.GetBlockIndent())
        result.SetBlockIndent(fmt.GetBlockIndent());
    if (IsIndentSet() && fmt.IsIndentSet() && GetIndent() == fmt.GetIndent())
        result.SetIndent(fmt.GetIndent());
    if (IsLeadingSet() && fmt.IsLeadingSet() && GetLeading() == fmt.GetLeading())
        result.SetLeading(fmt.GetLeading());
    if (IsLeftMarginSet() && fmt.IsLeftMarginSet() && GetLeftMargin() == fmt.GetLeftMargin())
        result.SetLeftMargin(fmt.GetLeftMargin());
    if (IsRightMarginSet() && fmt.IsRightMarginSet() && GetRightMargin() == fmt.GetRightMargin())
        result.SetRightMargin(fmt.GetRightMargin());
    if (IsTabStopsSet() && fmt.IsTabStopsSet() && TabStopsEqual(fmt.GetTabStops()))
        result.SetTabStops(fmt.GetTabStops());
    if (IsDisplaySet() && fmt.IsDisplaySet() && GetDisplay() == fmt.GetDisplay())
        result.SetDisplay(fmt.GetDisplay());
    return result;
}

}}}
}   // namespace f4m_14226fdc0
