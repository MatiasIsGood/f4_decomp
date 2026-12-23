// src/f4staging/f4blk_1423e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x1423eb0f0
namespace f4m_1423eb0f0 {
struct ShortLineData
{
    int32_t offsetY;
    uint16_t unk04;
    uint16_t height;
};

struct LongLineData
{
    int32_t offsetY;
    uint32_t unk04;
    uint32_t height;
};

struct TextLine
{
    uint32_t memSize;
    uint32_t unk04;
    uint64_t unk08;
    union
    {
        ShortLineData shortData;
        LongLineData longData;
    };

    bool IsShortFormat() const { return (memSize >> 31) & 1; }
    int32_t GetOffsetY() const { return IsShortFormat() ? shortData.offsetY : longData.offsetY; }
    int32_t GetHeight() const { return IsShortFormat() ? shortData.height : longData.height; }
};

struct TextRect
{
    float left;
    float top;
    float right;
    float bottom;
};

extern const float DAT_142c5b754;

struct LineBuffer
{
    TextLine** lines;
    uint64_t size;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t firstVisibleLine;
    uint32_t unk24;
    uint64_t unk28;
    TextRect visibleRect;

    int FUN_1423eb0f0(uint32_t index, float offset) const;
};

int LineBuffer::FUN_1423eb0f0(uint32_t index, float offset) const
{
    const TextLine* line = lines[index];
    if (index == firstVisibleLine)
        return static_cast<float>(line->GetOffsetY()) + offset <= visibleRect.bottom - visibleRect.top + DAT_142c5b754;
    if (index > firstVisibleLine)
    {
        if (static_cast<float>(line->GetOffsetY() + line->GetHeight()) + offset <= visibleRect.bottom - visibleRect.top + DAT_142c5b754)
            return 1;
    }
    return 0;
}
}   // namespace f4m_1423eb0f0

// @f4 0x1423eb180
namespace f4m_1423eb180 {
// Always true (a trivial override).
bool FUN_1423eb180()
{
    return true;
}
}   // namespace f4m_1423eb180

// @f4 0x1423eb190
namespace f4m_1423eb190 {
// An object with packed flags at +0x6.  src: reasoned name
struct Flags {
    char unknown000[0x6];
    uint16_t bits;

    uint32_t FUN_1423eb190() const;
};

// The 1-bit field at bit 14.
uint32_t Flags::FUN_1423eb190() const
{
    return (bits >> 14) & 1;
}
}   // namespace f4m_1423eb190

// @f4 0x1423eb1a0
namespace f4m_1423eb1a0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_LineBuffer.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423eb1a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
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
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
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
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline T Height() const    { return y2-y1; }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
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
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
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
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct HighlightInfo : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
};
class LineBuffer
{
public:
    struct LineData32
    {
        UInt32                  GlyphsCount;
        UInt32                  TextPos;
        SInt32                  OffsetX, OffsetY;
        UInt32                  Width, Height;
        int  GetWidth() const  { return int(Width);  }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetY() const { return OffsetY; }
    };
    struct LineData8
    {
        UInt32  ParagraphId;
        UInt32  TextPosAndLength;
        SInt32  OffsetX, OffsetY;
        UInt16  Width, Height;
        int  GetWidth() const  { return int(Width);  }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetY() const { return OffsetY; }
    };
    class Line
    {
        UInt32 MemSize;
        enum Flags
        {
            Flags_Data8         = 0x80000000u,
            Flags_Initialized   = 0x40000000u,
            Flags_RightToLeft   = 0x20000000u,
            Mask_MemSize        = 0x07FFFFFFu,
            Shift_MemSize       = 0,
            Mask_Alignment      = 0x3,
            Shift_Alignment     = 27
        };
        union
        {
            LineData32  Data32;
            LineData8   Data8;
        };
    public:
        inline bool IsData8() const  { return (MemSize & Flags_Data8) != 0; }
        int  GetWidth() const  { return (IsData8()) ? Data8.GetWidth() : Data32.GetWidth(); }
        int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
        int  GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
    };
public:
    unsigned GetSize() const { return (unsigned)Lines.GetSize(); }
    bool IsPartiallyVisible(float yOffset) const;
public:
    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
bool LineBuffer::IsPartiallyVisible(float yOffset) const
{
    if (Geom.FirstVisibleLinePos < GetSize())
    {
        const Line& line = *Lines[Geom.FirstVisibleLinePos];
        if (line.GetWidth() != 0 && line.GetHeight() != 0)
        {
			float lh     = (float)line.GetHeight();
			float vrectH = Geom.VisibleRect.Height() + Render::Text::PixelsToFixp(2.f)/2;
			float yf     = (float)line.GetOffsetY() + yOffset;
            if (yf <= vrectH && (yf + lh) > vrectH)
			{
                return true;
			}
        }
    }
    return false;
}
}}}
}   // namespace f4m_1423eb1a0

