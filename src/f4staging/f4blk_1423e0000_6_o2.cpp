// src/f4staging/f4blk_1423e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <string.h>

// @f4 0x1423e60c0
namespace f4m_1423e60c0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_1423e60c0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423e60c0

// @f4 0x1423e6100
namespace f4m_1423e6100 {
extern "C" void* DAT_142f0f728;
extern "C" void* DAT_146577eb0;
extern "C" void FUN_1423e6740(void* self);
extern "C" void FUN_14210ead0(void* self);

struct Cls_1423e6100 {
    void* vtable;
    uint8_t unk08[0x68];
    void* ptr70;
};

extern "C" Cls_1423e6100* FUN_1423e6100(Cls_1423e6100* self, uint32_t flags)
{
    self->vtable = &DAT_142f0f728;
    FUN_1423e6740(self);
    void* mgr = DAT_146577eb0;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    typedef void (*Fn)(void*, void*);
    reinterpret_cast<Fn>(vtbl[0xC])(mgr, self->ptr70);
    FUN_14210ead0(self);
    if (flags & 1) {
        void* mgr2 = DAT_146577eb0;
        void** vtbl2 = *reinterpret_cast<void***>(mgr2);
        reinterpret_cast<Fn>(vtbl2[0xC])(mgr2, self);
    }
    return self;
}
}   // namespace f4m_1423e6100

// @f4 0x1423e6160
namespace f4m_1423e6160 {
extern "C" void FUN_1423e6b30(void* array, const uint8_t* value);

namespace Scaleform
{
    namespace Render
    {
        namespace TextLayout
        {
            class Builder
            {
            public:
                void AddChar(unsigned int glyphIndex, float advance, bool invisible, bool fauxBold, bool fauxItalic);

            private:
                uint8_t param[0x40];
                uint8_t bounds[0x10];
                uint8_t clipBox[0x10];
                uint8_t data[0x420];
                uint8_t rest[0x790];
            };
        }
    }
}

// src: PC_PDB_2019 0x1423e6160
void Scaleform::Render::TextLayout::Builder::AddChar(unsigned int glyphIndex, float advance, bool invisible, bool fauxBold, bool fauxItalic)
{
    uint8_t rec[8];
    uint8_t style = 0;
    if (invisible)
        style = 1;
    if (fauxBold)
        style = static_cast<uint8_t>(style | 2);
    if (fauxItalic)
        style = static_cast<uint8_t>(style | 4);
    rec[0] = 0;
    rec[1] = style;
    *reinterpret_cast<uint16_t*>(&rec[2]) = static_cast<uint16_t>(glyphIndex);
    *reinterpret_cast<float*>(&rec[4]) = advance;

    uint8_t* current = rec;
    for (int count = 8; count != 0; --count)
    {
        FUN_1423e6b30(reinterpret_cast<uint8_t*>(this) + 0x60, current);
        ++current;
    }
}
}   // namespace f4m_1423e6160

// @f4 0x1423e6280
namespace f4m_1423e6280 {
namespace Scaleform {
class MemoryHeap;
class RefCountImpl;

// src: reasoned layout for the array's heap and inline storage
template <class T, size_t StaticCapacity, int Stat>
class ArrayStaticBuffPOD {
public:
    void PushBack(const T& value);

    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    T StaticBuffer[StaticCapacity];
    T* pData;
};

namespace Render {
class Font;
class Image;

template <class T>
class Rect {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

class TextLayout {
public:
    class Builder {
    public:
        void AddImage(Image* img, float scaleX, float scaleY, float baseLine, float advance);

    private:
        std::aligned_storage<64, 8>::type Param;
        Rect<float> Bounds;
        Rect<float> ClipBox;
        ArrayStaticBuffPOD<unsigned char, 1024, 2> Data;
        ArrayStaticBuffPOD<Font*, 32, 2> Fonts;
        ArrayStaticBuffPOD<Image*, 32, 2> Images;
        ArrayStaticBuffPOD<RefCountImpl*, 32, 2> RefCntData;
        Font* LastFont;
        float LastScale;
    };
};

// src: reasoned name for the image record in the text layout
struct ImageRecord {
    enum { ImageType = 8 };

