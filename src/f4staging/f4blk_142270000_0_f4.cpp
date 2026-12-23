// src/f4staging/f4blk_142270000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x142270110
namespace f4m_142270110 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Core.cpp, TextFormat::Intersection (adapted to the game's listing:
//      LetterSpacing is a SInt16 in twips, FontSize a UInt16); header inlines from Text_Core.h
// src: PC_PDB_2019 0x142270110

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char  UInt8;
typedef short          SInt16;
typedef unsigned short UInt16;
typedef unsigned int   UInt32;

class IMemoryHeap {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* DAT_146577eb0_heap;

struct StringData { UPInt Size; long RefCount; char Data[1]; };

class String
{
public:
    UPInt HData;
    static int FUN_1421246d0(const char* a, const char* b);
    UPInt FUN_142124f30() const;
    void FUN_142123730(const String& src);
    inline const char* ToCStr() const { return ((StringData*)(HData & ~(UPInt)3))->Data; }
    inline UPInt GetLength() const { return FUN_142124f30(); }
    inline int CompareNoCase(const String& str) const { return FUN_1421246d0(ToCStr(), str.ToCStr()); }
    inline void operator=(const String& src) { FUN_142123730(src); }
    ~String()
    {
        StringData* d = (StringData*)(HData & ~(UPInt)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            DAT_146577eb0_heap->Free(d);
    }
};

class StringDH : public String
{
    IMemoryHeap* pHeap;
public:
    void FUN_142123160(IMemoryHeap* heap);
    void FUN_1421247a0(const String& src, IMemoryHeap* heap);
    inline StringDH(IMemoryHeap* heap) { FUN_142123160(heap); }
    inline StringDH(IMemoryHeap* heap, const String& src) { FUN_1421247a0(src, heap); }
    inline IMemoryHeap* GetHeap() const { return pHeap; }
    using String::operator=;
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void FUN_14210ebf0();
    void FUN_14210ec90();
    inline void AddRef() { FUN_14210ebf0(); }
    inline void Release() { FUN_14210ec90(); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    mutable unsigned RefCount;
    void FUN_14210ecb0() const;
    inline void AddRef() { RefCount++; }
    inline void Release() const { FUN_14210ecb0(); }
};

template<class C> class Ptr
{
    C* pObject;
public:
    inline Ptr() : pObject(0) {}
    inline Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
    inline Ptr(const Ptr<C>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
    inline ~Ptr() { if (pObject) pObject->Release(); }
    inline const Ptr<C>& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    inline C* GetPtr() const { return pObject; }
};

namespace Render {

class Color
{
public:
    UInt32 Raw;
    inline Color(const Color& c) { Raw = c.Raw; }
    inline Color(UInt32 raw32) { Raw = raw32; }
    inline UInt32 ToColor32() const { return Raw; }
    inline UInt8 GetAlpha() const { return UInt8((Raw >> 24) & 0xFF); }
    inline bool operator==(Color c) const { return Raw == c.Raw; }
};

namespace Text {

class FontHandle : public RefCountVImpl {};
class HTMLImageTagDesc : public RefCountNTSImpl {};
class TextFormat;

template<class T> inline bool PtrEq(T* a, T* b) { return a == b; }

struct HashSetStub
{
    void FUN_14226de60(TextFormat* const& key);
};

class TextAllocator
{
    char        pad[0x10];
    HashSetStub TextFormatSet;
public:
    inline void Remove(TextFormat* pfmt);
};

class TextFormat
{
private:
    TextAllocator*       pAllocator;
    mutable unsigned RefCount;
protected:
    StringDH               FontList;
    StringDH               Url;
    Ptr<HTMLImageTagDesc>  pImageDesc;
    Ptr<FontHandle>        pFontHandle;
    UInt32                 ColorV;
    SInt16                 LetterSpacing;
    UInt16                 FontSize;

    enum { Format_Bold = 0x1, Format_Italic = 0x2, Format_Underline = 0x4, Format_Kerning = 0x8 };
    UInt8  FormatFlags;

    enum
    {
        PresentMask_Color         = 1,
        PresentMask_LetterSpacing = 2,
        PresentMask_FontList      = 4,
        PresentMask_FontSize      = 8,
        PresentMask_Bold          = 0x10,
        PresentMask_Italic        = 0x20,
        PresentMask_Underline     = 0x40,
        PresentMask_Kerning       = 0x80,
        PresentMask_Url           = 0x100,
        PresentMask_ImageDesc     = 0x200,
        PresentMask_Alpha         = 0x400,
        PresentMask_FontHandle    = 0x800,
        PresentMask_SingleFontName= 0x1000
    };
    UInt16 PresentMask;

public:
    FontHandle* FUN_1420a6290() const;
    const String& FUN_14226f980() const;
    HTMLImageTagDesc* FUN_14226fb00() const;
    void FUN_1422714e0(const String& fontList);

    inline TextFormat(IMemoryHeap* pheap)
    : pAllocator(0), RefCount(1),
      FontList((pheap) ? pheap : DAT_146577eb0_heap),
      Url((pheap) ? pheap : DAT_146577eb0_heap),
      ColorV(0xFF000000u), LetterSpacing(0), FontSize(0), FormatFlags(0), PresentMask(0)
    {
    }
    inline TextFormat(const TextFormat& srcfmt, TextAllocator* allocator = 0)
    : pAllocator(allocator), RefCount(1), FontList(srcfmt.GetHeap(), srcfmt.FontList),
      Url(srcfmt.GetHeap(), srcfmt.Url),
      pImageDesc(srcfmt.pImageDesc), pFontHandle(srcfmt.pFontHandle),
      ColorV(srcfmt.ColorV), LetterSpacing(srcfmt.LetterSpacing),
      FontSize(srcfmt.FontSize), FormatFlags(srcfmt.FormatFlags), PresentMask(srcfmt.PresentMask)
    {
    }
    inline ~TextFormat()
    {
        if (pAllocator)
            pAllocator->Remove(this);
    }

    inline IMemoryHeap* GetHeap() const { return FontList.GetHeap(); }

    inline void ClearFontHandle() { pFontHandle = 0; PresentMask &= ~PresentMask_FontHandle; }

    inline void SetBold(bool bold)
    {
        if (IsFontHandleSet())
        {
            if (IsBold() != bold)
                ClearFontHandle();
        }
        if (bold) { FormatFlags |= Format_Bold; }
        else      { FormatFlags &= ~Format_Bold; }
        PresentMask |= PresentMask_Bold;
    }
    inline bool IsBold() const { return (FormatFlags & Format_Bold) != 0; }

    inline void SetItalic(bool italic)
    {
        if (IsFontHandleSet())
        {
            if (IsItalic() != italic)
                ClearFontHandle();
        }
        if (italic) { FormatFlags |= Format_Italic; }
        else        { FormatFlags &= ~Format_Italic; }
        PresentMask |= PresentMask_Italic;
    }
    inline bool IsItalic() const { return (FormatFlags & Format_Italic) != 0; }

    inline void SetUnderline(bool underline)
    {
        if (underline) { FormatFlags |= Format_Underline; }
        else           { FormatFlags &= ~Format_Underline; }
        PresentMask |= PresentMask_Underline;
    }
    inline bool IsUnderline() const { return (FormatFlags & Format_Underline) != 0; }

    inline void SetKerning(bool kerning)
    {
        if (kerning) { FormatFlags |= Format_Kerning; }
        else         { FormatFlags &= ~Format_Kerning; }
        PresentMask |= PresentMask_Kerning;
    }
    inline bool IsKerning() const { return (FormatFlags & Format_Kerning) != 0; }

    inline void SetColor(const Color& color) { ColorV = color.ToColor32(); PresentMask |= PresentMask_Color; }
    inline Color GetColor() const { return Color(ColorV); }

    inline void SetAlpha(UInt8 alpha) { ColorV = (ColorV & 0xFFFFFFu) | (UInt32(alpha)<<24); PresentMask |= PresentMask_Alpha; }
    inline UInt8 GetAlpha() const { return UInt8((ColorV >> 24) & 0xFF); }

    inline float GetLetterSpacing() const { return float(SInt16(LetterSpacing / 20)); }
    inline void SetLetterSpacingInFixp(int letterSpacing)
    {
        LetterSpacing = (SInt16)letterSpacing; PresentMask |= PresentMask_LetterSpacing;
    }
    inline SInt16 GetLetterSpacingInFixp() const { return (SInt16)LetterSpacing; }

    inline void SetFontSizeInFixp(unsigned fontSize)
    {
        FontSize = (fontSize <= 65536) ? (UInt16)fontSize : (UInt16)65535u;
        PresentMask |= PresentMask_FontSize;
    }
    inline unsigned GetFontSizeInFixp() const { return FontSize; }

    inline void SetFontList(const String& fontList) { FUN_1422714e0(fontList); }
    inline const String& GetFontList() const { return FUN_14226f980(); }
    inline void SetFontHandle(FontHandle* pfontHandle) { pFontHandle = pfontHandle; PresentMask |= PresentMask_FontHandle; }
    inline FontHandle* GetFontHandle() const { return FUN_1420a6290(); }
    inline void SetImageDesc(HTMLImageTagDesc* pimage) { pImageDesc = pimage; PresentMask |= PresentMask_ImageDesc; }
    inline HTMLImageTagDesc* GetImageDesc() const { return FUN_14226fb00(); }
    inline void SetUrl(const String& url) { Url = url; PresentMask |= PresentMask_Url; }
    inline const String& GetUrl() const { return Url; }

    inline bool IsBoldSet() const      { return (PresentMask & PresentMask_Bold) != 0; }
    inline bool IsItalicSet() const    { return (PresentMask & PresentMask_Italic) != 0; }
    inline bool IsUnderlineSet() const { return (PresentMask & PresentMask_Underline) != 0; }
    inline bool IsKerningSet() const   { return (PresentMask & PresentMask_Kerning) != 0; }
    inline bool IsFontSizeSet() const  { return (PresentMask & PresentMask_FontSize) != 0; }
    inline bool IsFontListSet() const  { return (PresentMask & PresentMask_FontList) != 0; }
    inline bool IsFontHandleSet() const{ return (PresentMask & PresentMask_FontHandle) != 0; }
    inline bool IsImageDescSet() const { return (PresentMask & PresentMask_ImageDesc) != 0; }
    inline bool IsColorSet() const     { return (PresentMask & PresentMask_Color) != 0; }
    inline bool IsAlphaSet() const     { return (PresentMask & PresentMask_Alpha) != 0; }
    inline bool IsLetterSpacingSet() const { return (PresentMask & PresentMask_LetterSpacing) != 0; }
    inline bool IsUrlSet() const       { return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() != 0; }

    TextFormat Intersection(const TextFormat& fmt) const;
};

inline void TextAllocator::Remove(TextFormat* pfmt) { TextFormatSet.FUN_14226de60(pfmt); }

// src: PC_PDB_2019 0x142270110
TextFormat TextFormat::Intersection(const TextFormat& fmt) const
{
    TextFormat result(fmt.GetHeap());
    if (IsBoldSet() && fmt.IsBoldSet() && IsBold() == fmt.IsBold())
        result.SetBold(fmt.IsBold());
    if (IsItalicSet() && fmt.IsItalicSet() && IsItalic() == fmt.IsItalic())
        result.SetItalic(fmt.IsItalic());
    if (IsUnderlineSet() && fmt.IsUnderlineSet() && IsUnderline() == fmt.IsUnderline())
        result.SetUnderline(fmt.IsUnderline());
    if (IsKerningSet() && fmt.IsKerningSet() && IsKerning() == fmt.IsKerning())
        result.SetKerning(fmt.IsKerning());
    if (IsColorSet() && fmt.IsColorSet() && GetColor() == fmt.GetColor())
        result.SetColor(fmt.GetColor());
    if (IsAlphaSet() && fmt.IsAlphaSet() && GetAlpha() == fmt.GetAlpha())
        result.SetAlpha(fmt.GetAlpha());
    if (IsLetterSpacingSet() && fmt.IsLetterSpacingSet() && GetLetterSpacing() == fmt.GetLetterSpacing())
        result.SetLetterSpacingInFixp(fmt.GetLetterSpacingInFixp());
    if (IsFontSizeSet() && fmt.IsFontSizeSet() && GetFontSizeInFixp() == fmt.GetFontSizeInFixp())
        result.SetFontSizeInFixp(fmt.GetFontSizeInFixp());
    if (IsFontListSet() && fmt.IsFontListSet() && FontList.CompareNoCase(fmt.FontList) == 0)
        result.SetFontList(fmt.GetFontList());
    if (IsFontHandleSet() && fmt.IsFontHandleSet() && PtrEq(GetFontHandle(), fmt.GetFontHandle()))
        result.SetFontHandle(fmt.GetFontHandle());
    if (IsUrlSet() && fmt.IsUrlSet() && Url.CompareNoCase(fmt.Url) == 0)
        result.SetUrl(fmt.GetUrl());
    if (IsImageDescSet() && fmt.IsImageDescSet() && PtrEq(GetImageDesc(), fmt.GetImageDesc()))
        result.SetImageDesc(fmt.GetImageDesc());
    return result;
}

}}}
}   // namespace f4m_142270110

// @f4 0x142270a70
namespace f4m_142270a70 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Core.cpp, ParagraphFormat::Merge
// src: PC_PDB_2019 0x142270a70

typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;
typedef short SInt16;

extern "C" void* memcpy(void* dest, const void* src, UPInt count);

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
            FUN_14226f650(psrcTabStops);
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

    ParagraphFormat Merge(const ParagraphFormat& fmt) const;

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
    void FUN_14226f650(const unsigned* psrcTabStops);
    void CopyTabStops(const unsigned* psrcTabStops)
    {
        if (psrcTabStops)
        {
            unsigned n = psrcTabStops[0];
            if (!pTabStops || pTabStops[0] != n)
            {
                AllocTabStops(n);
            }
            memcpy(pTabStops + 1, psrcTabStops + 1, n * sizeof(unsigned));
        }
        else
            FreeTabStops();
    }
};

ParagraphFormat ParagraphFormat::Merge(const ParagraphFormat& fmt) const
{
    ParagraphFormat result(*this);
    if (fmt.IsAlignmentSet())
        result.SetAlignment(fmt.GetAlignment());
    if (fmt.IsBulletSet())
        result.SetBullet(fmt.IsBullet());
    if (fmt.IsBlockIndentSet())
        result.SetBlockIndent(fmt.GetBlockIndent());
    if (fmt.IsIndentSet())
        result.SetIndent(fmt.GetIndent());
    if (fmt.IsLeadingSet())
        result.SetLeading(fmt.GetLeading());
    if (fmt.IsLeftMarginSet())
        result.SetLeftMargin(fmt.GetLeftMargin());
    if (fmt.IsRightMarginSet())
        result.SetRightMargin(fmt.GetRightMargin());
    if (fmt.IsTabStopsSet())
        result.SetTabStops(fmt.GetTabStops());
    if (fmt.IsDisplaySet())
        result.SetDisplay(fmt.GetDisplay());
    return result;
}

}}}
}   // namespace f4m_142270a70