// @f4 0x1423eb230
namespace f4m_1423eb230 {
struct Object_1423eb230
{
    bool FUN_1423eb230() const;

    uint8_t unk00[0x7C];
    uint32_t value; // 0x7C
};

// Compares the field with zero.
bool Object_1423eb230::FUN_1423eb230() const
{
    return value != 0;
}
}   // namespace f4m_1423eb230

// @f4 0x1423eb240
namespace f4m_1423eb240 {
// An object with packed flags at +0x6.  src: reasoned name
struct Flags {
    char unknown000[0x6];
    uint16_t bits;

    uint32_t FUN_1423eb240() const;
};

// The 1-bit field at bit 10.
uint32_t Flags::FUN_1423eb240() const
{
    return (bits >> 10) & 1;
}
}   // namespace f4m_1423eb240

// @f4 0x1423eb250
namespace f4m_1423eb250 {
// FUN_1423eb250: whether the 32-bit value at +0x90 is not zero.
// src: reasoned (name unknown)
struct Object_1423eb250 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint32_t value;  // 90

    bool FUN_1423eb250();
};

bool Object_1423eb250::FUN_1423eb250()
{
    return value != 0;
}
}   // namespace f4m_1423eb250

// @f4 0x1423eb260
namespace f4m_1423eb260 {
// An object with packed flags at +0x6.  src: reasoned name
struct Flags {
    char unknown000[0x6];
    uint16_t bits;

    uint32_t FUN_1423eb260() const;
};

// The 1-bit field at bit 3.
uint32_t Flags::FUN_1423eb260() const
{
    return (bits >> 3) & 1;
}
}   // namespace f4m_1423eb260

// @f4 0x1423eb270
namespace f4m_1423eb270 {
namespace Scaleform { namespace Render { namespace Text {

struct Line
{
    uint32_t Misc : 31;
    uint32_t Data8Flag : 1;
    uint32_t Pad4;
    union { uint32_t TextPos; uint8_t PosBytes[4]; };
    char pad0c[0x14];
    uint32_t TextLength32;

    bool IsData8() const { return Data8Flag ? true : false; }
    int GetTextPos() const
    {
        if (IsData8())
        {
            unsigned p = TextPos & 0xFFFFFF;
            return (p == 0xFFFFFF) ? -1 : (int)p;
        }
        return (int)TextPos;
    }
    int GetTextLength() const { return IsData8() ? PosBytes[3] : (int)TextLength32; }
};

class LineBuffer
{
public:
    struct LineIndexComparator
    {
        static int Compare(const Line& p1, int index)
    {
        int pos = p1.GetTextPos();
        if (index >= pos && index < pos + p1.GetTextLength())
            return 0;
        return pos - index;
    }
    static int Less(const Line& p1, int index);
    };
};

// src: PC_PDB_2019 0x1423eb270
int LineBuffer::LineIndexComparator::Less(const Line& p1, int index)
{
    return Compare(p1, index) < 0;
}

}}}
}   // namespace f4m_1423eb270

// @f4 0x1423eb2d0
namespace f4m_1423eb2d0 {
namespace Scaleform
{
    typedef unsigned char UInt8;
    typedef signed char SInt8;
    typedef unsigned short UInt16;
    typedef short SInt16;
    typedef unsigned int UInt32;
    typedef int SInt32;

    namespace Render
    {
        namespace Text
        {
            class LineBuffer
            {
            public:
                struct LineData32
                {
                    UInt32 GlyphsCount;
                    UInt32 TextPos;
                    SInt32 OffsetX;
                    SInt32 OffsetY;
                    UInt32 Width;
                    UInt32 Height;
                    UInt32 BaseLineOffset;
                    UInt32 ParagraphId;
                    UInt32 ParagraphModId;
                    SInt16 Leading;
                };