    unsigned Type;
    Image* pImage;
    float ScaleX;
    float ScaleY;
    float BaseLine;
    float Advance;
};

// src: PC_PDB_2019 0x1423e6280
void TextLayout::Builder::AddImage(Image* const img, float scaleX, float scaleY, float baseLine,
                                   float advance)
{
    Image* const image = img;
    ImageRecord rec;
    rec.Type = ImageRecord::ImageType;
    rec.pImage = img;
    rec.BaseLine = baseLine;
    rec.Advance = advance;
    rec.ScaleX = scaleX;
    rec.ScaleY = scaleY;

    size_t i = 0;
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&rec);
    for (unsigned remaining = sizeof(rec); remaining != 0; --remaining) {
        Data.PushBack(*bytes++);
    }

    for (; i < Images.Size; ++i) {
        if (image == Images.pData[i]) {
            return;
        }
    }
    Images.PushBack(img);
}
}
}
}   // namespace f4m_1423e6280

// @f4 0x1423e6350
namespace f4m_1423e6350 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextLayout.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on recordData (render/render_textlayout.cpp:151).
// src: PC_PDB_2019 0x1423e6350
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
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const { return Data[i]; }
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
class Image;
}}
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
class Font;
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
        UByte           Tag;
        UByte           Flags;
        RefCountImpl*   pData;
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
        void AddRefCntData(RefCountImpl*);
    private:
        void recordData(const UByte* data);
        TextFieldParam  Param;
        RectF           Bounds;
        RectF           ClipBox;
        ArrayStaticBuffPOD<UByte,   StaticDataSize>     Data;
        ArrayStaticBuffPOD<Font*,   StaticFontSize>     Fonts;
        ArrayStaticBuffPOD<Image*,  StaticImageSize>    Images;
        ArrayStaticBuffPOD<RefCountImpl*, StaticRefCntSize> RefCntData;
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
void TextLayout::Builder::AddRefCntData(RefCountImpl* p)
{
    RefCntDataRecord rec = { Record_RefCntData, 0, p };
    recordData((const UByte*)&rec);
    for(UPInt i = 0; i < RefCntData.GetSize(); ++i)
    {
        if (p == RefCntData[i])
            return;
    }
    RefCntData.PushBack(p);
}
}}
}   // namespace f4m_1423e6350

// @f4 0x1423e6490
namespace f4m_1423e6490 {
namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char**);
inline unsigned long DecodeNextChar(const char** cursor) {
    const unsigned long code = DecodeNextChar_Advance0(cursor);
    if (!code)
        --*cursor;
    return code;
}
}
class MemoryHeap;
class RefCountImpl;
template<class T, int N, int Stat> class ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size, Reserved;
    T Static[N];
    T* Data;
public:
    void PushBack(const T& value);
};
namespace Render {
class Image;
class Font {
public:
    virtual ~Font();
    virtual const char* GetName() const;
    virtual int GetGlyphIndex(unsigned short code);
    virtual float GetAdvance(unsigned glyphIndex) const;
};
struct TextFieldParam { unsigned char storage[64]; };
template<class T> struct Rect { T x1, y1, x2, y2; };
class TextLayout {
    struct RecordChar {
        unsigned char Type, Flags;
        unsigned short GlyphIndex;
        float Advance;
    };
public:
    class Builder {
        TextFieldParam Param;
        Rect<float> Bounds, ClipBox;
        ArrayStaticBuffPOD<unsigned char, 1024, 2> Data;
        ArrayStaticBuffPOD<Font*, 32, 2> Fonts;
        ArrayStaticBuffPOD<Image*, 32, 2> Images;
        ArrayStaticBuffPOD<RefCountImpl*, 32, 2> RefCntData;
        Font* LastFont;
        float LastScale;
    public:
        void AddChar(unsigned glyph, float advance, bool invisible = false,
                     bool fauxBold = false, bool fauxItalic = false) {
            RecordChar record = {
                0, static_cast<unsigned char>((invisible ? 1 : 0) | (fauxBold ? 2 : 0) | (fauxItalic ? 4 : 0)),
                static_cast<unsigned short>(glyph), advance
            };
            const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&record);
            for (unsigned n = sizeof(record); n; --n)
                Data.PushBack(*bytes++);
        }
        void AddText(const char* utfStr);
    };
};