// @f4 0x142270d30
namespace f4m_142270d30 {
namespace Scaleform {
class MemoryHeap {
public:
  struct Methods {
    void *allocationMethods[12];
    void (*Free)(MemoryHeap *, void *);
  } *methods;
};
extern MemoryHeap *DAT_146577eb0;
class String {
public:
  struct DataDesc {
    size_t Size;
    long RefCount;
  };
  size_t HeapTypeBits;
  String();
  ~String() {
    DataDesc *desc = reinterpret_cast<DataDesc *>(HeapTypeBits & ~size_t(3));
    if (!_InterlockedDecrement(&desc->RefCount))
      DAT_146577eb0->methods->Free(DAT_146577eb0, desc);
  }
  size_t GetLength() const;
  void Clear();
  void operator=(const String &);

protected:
  struct NoInit {};
  String(NoInit) {}
};
extern unsigned DAT_146580ba8;
extern String DAT_146580ba0;
// Destroys the lazily constructed empty font list at shutdown.
extern void FUN_142c01760();
class StringDH : public String {
public:
  MemoryHeap *pHeap;
  StringDH(const String &source, MemoryHeap *heap) : String(NoInit()) {
    CopyConstructHelper(source, heap);
  }

private:
  void CopyConstructHelper(const String &, MemoryHeap *);
};
class RefCountVImpl {
public:
  void AddRef();
  void Release();
};
class RefCountNTSImpl {
public:
  void *vtable;
  unsigned RefCount;
  void AddRef() { ++RefCount; }
  void Release() const;
};
template <class T> struct Ptr {
  T *pObject;
  Ptr() : pObject(0) {}
  Ptr(const Ptr &p) {
    if (p.pObject)
      p.pObject->AddRef();
    pObject = p.pObject;
  }
  ~Ptr() {
    if (pObject)
      pObject->Release();
  }
  void set(T *p) {
    if (p)
      p->AddRef();
    if (pObject)
      pObject->Release();
    pObject = p;
  }
  operator T *() const { return pObject; }
};
namespace Render {
namespace Text {
class FontHandle : public RefCountVImpl {};
struct HTMLImageTagDesc : public RefCountNTSImpl {};
class TextFormat;
struct TextAllocator {
  void *allocationData[2];
  void *TextFormatCache;
};
extern void FUN_14226de60(void *, TextFormat *const &);
class TextFormat {
public:
  TextAllocator *pAllocator;
  unsigned RefCount;
  StringDH FontList, Url;
  Ptr<HTMLImageTagDesc> pImageDesc;
  Ptr<FontHandle> pFontHandle;
  union {
    unsigned ColorV;
    struct {
      unsigned char Blue, Green, Red, Alpha;
    } Channels;
  };
  short LetterSpacing;
  unsigned short FontSize;
  unsigned char FormatFlags;
  unsigned short PresentMask;
  __forceinline TextFormat(const TextFormat &src)
      : pAllocator(0), RefCount(1), FontList(src.FontList, src.FontList.pHeap),
        Url(src.Url, src.FontList.pHeap), pImageDesc(src.pImageDesc), pFontHandle(src.pFontHandle),
        ColorV(src.ColorV), LetterSpacing(src.LetterSpacing), FontSize(src.FontSize),
        FormatFlags(src.FormatFlags), PresentMask(src.PresentMask) {}
  __forceinline ~TextFormat() {
    if (pAllocator)
      FUN_14226de60(&pAllocator->TextFormatCache, this);
  }
  const String &GetFontList() const {
    if (!(DAT_146580ba8 & 1)) {
      DAT_146580ba8 |= 1;
      new (&DAT_146580ba0) String;
      atexit(FUN_142c01760);
    }
    return IsSet(2) ? static_cast<const String &>(FontList) : DAT_146580ba0;
  }
  void SetFontList(const String &);
  bool IsSet(unsigned bit) const { return ((PresentMask >> bit) & 1) != 0; }
  bool Flag(unsigned bit) const { return ((FormatFlags >> bit) & 1) != 0; }
  enum StyleBit { Bold, Italic, Underline, Kerning };
  template <unsigned Bit> void SetStyle(bool on) {
    if (Bit < 2 && IsSet(11) && Flag(Bit) != on) {
      pFontHandle.set(0);
      PresentMask &= ~0x800;
    }
    if (on)
      FormatFlags |= 1 << Bit;
    else
      FormatFlags &= ~(1 << Bit);
    PresentMask |= 16 << Bit;
  }
  FontHandle *GetFontHandle() const { return IsSet(11) ? pFontHandle : Ptr<FontHandle>(); }
  HTMLImageTagDesc *GetImageDesc() const { return IsSet(9) ? pImageDesc : Ptr<HTMLImageTagDesc>(); }
  bool HasUrl() const { return (PresentMask & 0x100) && Url.GetLength() != 0; }
  TextFormat Merge(const TextFormat &) const;
};
TextFormat TextFormat::Merge(const TextFormat &fmt) const {
  TextFormat merged(*this);
  if (fmt.IsSet(4))
    merged.SetStyle<Bold>(fmt.Flag(Bold));
  if (fmt.IsSet(5))
    merged.SetStyle<Italic>(fmt.Flag(Italic));
  if (fmt.IsSet(6))
    merged.SetStyle<Underline>(fmt.Flag(Underline));
  if (fmt.IsSet(7))
    merged.SetStyle<Kerning>(fmt.Flag(Kerning));
  if (fmt.IsSet(0)) {
    merged.ColorV = fmt.ColorV;
    merged.PresentMask |= 1;
  }
  if (fmt.IsSet(10)) {
    merged.ColorV = (merged.ColorV & 0xffffff) | (unsigned(fmt.Channels.Alpha) << 24);
    merged.PresentMask |= 0x400;
  }
  if (fmt.IsSet(1)) {
    merged.LetterSpacing = fmt.LetterSpacing;
    merged.PresentMask |= 2;
  }
  if (fmt.IsSet(3)) {
    unsigned size = fmt.FontSize;
    merged.FontSize = static_cast<unsigned short>(size <= 65536 ? size : 65535);
    merged.PresentMask |= 8;
  }
  if (fmt.IsSet(2))
    merged.SetFontList(fmt.GetFontList());
  if (fmt.IsSet(11)) {
    FontHandle *font = fmt.GetFontHandle();
    merged.pFontHandle.set(font);
    merged.PresentMask |= 0x800;
  }
  if ((fmt.PresentMask & 0x100) && !fmt.Url.GetLength()) {
    merged.Url.Clear();
    merged.PresentMask &= ~0x100;
  } else if (fmt.HasUrl()) {
    static_cast<String &>(merged.Url) = fmt.Url;
    merged.PresentMask |= 0x100;
  }
  if (fmt.IsSet(9)) {
    HTMLImageTagDesc *image = fmt.GetImageDesc();
    merged.pImageDesc.set(image);
    merged.PresentMask |= 0x200;
  }
  return TextFormat(merged);
}
} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142270d30