                struct LineData8
                {
                    UInt32 GlyphsCount;
                    UInt32 TextPos;
                    SInt32 OffsetX;
                    SInt32 OffsetY;
                    UInt16 Width;
                    UInt16 Height;
                    UInt16 BaseLineOffset;
                    UInt16 ParagraphId;
                    UInt8 ParagraphModId;
                    SInt8 Leading;
                };

                class Line
                {
                public:
                    enum
                    {
                        Mask_Data8 = 0x80000000u
                    };

                    bool IsData8() const { return (MemSize & Mask_Data8) != 0; }
                    SInt32 GetOffsetY() const { return IsData8() ? Data8.OffsetY : Data32.OffsetY; }
                    UInt32 GetHeight() const { return IsData8() ? Data8.Height : Data32.Height; }
                    SInt32 GetLeading() const { return IsData8() ? Data8.Leading : Data32.Leading; }

                    UInt32 MemSize;
                    union
                    {
                        LineData32 Data32;
                        LineData8 Data8;
                    };
                };

                struct LineYOffsetComparator
                {
                    static int Compare(const Line* p1, float yoffset)
                    {
                        float top = float(p1->GetOffsetY());
                        if (yoffset >= top && yoffset < top + float(SInt32(p1->GetHeight())) + float(p1->GetLeading()))
                            return 0;
                        return int(top - yoffset);
                    }

                    static int Less(const Line* p1, float yoffset);
                };
            };
        }
    }
}

// src: PC_PDB_2019 0x1423eb2d0
int Scaleform::Render::Text::LineBuffer::LineYOffsetComparator::Less(const Line* p1, float yoffset)
{
    return Compare(p1, yoffset) < 0;
}
}   // namespace f4m_1423eb2d0

// @f4 0x1423eb340
namespace f4m_1423eb340 {
// src: reasoned name unknown; kept as the placeholder (Scaleform::Render::Text::LoadTextFieldParamFromTextFilter).
// Copies a text filter's blur and drop-shadow settings into text field parameters (sizes in 1/16 fixed point).

struct TextFilter1423eb340
{
    uint8_t unk00[0x10];
    float blurX;
    float blurY;
    float blurStrength;
    uint8_t unk1c[0x24 - 0x1c];
    float shadowBlur;
    uint32_t unk28;
    uint32_t shadowOffsetX;
    uint32_t shadowOffsetY;
    float shadowStrength;
    uint32_t shadowColor;
    uint32_t unk3c;
    union
    {
        uint16_t shadowFlags;
        uint8_t shadowFlagsLow;
    };
};

struct TextFieldParam1423eb340
{
    uint8_t unk00[0xc];
    uint16_t textFlags;
    uint16_t blurX;
    uint16_t blurY;
    uint16_t blurStrength;
    uint8_t unk14[0x24 - 0x14];
    uint16_t shadowFlags;
    uint16_t shadowBlurX;
    uint16_t shadowBlurY;
    uint16_t shadowStrength;
    uint8_t unk2c[0x30 - 0x2c];
    uint32_t shadowColor;
    uint32_t shadowOffsetX;
    uint32_t shadowOffsetY;
};

inline uint16_t ToFixed1423eb340(float value)
{
    return (uint16_t)(unsigned)(value * 16.0f + 0.5f);
}

void FUN_1423eb340(TextFieldParam1423eb340& params, const TextFilter1423eb340& filter)
{
    params.blurX = ToFixed1423eb340(filter.blurX);
    params.blurY = ToFixed1423eb340(filter.blurY);
    params.textFlags = 0x80;
    params.blurStrength = ToFixed1423eb340(filter.blurStrength);
    if (!(filter.shadowFlagsLow & 1))
    {
        params.shadowFlags = filter.shadowFlags & 0xfffe;
        params.shadowBlurX = ToFixed1423eb340(filter.shadowBlur);
        params.shadowBlurY = ToFixed1423eb340(filter.shadowBlur);
        params.shadowStrength = ToFixed1423eb340(filter.shadowStrength);
        params.shadowColor = filter.shadowColor;
        params.shadowOffsetX = filter.shadowOffsetX;
        params.shadowOffsetY = filter.shadowOffsetY;
    }
}
}   // namespace f4m_1423eb340

