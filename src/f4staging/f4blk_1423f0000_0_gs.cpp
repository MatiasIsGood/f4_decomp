// src/f4staging/f4blk_1423f0000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423f0920
namespace f4m_1423f0920 {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423f0920
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           ;
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline Point<T> TopLeft() const       { return Point<T>(x1, y1); }
    inline Point<T> BottomRight() const   { return Point<T>(x2, y2); }
    inline void SetTopLeft(const Point<T> &pt)        { x1 = pt.x; y1 = pt.y; }
    inline void SetBottomRight(const Point<T> &pt)    { x2 = pt.x; y2 = pt.y; }
    inline void SetWidth(T width)      { x2 = (x1+width); }
    inline Rect<T>& Offset(T x, T y)              { x1+=x; x2+=x; y1+=y; y2+=y; return *this; }
    inline Rect<T>& Offset(const Point<T> &pt)    { return Offset(pt.x, pt.y); }
    inline bool Contains(const Rect<T> &r) const      { return ((x2>=r.x2)&&(y2>=r.y2)&&(x1<=r.x1)&&(y1<=r.y1)); }
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
protected:
    friend class FontManagerBase;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
template <typename T>
struct CachedPrimValue
{
    mutable T       Value;
    mutable UInt16  FormatCounter;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform { namespace Render {
struct BlurFilterParams
{
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
};
}}}
namespace Scaleform { namespace Render {
class TextLayout : public RefCountBase<TextLayout, StatRender_Text_Mem>
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
struct HighlightInfo : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    unsigned    HScrollOffset;
};
class LineBuffer
{
public:
    class GlyphEntry
    {
    public:
        unsigned GetLength() const   ;
        bool IsComposStrGlyph() const  ;
        bool IsNewLineChar() const  ;
        int  GetAdvance() const ;
    };
    union FormatDataEntry
    {
        FontHandle*             pFont;
        ImageDesc*              pImage;
        UInt32                  ColorV;
    };
    class GlyphIterator
    {
    public:
        bool                IsFinished() const ;
        void                operator++();
        GlyphEntry&         GetGlyph() const ;
    };
    class Line
    {
    public:
        enum Alignment
        {
            Align_Left   = 0,
            Align_Right  = 1,
            Align_Center = 2
        };
    public:
        Alignment GetAlignment() const ;
        unsigned GetTextPos() const      ;
        int  GetHeight() const ;
        int  GetOffsetX() const ;
        int  GetOffsetY() const ;
        GlyphIterator Begin() const ;
    };
public:
    const Line& operator[](unsigned pos) const;
    unsigned    GetFirstVisibleLineIndex() const { return Geom.FirstVisibleLinePos; }
    unsigned    GetVScrollOffsetInFixp() const;
    unsigned    GetHScrollOffset() const { return Geom.HScrollOffset; }
    template <class Pnt, class Rect>
    Pnt BufferToView(const Rect& viewRect, const Pnt& p) const;
public:
    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;
    class TextLineAllocator
    {
    public:
    } LineAllocator;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class EditorKitBase : public RefCountBase<EditorKitBase, StatRender_Text_Mem>
{
};
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    class DocumentListener : public RefCountBaseNTS<DocumentListener, StatRender_Text_Mem>
    {
    };
    enum ViewTextAutoSize
    {
        TAS_None   = 0,
        TAS_Shrink = 1,
        TAS_Fit    = 2
    };
    enum
    {
        Align_Mask   = 0x3,
        Align_Shift  = 0,
        VAlign_Mask   = 0x3,
        VAlign_Shift  = 2,
        TAS_Mask  = 0x3,
        TAS_Shift = 4
    };
    struct ImageSubstitutor : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
public:
    bool IsAutoSizeX() const{ return (Flags & Flags_AutoSizeX); }
    bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0 ; }
    const RectF& GetViewRect();
    const RectF& GetTextRect() const { return mLineBuffer.Geom.VisibleRect; }
    bool     SetHScrollOffset(unsigned hscroll);
    bool     SetVScrollOffset(unsigned vscroll);
    bool  ForceReformat();
    ViewTextAutoSize GetTextAutoSize() const { return ViewTextAutoSize((AlignProps >> TAS_Shift) & TAS_Mask); }
    unsigned GetLineIndexOfChar(UPInt indexOfChar);
    bool GetExactCharBoundaries(RectF* pCharRect, UPInt indexOfChar);
    unsigned GetBottomVScroll();
    bool     SetBottomVScroll(unsigned newBottomMostLine);
public:
    const LineBuffer& GetLineBuffer() const { return mLineBuffer; }
    unsigned GetVScrollOffsetValue() const { return mLineBuffer.GetFirstVisibleLineIndex(); }
    class DocumentText : public StyledText
    {
    };
protected:
    Ptr<DocumentText>       pDocument;
    Ptr<FontManagerBase>    pFontManager;
    Ptr<DocumentListener>   pDocumentListener;
    struct HighlightDescLoc : public NewOverrideBase<StatRender_Text_Mem>
    {
    } *pHighlight;
    ImageSubstitutor*       pImageSubstitutor;
    UPInt                   BeginSelection, EndSelection;
    Text::LineBuffer        mLineBuffer;
    RectF                   ViewRect;
    unsigned                TextWidth;
    unsigned                TextHeight;
    unsigned                MaxLength;
    CachedPrimValue<unsigned> MaxVScroll;
    Ptr<EditorKitBase>      pEditorKit;
    TextFilter              Filter;
    Ptr<Log>                pLog;
    UInt32                  BorderColor, BackgroundColor;
    UInt16                  FormatCounter;
    float                   Outline;
    enum
    {
        Flags_AutoSizeX     = 0x1,
        Flags_AutoSizeY     = 0x2,
        Flags_Multiline     = 0x4,
        Flags_WordWrap      = 0x8,
        Flags_PasswordMode  = 0x10,
        Flags_UseDeviceFont = 0x20,
        Flags_AAReadability = 0x40,
        Flags_AutoFit       = 0x80
    };
    UInt8                   Flags;
    UInt8                   AlignProps;
};
}}}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
namespace Text {
using namespace Render::Text;
class EditorKit : public Render::Text::EditorKitBase
{
protected:
    Ptr<DocView>        pDocView;
public:
    bool ScrollToPosition(UPInt pos, bool avoidComposStr, bool wideCursor = false);
    bool CalcCursorRectInLineBuffer
        (UPInt charIndex, RectF* pcursorRect, unsigned* plineIndex = 0, unsigned* pglyphIndex = 0, bool avoidComposStr = true,
         LineBuffer::Line::Alignment* plineAlignment = 0);
    bool CalcCursorRectOnScreen
        (UPInt charIndex, RectF* pcursorRect, unsigned* plineIndex = 0, unsigned* pglyphIndex = 0, bool avoidComposStr = true,
         LineBuffer::Line::Alignment* plineAlignment = 0);
};
}}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace GFx { namespace Text {
// @f4-second-body 0x1423ed5a0
bool EditorKit::CalcCursorRectInLineBuffer
(UPInt charIndex, RectF* pcursorRect, unsigned* plineIndex, unsigned* pglyphIndex, bool avoidComposStr,
 LineBuffer::Line::Alignment* plineAlignment)
{
    pDocView->ForceReformat();
    unsigned lineIndex = pDocView->GetLineIndexOfChar(charIndex);
    if (lineIndex != ~0u)
    {
        const LineBuffer::Line& line = pDocView->GetLineBuffer()[lineIndex];
        if (plineAlignment)
            *plineAlignment = line.GetAlignment();
        UPInt posInLine = charIndex - line.GetTextPos();
        int   xoffset = 0;
        LineBuffer::GlyphIterator git = line.Begin();
        unsigned nGlyph = 0;
        for(;!git.IsFinished(); ++git)
        {
            const LineBuffer::GlyphEntry& ge = git.GetGlyph();
            if (ge.GetLength() != 0 || ge.IsNewLineChar())
                break;
            xoffset += ge.GetAdvance();
            ++nGlyph;
        }
        for(unsigned i = 0;i < posInLine && !git.IsFinished(); ++git)
        {
            const LineBuffer::GlyphEntry& ge = git.GetGlyph();
            xoffset += ge.GetAdvance();
            if (!avoidComposStr || !ge.IsComposStrGlyph())
                i += ge.GetLength();
            ++nGlyph;
        }
        float w = 0;
        if (!git.IsFinished())
        {
            w = float(git.GetGlyph().GetAdvance());
        }
        pcursorRect->x1 = line.GetOffsetX() + float(xoffset);
        pcursorRect->y1  = float(line.GetOffsetY());
        pcursorRect->x2  = pcursorRect->x1 + w;
        pcursorRect->y2 = pcursorRect->y1  + line.GetHeight();
        if (plineIndex)
            *plineIndex = lineIndex;
        if (pglyphIndex)
            *pglyphIndex = nGlyph;
        return true;
    }
    return false;
}
// @f4-second-body 0x1423ed890
bool EditorKit::CalcCursorRectOnScreen
(UPInt charIndex, RectF* pcursorRect, unsigned* plineIndex, unsigned* pglyphIndex, bool avoidComposStr,
 LineBuffer::Line::Alignment* plineAlignment)
{
    bool rv = CalcCursorRectInLineBuffer(charIndex, pcursorRect, plineIndex, pglyphIndex, avoidComposStr, plineAlignment);
    if (rv)
    {
        pcursorRect->Offset(Render::PointF(-float(pDocView->GetLineBuffer().GetHScrollOffset()),
            -float(pDocView->GetLineBuffer().GetVScrollOffsetInFixp())));
        const RectF& rect = pDocView->GetViewRect();
        pcursorRect->SetTopLeft(pDocView->GetLineBuffer().BufferToView(rect, pcursorRect->TopLeft()));
        pcursorRect->SetBottomRight(pDocView->GetLineBuffer().BufferToView(rect, pcursorRect->BottomRight()));
        pcursorRect->Offset(Render::PointF(rect.x1, rect.y1));
    }
    return rv;
}
bool EditorKit::ScrollToPosition(UPInt pos, bool avoidComposStr, bool wideCursor)
{
    RectF    newCursorRect;
    unsigned lineIndex;
    bool     rv = false;
    LineBuffer::Line::Alignment lineAlignment;
    if (CalcCursorRectOnScreen(pos, &newCursorRect, &lineIndex, 0, avoidComposStr, &lineAlignment))
    {
        const RectF& textRect = pDocView->GetTextRect();
        if (!wideCursor)
            newCursorRect.SetWidth(20.f);
        if (!textRect.Contains(newCursorRect) &&
            pDocView->GetTextAutoSize() == DocView::TAS_None &&
            !pDocView->IsAutoSizeX())
        {
            int hscroll = (int)pDocView->GetLineBuffer().GetHScrollOffset();
            int prevHScroll = hscroll;
            int delta = PixelsToFixp(60);
            if (lineAlignment != LineBuffer::Line::Align_Left)
                delta = 0;
            if (newCursorRect.x2 > textRect.x2)
            {
                hscroll += int(newCursorRect.x1 - textRect.x2 + delta);
                RectF lastChar;
                if (pos > 0 && pDocView->GetExactCharBoundaries(&lastChar, pos - 1))
                    hscroll = Alg::Min((int)(lastChar.x1 - Render::Text::PixelsToFixp(2.f)), hscroll);
                hscroll = Alg::Max(0, hscroll);
            }
            else if (newCursorRect.x1 < textRect.x1)
            {
                hscroll -= int(textRect.x1 - newCursorRect.x1) + delta;
                hscroll = Alg::Max(0, hscroll);
            }
            if (!pDocView->IsWordWrap() || hscroll < prevHScroll)
                rv = pDocView->SetHScrollOffset(unsigned(hscroll));
            unsigned fvline = pDocView->GetVScrollOffsetValue();
            if (lineIndex < fvline)
            {
                rv |= pDocView->SetVScrollOffset(lineIndex);
            }
            else
            {
                unsigned bottomV = pDocView->GetBottomVScroll();
                if (lineIndex > bottomV)
                {
                    rv |= pDocView->SetBottomVScroll(lineIndex);
                }
            }
        }
    }
    return rv;
}
}}}
}   // namespace f4m_1423f0920