// src: PC_PDB_2019 0x1423e6490
void TextLayout::Builder::AddText(const char* utfStr) {
    while (unsigned long code = UTF8Util::DecodeNextChar(&utfStr)) {
        int glyph = LastFont->GetGlyphIndex(static_cast<unsigned short>(code));
        // Q14: Keep the font's advance before scaling it for the layout.
        float advance = LastFont->GetAdvance(glyph);
        AddChar(glyph, advance * LastScale);
    }
}
}
}
}   // namespace f4m_1423e6490

// @f4 0x1423e65c0
namespace f4m_1423e65c0 {
// src: PC_PDB_2019 0x1423e65c0
// Scaleform::Render::TextLayout::Builder::ChangeColor: appends an 8-byte
// color record (type 1 followed by the color) to the builder's byte buffer.

void FUN_1423e6b30(void *buffer, const unsigned char *value);

struct TextLayoutBuilderDataView
{
    unsigned char pad[0x60];
    unsigned char Data[1024 + 16];
};

void Scaleform_Render_TextLayout_Builder_ChangeColor(TextLayoutBuilderDataView *self, unsigned int color)
{
    unsigned int rec[2];
    rec[0] = 1;
    rec[1] = color;
    const unsigned char *p = reinterpret_cast<const unsigned char *>(rec);
    for (unsigned int n = 8; n != 0; --n, ++p)
    {
        FUN_1423e6b30(self->Data, p);
    }
}
}   // namespace f4m_1423e65c0

// @f4 0x1423e6620
namespace f4m_1423e6620 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextLayout.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on recordData (render/render_textlayout.cpp:151).
// src: PC_PDB_2019 0x1423e6620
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
struct ArrayDefaultPolicy
{
};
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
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
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const { return Data[i]; }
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
public:
     virtual ~RefCountImplCore();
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
namespace Scaleform {
class String
{
};
}
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform { namespace Render {
class FontCacheHandle;
struct TextureGlyph : public RefCountBase<TextureGlyph, Stat_Default_Mem>
{
};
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
class Font;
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
    };
    struct FontRecord
    {
        UByte   Tag;
        UByte   Flags;
        UInt16  Filler;
        float   mSize;
        Font*   pFont;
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
        void ChangeFont(Font* f, float size);
    private:
        void recordData(const UByte* data);
        TextFieldParam  Param;
        RectF           Bounds;
        RectF           ClipBox;
        ArrayStaticBuffPOD<UByte,   StaticDataSize>     Data;
        ArrayStaticBuffPOD<Font*,   StaticFontSize>     Fonts;
        ArrayStaticBuffPOD<Image*,  StaticImageSize>    Images;
        ArrayStaticBuffPOD<RefCountImpl*, StaticRefCntSize> RefCntData;
        Font*                                           LastFont;
        float                                           LastScale;
    };
};
}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
class GlyphRaster : public RefCountBaseNTS<GlyphRaster, StatRender_Font_Mem>
{
};
class GlyphShape : public ShapeDataPacked<ArrayLH_POD<UByte> >
{
};
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
public:
    virtual const char* GetName() const = 0;
    virtual int    GetGlyphIndex(UInt16 code) = 0;
    virtual float  GetAdvance(unsigned glyphIndex) const = 0;
    virtual float  GetKerningAdjustment(unsigned lastCode, unsigned thisCode) const = 0;
    virtual float  GetGlyphWidth(unsigned glyphIndex) const = 0;
    virtual float  GetGlyphHeight(unsigned glyphIndex) const = 0;
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const = 0;
    virtual bool IsHintedVectorGlyph(unsigned glyphIndex, unsigned hintedSize) const;
    virtual bool IsHintedRasterGlyph(unsigned glyphIndex, unsigned hintedSize) const;
    virtual const TextureGlyph* GetTextureGlyph(unsigned glyphIndex) const ;
    virtual void*       GetTextureGlyphData() const ;
    virtual void        SetTextureGlyphData(void*) ;
    virtual float GetTextureGlyphHeight() const ;
    virtual const ShapeDataInterface* GetPermanentGlyphShape(unsigned glyphIndex) const = 0;
    virtual bool GetTemporaryGlyphShape(unsigned glyphIndex, unsigned hintedSize, GlyphShape* shape);
    virtual bool GetGlyphRaster(unsigned glyphIndex, unsigned hintedSize, GlyphRaster* raster);
    virtual int         GetCharValue(unsigned glyphIndex) const ;
    virtual unsigned    GetGlyphShapeCount() const ;
    virtual bool        HasVectorOrRasterGlyphs() const ;
    virtual String      GetCharRanges() const ;
    virtual float       GetNominalGlyphWidth() const  ;
    virtual float       GetNominalGlyphHeight() const ;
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
void TextLayout::Builder::ChangeFont(Font* f, float size)
{
    FontRecord rec = { Record_Font, 0, 0, size, f };
    recordData((const UByte*)&rec);
    LastFont = f;
    LastScale = size / f->GetNominalGlyphHeight();
    for(UPInt i = 0; i < Fonts.GetSize(); ++i)
    {
        if (f == Fonts[i])
            return;
    }
    Fonts.PushBack(f);
}
}}
}   // namespace f4m_1423e6620