// @f4 0x1423eb410
namespace f4m_1423eb410 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_LineBuffer.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423eb410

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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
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
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
    inline void SetWidth(T width)      { x2 = (x1+width); }
    inline void SetHeight(T height)    { y2 = (y1+height); }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4&  PrependScaling(T sx, T sy);
    inline Matrix2x4&  PrependTranslation(T sx, T sy);
};
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::PrependTranslation(T dx, T dy)
{
    M[0][3] += M[0][0] * dx + M[0][1] * dy;
    M[1][3] += M[1][0] * dx + M[1][1] * dy;
    return *this;
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
void RecalculateRectToFit16Bit(Matrix2F& matrix, const RectF& srcRect, RectF* pdestRect)
{
    matrix.PrependTranslation(srcRect.x1, srcRect.y1);
    float xscale = 1, width = srcRect.Width();
    if (width > 32767)
    {
        xscale = width / 32767;
        width = 32767;
    }
    float yscale = 1, height = srcRect.Height();
    if (height > 32767)
    {
        yscale = height / 32767;
        height = 32767;
    }
    matrix.PrependScaling(xscale, yscale);
    pdestRect->y1 = pdestRect->x1 = 0;
    pdestRect->SetWidth(width);
    pdestRect->SetHeight(height);
}
}}}
}   // namespace f4m_1423eb410

// @f4 0x1423eb4e0
namespace f4m_1423eb4e0 {
void FUN_1423eb560(void* begin, uint32_t count, void* end);

struct SmallBuffer_1423eb4e0
{
    uint32_t flags;             // 0x00
    uint32_t size;              // 0x04
    char pad08[0x14];
    uint8_t smallSize;          // 0x1c
    char pad1d[1];
    char smallData[0xc];        // 0x1e
    char heapData[8];           // 0x2a

    bool HasData() const { return (flags >> 30) & 1; }
    bool IsSmall() const { return (flags >> 31) & 1; }
    char* Begin() { return IsSmall() ? smallData : heapData; }
    uint32_t Count() const { return IsSmall() ? smallSize : size; }

    void FUN_1423eb4e0();
};

void SmallBuffer_1423eb4e0::FUN_1423eb4e0()
{
    if (HasData())
    {
        char* first = Begin();
        uint32_t count = Count();
        char* last = Begin() + (uint64_t)Count() * 8;
        FUN_1423eb560(first, count, (void*)(((uint64_t)last + 7) & ~7ull));
        if (IsSmall())
            smallSize = 0;
        else
            size = 0;
    }
}
}   // namespace f4m_1423eb4e0

// @f4 0x1423eb560
namespace f4m_1423eb560 {
uint64_t FUN_14210ecb0(uint64_t);
uint64_t FUN_14210ec90(uint64_t);

void FUN_1423eb560(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (static_cast<uint32_t>(arg2) == 0) {
        return;
    } else {
        uint64_t loopValue1 = arg3;
        uint64_t loopValue2 = arg1 + 0x6;
        uint64_t loopValue3 = static_cast<uint64_t>(static_cast<uint32_t>(arg2));
        for (;;) {
            const uint16_t value321 = *reinterpret_cast<const uint16_t*>(loopValue2);
            if (!((static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value321)))) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value321)))) >> 14))) & 1) == 0)) {
                if (!((static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value321)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value321)) >> 13))) & 1) == 0)) {
                    const uint64_t value551 = *reinterpret_cast<const uint64_t*>(loopValue1);
                    FUN_14210ec90(value551);
                    loopValue1 = (loopValue1 + 8);
                }
                const uint16_t value671 = *reinterpret_cast<const uint16_t*>(loopValue2);
                if (!((static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value671)))) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value671)))) >> 12))) & 1) == 0)) {
                    loopValue1 = (loopValue1 + 8);
                }
                if (!((static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value671)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value671)) >> 11))) & 1) == 0)) {
                    const uint64_t value941 = *reinterpret_cast<const uint64_t*>(loopValue1);
                    FUN_14210ecb0(value941);
                    loopValue1 = (loopValue1 + 8);
                }
            }
            loopValue2 = (loopValue2 + 8);
            loopValue3 = (loopValue3 - 1);
            if (loopValue3 != 0) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_1423eb560

