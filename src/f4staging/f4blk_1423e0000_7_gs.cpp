// src/f4staging/f4blk_1423e0000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423e7270
namespace f4m_1423e7270 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextLayout.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on recordData (render/render_textlayout.cpp:151).
// src: PC_PDB_2019 0x1423e7270
extern "C" void* memcpy(void* dst, const void* src, size_t count);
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
class MemoryHeap;
}
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size)                                     ;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       ;
    static void* __stdcall Realloc(void *p, UPInt newSize)         ;
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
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
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
template<class T, int StaticSize, int SID=Stat_Default_Mem> class ArrayStaticBuffPOD
{
public:
    typedef T ValueType;
    void PushBack(const T& val)
    {
        if (Size < StaticSize)
        {
            Static[Size++] = val;
            return;
        }
        if (Size == StaticSize)
        {
            Reserved *= 2;
            Data = (T*)(pHeap ? Scaleform::Memory::AllocInHeap((pHeap),(Reserved * sizeof(T))):
                                Scaleform::Memory::AllocAutoHeap((this),(Reserved * sizeof(T))));
            memcpy(Data, Static, sizeof(Static));
        }
        else
        if (Size >= Reserved)
        {
            Reserved *= 2;
            Data = (T*)Memory::Realloc(Data, Reserved * sizeof(T));
        }
        Data[Size++] = val;
    }
private:
    MemoryHeap* pHeap;
    UPInt       Size;
    UPInt       Reserved;
    ValueType   Static[StaticSize];
    ValueType*  Data;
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
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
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
class FontCacheHandle;
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
};
struct TextFieldParam
{
    GlyphParam  TextParam;
    GlyphParam  ShadowParam;
    UInt32      ShadowColor;
    float       ShadowOffsetX;
    float       ShadowOffsetY;
};
}}
namespace Scaleform { namespace Render {
class TextLayout : public RefCountBase<TextLayout, StatRender_Text_Mem>
{
public:
    enum RecordType
    {
        Record_Char         = 0,
        Record_Color        = 1,
        Record_Background   = 2,
        Record_NewLine      = 3,
        Record_Font         = 4,
        Record_Selection    = 5,
        Record_Underline    = 6,
        Record_Cursor       = 7,
        Record_Image        = 8,
        Record_RefCntData   = 9
    };
    struct CharRecord
    {
    };
    struct ColorRecord
    {
    };
    struct BackgroundRecord
    {
        UByte  Tag;
        UByte  Flags;
        UInt16 Filler;
        UInt32 BackgroundColor;
        UInt32 BorderColor;
    };
    struct FontRecord
    {
    };
    struct LineRecord
    {
    };
    struct SelectionRecord
    {
    };
    struct UnderlineRecord
    {
    };
    struct CursorRecord
    {
    };
    struct ImageRecord
    {
    };
    struct RefCntDataRecord
    {
    };
    enum RecordSizes
    {
        Size_Char           = sizeof(CharRecord),
        Size_Color          = sizeof(ColorRecord),
        Size_Background     = sizeof(BackgroundRecord),
        Size_Font           = sizeof(FontRecord),
        Size_Line           = sizeof(LineRecord),
        Size_Selection      = sizeof(SelectionRecord),
        Size_Underline      = sizeof(UnderlineRecord),
        Size_Cursor         = sizeof(CursorRecord),
        Size_Image          = sizeof(ImageRecord),
        Size_RefCntData     = sizeof(RefCntDataRecord)
    };
    class Builder
    {
        enum { StaticDataSize = 1024, StaticFontSize = 32, StaticImageSize = 32, StaticRefCntSize = StaticFontSize };
    public:
        void SetBackground(UInt32 bkColor, UInt32 brColor);
    private:
        void recordData(const UByte* data);
        TextFieldParam  Param;
        RectF           Bounds;
        RectF           ClipBox;
        ArrayStaticBuffPOD<UByte,   StaticDataSize>     Data;
    };
};
}}
namespace Scaleform { namespace Render {
static const unsigned TextLayout_RecordSizes[] =
{
    TextLayout::Size_Char,
    TextLayout::Size_Color,
    TextLayout::Size_Background,
    TextLayout::Size_Line,
    TextLayout::Size_Font,
    TextLayout::Size_Selection,
    TextLayout::Size_Underline,
    TextLayout::Size_Cursor,
    TextLayout::Size_Image,
    TextLayout::Size_RefCntData
};
__forceinline void TextLayout::Builder::recordData(const UByte* data)
{
    unsigned size = TextLayout_RecordSizes[data[0]];
    while(size--)
        Data.PushBack(*data++);
}
void TextLayout::Builder::SetBackground(UInt32 bkColor, UInt32 brColor)
{
    BackgroundRecord rec = { Record_Background, 0, 0, bkColor, brColor };
    recordData((const UByte*)&rec);
}
}}
}   // namespace f4m_1423e7270

// @f4 0x1423e72e0
namespace f4m_1423e72e0 {
// src: PC_PDB_2019 0x1423e72e0

namespace Scaleform {

template <class T, int Capacity, int Stat = 2>
class ArrayStaticBuffPOD {
public:
    void PushBack(const T& val);
};

namespace Render {

class TextLayout {
public:
    struct RecordNewLine {
        unsigned int Type;
        float X;
        float Y;
        char _pad[4];

        RecordNewLine(float x, float y) : Type(3), X(x), Y(y) {}
    };

    class Builder {
    public:
        char pad[96];
        Scaleform::ArrayStaticBuffPOD<unsigned char, 1024, 2> Data;

        // src: PC_PDB_2019 0x1423e72e0
        void SetNewLine(float x, float y);
    };
};

} // namespace Render
} // namespace Scaleform

void Scaleform::Render::TextLayout::Builder::SetNewLine(float x, float y)
{
    RecordNewLine rec(x, y);
    const unsigned char* p = (const unsigned char*)&rec;
    unsigned int i = 12;
    do {
        Data.PushBack(*p++);
    } while (--i);
}
}   // namespace f4m_1423e72e0