// @f4 0x1423e66f0
namespace f4m_1423e66f0 {
struct Buffer_1423e66f0 {
    void* data;
    uint64_t length;
    uint64_t capacity;
};

void FUN_1423e70e0(Buffer_1423e66f0* self, Buffer_1423e66f0* other, uint64_t flag);

void FUN_1423e66f0(Buffer_1423e66f0* self)
{
    if (self->length > 0 && (self->capacity & ~1ULL) > 0)
        FUN_1423e70e0(self, self, 0);
    self->length = 0;
}
}   // namespace f4m_1423e66f0

// @f4 0x1423e6740
namespace f4m_1423e6740 {
extern "C" void FUN_14210ec90(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_1423e6740 {
    uint8_t unk00[0x70];
    void* unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint8_t unk88[8];
    void** unk90;
    uint64_t unk98;
    void** unk_a0;
    uint64_t unk_a8;
    void** unk_b0;
    uint64_t unk_b8;
};

extern "C" void FUN_1423e6740(Cls_1423e6740* self)
{
    uint64_t i = 0;
    if (self->unk98 > 0) {
        do {
            FUN_14210ec90(self->unk90[i]);
            ++i;
        } while (i < self->unk98);
    }

    i = 0;
    if (self->unk_a8 > 0) {
        do {
            void* p = self->unk_a0[i];
            void** vtbl = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtbl[2])(p);
            ++i;
        } while (i < self->unk_a8);
    }

    i = 0;
    if (self->unk_b8 > 0) {
        do {
            FUN_14210ec90(self->unk_b0[i]);
            ++i;
        } while (i < self->unk_b8);
    }

    if (self->unk78 > 0 && (self->unk80 & ~1ULL) > 0) {
        void* p = self->unk70;
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(DAT_146577eb0);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(DAT_146577eb0, p);
            self->unk70 = nullptr;
        }
        self->unk80 = 0;
    }
    self->unk78 = 0;
}
}   // namespace f4m_1423e6740

// @f4 0x1423e6830
namespace f4m_1423e6830 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextLayout.cpp, TextLayout::Create
// src: PC_PDB_2019 0x1423e6830

extern "C" void* memcpy(void*, const void*, size_t);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;
class MemoryHeap;

class RefCountVImpl {
public:
    virtual ~RefCountVImpl() {}
    void AddRef();
};
class RefCountImpl : public RefCountVImpl {};

template<class T, int SID> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt Capacity;
};

template<class T, class Allocator, class SizePolicy>
class ArrayData
{
public:
    T*         Data;
    UPInt      Size;
    SizePolicy Policy;
    void Resize(UPInt newSize);
};

template<class T, int SID, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD
{
public:
    typedef ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> ArrayDataType;
    ArrayDataType Data;
    UPInt GetSize() const { return Data.Size; }
    void  Resize(UPInt newSize) { Data.Resize(newSize); }
    T& operator[](UPInt i) { return Data.Data[i]; }
    const T& operator[](UPInt i) const { return Data.Data[i]; }
};

template<class T, int StaticSize, int SID>
class ArrayStaticBuffPOD
{
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Data[i]; }
    T& operator[](UPInt i) { return Data[i]; }
    MemoryHeap* pHeap;
    UPInt       Size;
    UPInt       Reserved;
    T           Static[StaticSize];
    T*          Data;
};