// @f4 0x1423eb5f0
namespace f4m_1423eb5f0 {
extern "C" void* memmove(void* dst, const void* src, size_t size);

namespace Scaleform {
class MemoryHeap {
    struct VTable {
        void* beforeFree[12];
        void (*Free)(MemoryHeap*, void*);
    };
    const VTable* methods;
public:
    void Free(void* allocation) { methods->Free(this, allocation); }
};
}
extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform { namespace Render { namespace Text {
class LineBuffer {
    class Line {
    public:
        void Release();
    };
    struct LineArray {
        Line** Data;
        size_t Size;
        size_t Capacity;

        void RemoveMultipleAt(size_t index, size_t count)
        {
            if (Size == count) {
                if (Size && 0 < (Capacity >> 1)) {
                    if (Data) {
                        DAT_146577eb0->Free(Data);
                        Data = 0;
                    }
                    Capacity = 0;
                }
                Size = 0;
            } else {
                memmove(Data + index, Data + index + count,
                        (Size - index - count) * sizeof(*Data));
                Size -= count;
            }
        }
    } Lines;

    class Iterator {
        LineBuffer* Buffer;
        int Index;
    public:
        Iterator(LineBuffer* buffer, int index) : Buffer(buffer), Index(index) {}
        bool IsFinished() const
        {
            return !Buffer || static_cast<unsigned>(Index) >= Buffer->Lines.Size || Index < 0;
        }
        Line* operator*() const { return Buffer->Lines.Data[static_cast<unsigned>(Index)]; }
        void operator++()
        {
            if (static_cast<unsigned>(Index) < Buffer->Lines.Size)
                ++Index;
        }
    };
public:
    void RemoveLines(unsigned index, unsigned count);
};

// src: PC_PDB_2019 0x1423eb5f0
void LineBuffer::RemoveLines(unsigned index, unsigned count)
{
    Iterator line(this, index);
    for (unsigned i = 0; i < count && !line.IsFinished(); ++i) {
        Line* entry = *line;
        if (entry) {
            entry->Release();
            DAT_146577eb0->Free(entry);
        }
        ++line;
    }
    Lines.RemoveMultipleAt(index, count);
}
}}}
}   // namespace f4m_1423eb5f0

// @f4 0x1423eb700
namespace f4m_1423eb700 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual __int64 s12(__int64, __int64, __int64);
};

extern unsigned char DAT_146577eb0[];
extern "C" void* memmove(void*, const void*, __int64);

void FUN_1423eb700(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1001;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 t3;
    __int64 t10;
    __int64 t11;
    v1004 = (__int64)((__int64)(a2));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    if (v1005 == v1004) {
        v1008 = (unsigned int)((unsigned int)0);
        if (v1005 != (__int64)0) {
            t3 = (__int64)((__int64)*(__int64*)((char*)((__int64)(a0)) + 16) & (__int64)(-2));
            if ((unsigned __int64)(t3) > (unsigned __int64)0) {
                v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
                if (v1009 != (__int64)0) {
                    v1010 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
                    v1011 = (__int64)(*(__int64*)((char*)(v1010)));
                    v1001 = (__int64)((vc0*)(v1010))->s12((__int64)(v1009), (__int64)(v1005), (__int64)(v1006));
                    *(__int64*)((char*)(v1007)) = (__int64)(v1008);
                }
                *(__int64*)((char*)(v1007) + 16) = (__int64)(v1008);
            }
        }
        do {
            *(__int64*)((char*)(v1007) + 8) = (__int64)(v1008);
            v1004 = (__int64)((__int64)0);
        } while (v1004 != (__int64)0);
        return;
    }
    v1026 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1027 = (__int64)(v1005 - (__int64)(a1));
    v1028 = (__int64)((__int64)(a1) + v1004);
    t10 = (__int64)(v1028 << (int)3);
    v1029 = (__int64)(v1026 + t10);
    v1030 = (__int64)(v1027 - v1004);
    t11 = (__int64)(v1006 << (int)3);
    v1031 = (__int64)(v1026 + t11);
    v1032 = (__int64)(v1030 << (unsigned char)3);
    memmove((void*)v1031, (void*)v1029, v1032);
    *(__int64*)((char*)(v1007) + 8) -= v1004;
    return;
}
}   // namespace f4m_1423eb700