namespace Render {

template<class T>
class RectData
{
public:
    __declspec(align(16)) T x1;
    T y1, x2, y2;
};

template<class T> class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    Rect(const Rect& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; }
    void SetRect(T a, T b, T c, T d) { x1 = a; y1 = b; x2 = c; y2 = d; }
    Rect& operator=(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); return *this; }
};
typedef Rect<float> RectF;

struct TextFieldParam { char Raw[64]; };

class Font : public RefCountVImpl {};
class Image
{
public:
    virtual void f0();
    virtual void AddRef();
    virtual void Release();
};

class TextLayout
{
public:
    class Builder
    {
    public:
        TextFieldParam Param;
        RectF          Bounds;
        RectF          ClipBox;
        ArrayStaticBuffPOD<UByte, 1024, 2>      Data;
        ArrayStaticBuffPOD<Font*, 32, 2>        Fonts;
        ArrayStaticBuffPOD<Image*, 32, 2>       Images;
        ArrayStaticBuffPOD<RefCountImpl*, 32, 2> RefCntData;
    };

    void Create(const Builder& builder);

    char                       pad0[16];
    TextFieldParam             Param;
    RectF                      Bounds;
    RectF                      ClipBox;
    ArrayLH_POD<UByte, 74>     Data;
    UPInt                      DataSize;
    Font**                     pFonts;
    UPInt                      FontCount;
    Image**                    pImages;
    UPInt                      ImageCount;
    RefCountImpl**             pRefCntData;
    UPInt                      RefCntCount;
};

void TextLayout::Create(const Builder& builder)
{
    pFonts = 0; FontCount = 0;
    pImages = 0; ImageCount = 0;
    pRefCntData = 0; RefCntCount = 0;

    Bounds  = builder.Bounds;
    ClipBox = builder.ClipBox;
    Param   = builder.Param;

    DataSize = builder.Data.GetSize();
    UPInt fonts = (DataSize + sizeof(void*)-1) & ~(sizeof(void*)-1);
    UPInt total = fonts + (builder.Fonts.GetSize() + builder.Images.GetSize() + builder.RefCntData.GetSize()) * sizeof(void*);
    Data.Resize(total);
    UPInt off = fonts;
    if (builder.Fonts.GetSize())
    {
        pFonts = (Font**)(&Data[off]);
        FontCount = builder.Fonts.GetSize();
        off += FontCount * sizeof(void*);
    }
    if (builder.Images.GetSize())
    {
        pImages = (Image**)(&Data[off]);
        ImageCount = builder.Images.GetSize();
        off += ImageCount * sizeof(void*);
    }
    if (builder.RefCntData.GetSize())
    {
        pRefCntData = (RefCountImpl**)(&Data[off]);
        RefCntCount = builder.RefCntData.GetSize();
        off += RefCntCount * sizeof(void*);
    }

    if (builder.Data.GetSize())
        memcpy(&Data[0], &builder.Data[0], DataSize);

    if (pFonts)
        memcpy(pFonts, &builder.Fonts[0], FontCount * sizeof(void*));

    if (pImages)
        memcpy(pImages, &builder.Images[0], ImageCount * sizeof(void*));

    if (pRefCntData)
        memcpy(pRefCntData, &builder.RefCntData[0], RefCntCount * sizeof(void*));

    UPInt i;
    for(i = 0; i < FontCount; ++i)
        pFonts[i]->AddRef();

    for(i = 0; i < ImageCount; ++i)
        pImages[i]->AddRef();

    for(i = 0; i < RefCntCount; ++i)
        pRefCntData[i]->AddRef();
}

}}
}   // namespace f4m_1423e6830

// @f4 0x1423e6b30
namespace f4m_1423e6b30 {
struct MemoryHeap_1423e6b30 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6b30*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1423e6b30*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6b30*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1423e6b30* DAT_146577eb0;


struct ArrayStaticBuffPOD_1423e6b30 {
    MemoryHeap_1423e6b30* pHeap;
    size_t Size;
    size_t Reserved;
    uint8_t StaticBuff[1024];
    uint8_t* Data;

    void PushBack(const uint8_t& val);
};

// src: PC_PDB_2019 0x1423e6b30
void ArrayStaticBuffPOD_1423e6b30::PushBack(const uint8_t& val) {
    if (Size < 1024) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 1024) {
        Reserved *= 2;
        uint8_t* newData;
        if (pHeap) {
            newData = static_cast<uint8_t*>(pHeap->Alloc(Reserved * sizeof(uint8_t), 0));
        } else {
            newData = static_cast<uint8_t*>(DAT_146577eb0->AllocAutoHeap(this, Reserved * sizeof(uint8_t), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<uint8_t*>(DAT_146577eb0->Realloc(Data, Reserved * sizeof(uint8_t)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_1423e6b30

// @f4 0x1423e6c70
namespace f4m_1423e6c70 {
struct MemoryHeap_1423e6c70 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6c70*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1423e6c70*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6c70*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1423e6c70* DAT_146577eb0;


typedef void* ElemT_1423e6c70;
struct ArrayStaticBuffPOD_1423e6c70 {
    MemoryHeap_1423e6c70* pHeap;
    size_t Size;
    size_t Reserved;
    ElemT_1423e6c70 StaticBuff[32];
    ElemT_1423e6c70* Data;

    void PushBack(const ElemT_1423e6c70& val);
};

// src: PC_PDB_2019 0x1423e6c70
void ArrayStaticBuffPOD_1423e6c70::PushBack(const ElemT_1423e6c70& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        ElemT_1423e6c70* newData;
        if (pHeap) {
            newData = static_cast<ElemT_1423e6c70*>(pHeap->Alloc(Reserved * sizeof(ElemT_1423e6c70), 0));
        } else {
            newData = static_cast<ElemT_1423e6c70*>(DAT_146577eb0->AllocAutoHeap(this, Reserved * sizeof(ElemT_1423e6c70), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<ElemT_1423e6c70*>(DAT_146577eb0->Realloc(Data, Reserved * sizeof(ElemT_1423e6c70)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_1423e6c70

// @f4 0x1423e6dc0
namespace f4m_1423e6dc0 {
struct MemoryHeap_1423e6dc0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6dc0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1423e6dc0*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6dc0*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1423e6dc0* DAT_146577eb0;


typedef void* ElemT_1423e6dc0;
struct ArrayStaticBuffPOD_1423e6dc0 {
    MemoryHeap_1423e6dc0* pHeap;
    size_t Size;
    size_t Reserved;
    ElemT_1423e6dc0 StaticBuff[32];
    ElemT_1423e6dc0* Data;

    void PushBack(const ElemT_1423e6dc0& val);
};

// src: PC_PDB_2019 0x1423e6dc0
void ArrayStaticBuffPOD_1423e6dc0::PushBack(const ElemT_1423e6dc0& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        ElemT_1423e6dc0* newData;
        if (pHeap) {
            newData = static_cast<ElemT_1423e6dc0*>(pHeap->Alloc(Reserved * sizeof(ElemT_1423e6dc0), 0));
        } else {
            newData = static_cast<ElemT_1423e6dc0*>(DAT_146577eb0->AllocAutoHeap(this, Reserved * sizeof(ElemT_1423e6dc0), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<ElemT_1423e6dc0*>(DAT_146577eb0->Realloc(Data, Reserved * sizeof(ElemT_1423e6dc0)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_1423e6dc0

// @f4 0x1423e6f10
namespace f4m_1423e6f10 {
struct MemoryHeap_1423e6f10 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6f10*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1423e6f10*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1423e6f10*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1423e6f10* DAT_146577eb0;


typedef void* ElemT_1423e6f10;
struct ArrayStaticBuffPOD_1423e6f10 {
    MemoryHeap_1423e6f10* pHeap;
    size_t Size;
    size_t Reserved;
    ElemT_1423e6f10 StaticBuff[32];
    ElemT_1423e6f10* Data;

    void PushBack(const ElemT_1423e6f10& val);
};

// src: PC_PDB_2019 0x1423e6f10
void ArrayStaticBuffPOD_1423e6f10::PushBack(const ElemT_1423e6f10& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        ElemT_1423e6f10* newData;
        if (pHeap) {
            newData = static_cast<ElemT_1423e6f10*>(pHeap->Alloc(Reserved * sizeof(ElemT_1423e6f10), 0));
        } else {
            newData = static_cast<ElemT_1423e6f10*>(DAT_146577eb0->AllocAutoHeap(this, Reserved * sizeof(ElemT_1423e6f10), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<ElemT_1423e6f10*>(DAT_146577eb0->Realloc(Data, Reserved * sizeof(ElemT_1423e6f10)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_1423e6f10