// @f4 0x1423eb790
namespace f4m_1423eb790 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace Render {
namespace Text {
class LineBuffer
{
public:
    class Line;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1423eb790
template <>
void ArrayDataBase<Scaleform::Render::Text::LineBuffer::Line*, AllocatorLH<Scaleform::Render::Text::LineBuffer::Line*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::Text::LineBuffer::Line*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::Text::LineBuffer::Line**)Allocator::Realloc(Data, sizeof(Scaleform::Render::Text::LineBuffer::Line*) * newCapacity);
        } else {
            Data = (Scaleform::Render::Text::LineBuffer::Line**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Text::LineBuffer::Line*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1423eb790

// @f4 0x1423eb840
namespace f4m_1423eb840 {
struct FontHandle;  // src: PDB 1.10.155
struct ImageDesc;   // src: PDB 1.10.155

// Scaleform::Render::Text::LineBuffer::GlyphEntry  // src: PDB 1.10.155
struct GlyphEntry
{
    unsigned short Index;
    unsigned short Advance;
    unsigned short LenAndFontSize;
    unsigned short Flags;
};

// Scaleform::Render::Text::LineBuffer::FormatDataEntry  // src: PDB 1.10.155
union FormatDataEntry
{
    FontHandle* pFont;
    ImageDesc* pImage;
    unsigned int ColorV;
};

// Scaleform::Render::Text::LineBuffer::GlyphInserter  // src: PDB 1.10.155
struct GlyphInserter
{
    GlyphEntry* pGlyphs;
    FormatDataEntry* pNextFormatData;
    unsigned int GlyphIndex;
    unsigned int GlyphsCount;
    unsigned int FormatDataIndex;
};

void FUN_1423eb560(GlyphEntry*, unsigned int, FormatDataEntry*);

// Scaleform::Render::Text::LineBuffer::GlyphInserter::ResetTo  // src: PDB 1.10.155
void FUN_1423eb840(GlyphInserter* self, const GlyphInserter* other)
{
    if (other->GlyphIndex < self->GlyphIndex && self->GlyphsCount > 0)
    {
        FUN_1423eb560(&other->pGlyphs[other->GlyphIndex],
                      self->GlyphIndex - other->GlyphIndex,
                      other->pNextFormatData + other->FormatDataIndex);
    }
    self->pGlyphs = other->pGlyphs;
    self->pNextFormatData = other->pNextFormatData;
    self->GlyphIndex = other->GlyphIndex;
    self->GlyphsCount = other->GlyphsCount;
    self->FormatDataIndex = other->FormatDataIndex;
}
}   // namespace f4m_1423eb840

// @f4 0x1423eb8b0
namespace f4m_1423eb8b0 {
extern "C" void FUN_1423eb790(void* self, void* param_rdx, uint64_t param_r8);

struct FUN_142334dd0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1423eb8b0(FUN_142334dd0_Struct* self, uint64_t newSize)
{
    if (newSize < self->unk08)
    {
        if (newSize < (self->unk10 >> 1))
        {
            FUN_1423eb790(self, self, newSize);
            self->unk08 = newSize;
            return;
        }
    }
    else if (newSize > self->unk10)
    {
        FUN_1423eb790(self, self, newSize + (newSize >> 2));
        self->unk08 = newSize;
        return;
    }
    self->unk08 = newSize;
}
}   // namespace f4m_1423eb8b0

// @f4 0x1423eb930
namespace f4m_1423eb930 {
extern "C" void FUN_1423eb790(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void FUN_1423eb930(void* alloc, size_t newSize);
};
void GArr::FUN_1423eb930(void* alloc, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        FUN_1423eb790(this, alloc, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        FUN_1423eb790(this, alloc, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_1423eb930

// @f4 0x1423ebdc0
namespace f4m_1423ebdc0 {
struct ValueObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t value;      // 0x20
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t changed;     // 0x44
};

// Stores a new value and records that it changed.
void FUN_1423ebdc0(ValueObject* object, uint32_t value)
{
    uint32_t* valueSlot = &object->value;
    *valueSlot = value;
    object->changed |= 1;
}
}   // namespace f4m_1423ebdc0

// @f4 0x1423ebdd0
namespace f4m_1423ebdd0 {
struct Record_1423ebdd0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
};
void FUN_1423ebdd0(Record_1423ebdd0* record, int value)
{
    record->unk40 = value;
}
}   // namespace f4m_1423ebdd0

// @f4 0x1423ebde0
namespace f4m_1423ebde0 {
struct Value
{
    uint64_t elements[8];
};

void FUN_1423ebde0(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace f4m_1423ebde0

// @f4 0x1423ebe20
namespace f4m_1423ebe20 {
// src: PC_PDB_2019 0x1423ebe20 (function name, class names)
// src: PDB 1.10.155 (member and helper names, layouts, base classes, slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0, member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { RefCount++; }
        void Release() const;

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (AddRef, Release)
    class RefCountImpl
    {
    public:
        void FUN_14210ebf0();   // RefCountImpl::AddRef (src: PDB 1.10.155)
        void FUN_14210ec90();   // RefCountImpl::Release (src: PDB 1.10.155)
    };

    template <class T> class Ptr;

    namespace Render
    {
        // src: PDB 1.10.155 (member, constructor, ToColor32)
        class Color
        {
        public:
            Color(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Raw = ((unsigned long)a << 24) | ((unsigned long)r << 16) | ((unsigned long)g << 8) | b;
            }

            unsigned long ToColor32() const { return Raw; }

            unsigned long Raw;
        };

        namespace Text
        {
            class FontHandle : public RefCountImpl
            {
            };

            class ImageDesc : public RefCountNTSImpl
            {
            };

            // src: PDB 1.10.155 (UnderlineStyle values, members, flag tests and getters)
            // The flag bits are literals: the PDB names no constants for them.
            struct HighlightInfo
            {
                enum UnderlineStyle
                {
                    Underline_None = 0,
                    Underline_Single = 1
                };

                UnderlineStyle GetUnderlineStyle() const { return UnderlineStyle(Flags & 0x7); }
                bool HasUnderlineStyle() const { return GetUnderlineStyle() != 0; }
                bool HasBackgroundColor() const { return (Flags & 0x8) != 0; }
                bool HasTextColor() const { return (Flags & 0x10) != 0; }
                bool HasUnderlineColor() const { return (Flags & 0x20) != 0; }

                Color GetBackgroundColor() const { return HasBackgroundColor() ? BackgroundColor : Color(0, 0, 0, 0); }
                Color GetTextColor() const { return HasTextColor() ? TextColor : Color(0, 0, 0, 0); }
                Color GetUnderlineColor() const { return HasUnderlineColor() ? UnderlineColor : Color(0, 0, 0, 0); }

                Color BackgroundColor;
                Color TextColor;
                Color UnderlineColor;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (members)
            struct HighlightDesc
            {
                unsigned __int64 StartPos;
                uint8_t unknown008[0x24];
                HighlightInfo Info;
            };

            // src: PDB 1.10.155 (members, IsFinished, operator*)
            class HighlighterPosIterator
            {
            public:
                bool FUN_1423e87a0() const;   // HighlighterPosIterator::IsFinished (src: PDB 1.10.155)
                const HighlightDesc& operator*() const { return CurDesc; }

                uint8_t unknown000[0x18];
                HighlightDesc CurDesc;
            };
        }
    }

    // src: PDB 1.10.155 (member, operator=)
    template <>
    class Ptr<Render::Text::FontHandle>
    {
    public:
        // forced inline, as the library declares it
        __forceinline const Ptr& operator=(Render::Text::FontHandle* p)
        {
            if (p)
            {
                p->FUN_14210ebf0();
            }
            if (pObject)
            {
                pObject->FUN_14210ec90();
            }
            pObject = p;
            return *this;
        }

        Render::Text::FontHandle* pObject;
    };

    // src: PDB 1.10.155 (member, operator=)
    template <>
    class Ptr<Render::Text::ImageDesc>
    {
    public:
        // forced inline, as the library declares it
        __forceinline const Ptr& operator=(Render::Text::ImageDesc* p)
        {
            if (p)
            {
                p->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        Render::Text::ImageDesc* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (GlyphEntry, FormatDataEntry, GlyphIterator and their members)
            class LineBuffer
            {
            public:
                // The glyph flag bits are literals: the PDB names no constants for them.
                struct GlyphEntry
                {
                    unsigned int GetLength() const { return (LenAndFontSize >> 12) & 0xf; }
                    bool IsNextFormat() const { return (Flags & 0x4000) != 0; }
                    bool HasFmtFont() const { return (Flags & 0x2000) != 0; }
                    bool HasFmtColor() const { return (Flags & 0x1000) != 0; }
                    bool HasFmtImage() const { return (Flags & 0x0800) != 0; }
                    bool IsUnderline() const { return (Flags & 0x0400) != 0; }
                    bool IsWordWrapSeparator() const { return (Flags & 0x0008) != 0; }

                    unsigned short Index;
                    unsigned short Advance;
                    unsigned short LenAndFontSize;
                    unsigned short Flags;
                };

                union FormatDataEntry
                {
                    FontHandle* pFont;
                    ImageDesc* pImage;
                    unsigned long ColorV;
                    uint8_t unknown000[0x8];
                };

                class GlyphIterator
                {
                public:
                    bool IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }

                    GlyphEntry* pGlyphs;
                    GlyphEntry* pEndGlyphs;
                    FormatDataEntry* pNextFormatData;
                    HighlighterPosIterator HighlighterIter;
                    unsigned long ColorV;
                    unsigned long OrigColor;
                    unsigned long UnderlineColor;
                    unsigned long SelectionColor;
                    Ptr<FontHandle> pFontHandle;
                    Ptr<ImageDesc> pImage;
                    HighlightInfo::UnderlineStyle UnderlineStyle;
                    unsigned int Delta;

                private:
                    void UpdateDesc();
                };
            };

            void LineBuffer::GlyphIterator::UpdateDesc()
            {
                pImage = 0;
                if (!IsFinished())
                {
                    // a glyph that starts a new format carries its font, colour and image in the format data
                    if (pGlyphs->IsNextFormat())
                    {
                        if (pGlyphs->HasFmtFont())
                        {
                            pFontHandle = pNextFormatData->pFont;
                            ++pNextFormatData;
                        }
                        if (pGlyphs->HasFmtColor())
                        {
                            OrigColor = ColorV = pNextFormatData->ColorV;
                            ++pNextFormatData;
                        }
                        if (pGlyphs->HasFmtImage())
                        {
                            pImage = pNextFormatData->pImage;
                            ++pNextFormatData;
                        }
                    }
                    if (pGlyphs->IsUnderline())
                    {
                        UnderlineStyle = HighlightInfo::Underline_Single;
                        UnderlineColor = ColorV;
                    }
                    else
                    {
                        UnderlineStyle = HighlightInfo::Underline_None;
                    }

                    if (!HighlighterIter.FUN_1423e87a0())
                    {
                        // the highlighter's colours and underline override the glyph's own
                        const HighlightDesc& desc = *HighlighterIter;

                        ColorV = OrigColor;
                        if (pGlyphs->GetLength() > 0 || pGlyphs->IsWordWrapSeparator())
                        {
                            if (desc.Info.HasTextColor())
                            {
                                ColorV = desc.Info.GetTextColor().ToColor32();
                            }

                            if (desc.Info.HasUnderlineStyle())
                            {
                                UnderlineStyle = desc.Info.GetUnderlineStyle();
                            }
                            if (desc.Info.HasUnderlineColor())
                            {
                                UnderlineColor = desc.Info.GetUnderlineColor().ToColor32();
                            }
                            else
                            {
                                UnderlineColor = ColorV;
                            }
                            if (desc.Info.HasBackgroundColor())
                            {
                                SelectionColor = desc.Info.GetBackgroundColor().ToColor32();
                            }
                            else
                            {
                                SelectionColor = 0;
                            }
                        }
                    }
                    else
                    {
                        SelectionColor = 0;
                        if (pGlyphs->IsUnderline())
                        {
                            UnderlineColor = ColorV;
                            UnderlineStyle = HighlightInfo::Underline_Single;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423ebe20
