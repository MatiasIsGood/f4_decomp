// src/f4staging/f4blk_142290000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x142293aa0
namespace f4m_142293aa0 {
namespace Scaleform {

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
    volatile int RefCount;
};

class Log : public RefCountVImpl {
public:
    void LogError(const char* pfmt, ...);
};

template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    Ptr(C* psrc) : pObject(psrc)
    {
        if (psrc)
            psrc->AddRef();
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    Ptr<C>& operator=(C* psrc)
    {
        if (psrc)
            psrc->AddRef();
        if (pObject)
            pObject->Release();
        pObject = psrc;
        return *this;
    }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    operator bool() const { return pObject != 0; }

    C* pObject;
};

class String {
public:
    struct DataDesc {
        size_t Size;
        volatile int RefCount;
        char Data[1];
    };
    const char* ToCStr() const { return GetData()->Data; }
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeData & ~(size_t)3); }
    size_t HeapTypeData;
};

namespace GFx {

class ResourceBinding;

class Resource {
public:
    enum ResourceType { RT_None, RT_Image, RT_Font };
    enum { RT_TypeCode_Mask = 0xFF00, RT_TypeCode_Shift = 8 };

    virtual ~Resource();
    virtual void* GetKey();
    virtual unsigned GetResourceTypeCode() const;
    ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift); }

    void AddRef();
    void Release();
};

class FontResource : public Resource {};

struct ResourceBindData {
    Ptr<Resource> pResource;
    ResourceBinding* pBinding;
    ResourceBindData() : pBinding(0) {}
};

class ResourceBinding {
public:
    void GetResourceData_Locked(ResourceBindData* pdata, unsigned index) const;
    void GetResourceData(ResourceBindData* pdata, unsigned index) const
    {
        if (Frozen && (index < ResourceCount))
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }

    void* pOwnerDefImpl;
    volatile unsigned ResourceCount;      // +0x08
    ResourceBindData* volatile pResources;   // +0x10
    char Lock[0x40 - 0x18];
    volatile bool Frozen;                 // +0x40 (set by the loading thread when binding completes)
};

class ResourceHandle {
public:
    enum HandleType { RH_Pointer, RH_Index };
    bool IsIndex() const { return HType == RH_Index; }
    unsigned GetBindIndex() const { return BindIndex; }
    Resource* GetResourcePtr() const { return (HType == RH_Pointer) ? pResource : 0; }

    HandleType HType;   // +0x00
    union {
        unsigned BindIndex;
        Resource* pResource;
    };                  // +0x08
};

class ResourceId {
public:
    enum { IdIndex_Mask = 0xFFFF };
    unsigned GetIdIndex() const { return Id & IdIndex_Mask; }
    unsigned long Id;
};

class TextFieldDef {
public:
    char unmodelled00[0x20];
    ResourceHandle pFont;    // +0x20
    ResourceId FontId;       // +0x30
    char unmodelled34[0x70 - 0x34];
    String DefaultText;      // +0x70
};

class TextField {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual Log* GetLog() const;   // slot 0x260

    FontResource* GetFontResource();

    char unmodelled08[0x28 - 0x08];
    ResourceId Id;                 // +0x28
    char unmodelled2c[0xd8 - 0x2c];
    Ptr<TextFieldDef> pDef;        // +0xd8
    void* pDocument;               // +0xe0
    ResourceBinding* pBinding;     // +0xe8

    ResourceId GetId() const { return Id; }
};

// src: PC_PDB_2019 0x142293aa0
FontResource* TextField::GetFontResource()
{
    if (!pDef->FontId.GetIdIndex())
        return 0;
    ResourceBinding* pbinding = pBinding;
    ResourceBindData fontData;
    if (pDef->pFont.IsIndex()) {
        pbinding->GetResourceData(&fontData, pDef->pFont.GetBindIndex());
    } else {
        fontData.pBinding = pbinding;
        fontData.pResource = pDef->pFont.GetResourcePtr();
    }
    if (!fontData.pResource) {
        Ptr<Log> plog = GetLog();
        if (plog)
            plog->LogError("Resource for font id = %d is not found in text field id = %d, def text = '%s'",
                           pDef->FontId.GetIdIndex(), GetId().GetIdIndex(), pDef->DefaultText.ToCStr());
    } else if (fontData.pResource->GetResourceType() != Resource::RT_Font) {
        Ptr<Log> plog = GetLog();
        if (plog)
            plog->LogError("Font id = %d is referring to non-font resource in text field id = %d, def text = '%s'",
                           pDef->FontId.GetIdIndex(), GetId().GetIdIndex(), pDef->DefaultText.ToCStr());
    } else {
        return (FontResource*)fontData.pResource.GetPtr();
    }
    return 0;
}

}   // GFx
}   // Scaleform
}   // namespace f4m_142293aa0

// @f4 0x142293d60
namespace f4m_142293d60 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp:263, TextField::GetInitialFormats

namespace Scaleform {

typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned int        UInt32;
typedef unsigned __int64    UPInt;

enum StatBasicValues
{
    StatGroup_Default = 0,
    StatGroup_Core    = 16,
    Stat_Mem          = StatGroup_Default + 1,
    Stat_Default_Mem  = Stat_Mem + 1,
};

enum GStatRenderer
{
    StatGroup_Renderer = 1 << 6,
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

class MemoryHeap
{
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
    virtual void* Alloc(UPInt size, const void* info = 0);
};

} // Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0; // src: Scaleform::Memory::pGlobalHeap, Kernel/SF_Memory.h:107

namespace Scaleform {

// src: Kernel/SF_RefCount.h:67
class RefCountImplCore
{
protected:
    volatile int RefCount; // src: Kernel/SF_RefCount.h:70
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
    int GetRefCount() const { return RefCount; }
};

// src: Kernel/SF_RefCount.h:143
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: Kernel/SF_RefCount.h:103
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;
public:
    RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
    int GetRefCount() const { return RefCount; }
};

// src: Kernel/SF_RefCount.h:166
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;
};

// src: Kernel/SF_Memory.h:165 (SF_MEMORY_REDEFINE_NEW_IMPL, operator new(UPInt) via SF_ALLOC)
// src: Kernel/SF_Memory.h:123 (Memory::Alloc -> pGlobalHeap->Alloc(size))
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }
    void* operator new(UPInt sz) { return DAT_146577eb0->Alloc(sz, 0); }
    void operator delete(void* p) { }
};

// src: Kernel/SF_RefCount.h:241
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
    RefCountBase() : RefCountBaseStatImpl<RefCountImpl, Stat>() { }
};

// src: Kernel/SF_RefCount.h:272
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
public:
    RefCountBaseNTS() : RefCountBaseStatImpl<RefCountNTSImpl, Stat>() { }
};

// src: Kernel/SF_RefCount.h:364 (Ptr)
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) { }
    Ptr(C& robj) : pObject(&robj) { }
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C& operator * () const { return *pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

// src: Kernel/SF_String.h:60
class String
{
    friend class StringLH;
    friend class StringDH;
protected:
    enum FlagConstants
    {
        Flag_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
    };
    struct DataDesc
    {
        UPInt         Size;
        volatile int  RefCount;
        char          Data[1];
        static UPInt GetLengthFlagBit() { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
    };
    enum HeapType
    {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };
    union
    {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union
    {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    static int CompareNoCase(const char* a, const char* b); // src: Kernel/SF_String.h:256
    const char* ToCStr() const          { return GetData()->Data; } // src: Kernel/SF_String.h:199
    UPInt       GetSize() const         { return GetData()->GetSize(); } // src: Kernel/SF_String.h:202
};

// src: Kernel/SF_String.h:426
class StringLH : public String
{
public:
    StringLH(); // src: Kernel/SF_String.h:440
    void operator = (const char* str);
};

// src: Kernel/SF_String.h:462
class StringDH : public String
{
    MemoryHeap* pHeap;
public:
    StringDH(MemoryHeap* pheap = 0);
};

// src: Kernel/SF_Log.h:153
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
public:
    Log() { }
    virtual ~Log();
    void LogError(const char* fmt, ...); // src: Kernel/SF_Log.h:189
};

// src: Kernel/SF_Atomic.h:927 (Lock holds a CRITICAL_SECTION on Windows, 0x28 bytes)
class Lock
{
    char cs[0x28];
public:
    Lock() { }
    ~Lock() { }
};

} // Scaleform

namespace Scaleform { namespace Render {

// src: Render/Render_Color.h:70
class Color
{
public:
    struct Rgb32
    {
        UInt8 Blue;
        UInt8 Green;
        UInt8 Red;
        UInt8 Alpha;
    };
    union
    {
        Rgb32  Channels;
        UInt32 Raw;
    };
    Color() { }
    Color(UInt32 raw32) { SetColor(raw32); }
    const Color& operator = (const Color& c) { Raw = c.Raw; return *this; }
    void SetColor(UInt32 raw) { Raw = raw; }
    void SetRGBA(UInt8 r, UInt8 g, UInt8 b, UInt8 a)
    {
        Channels.Red   = r;
        Channels.Green = g;
        Channels.Blue  = b;
        Channels.Alpha = a;
    }
    UInt32 ToColor32() const { return Raw; } // src: Render/Render_Color.h:216
};

// src: Render/Render_Twips.h:28
template <typename T> T TwipsToPixels(T x) { return T((x) / T(20.)); }
template <> inline float TwipsToPixels(float x) { return x * 0.05f; }

struct RectF
{
    float x1;
    float y1;
    float x2;
    float y2;
};

// src: Render/Render_Font.h:103
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
public:
    enum FontFlags
    {
        FF_Italic        = 0x0001,
        FF_Bold          = 0x0002,
        FF_NotResolved   = 0x0040,
    };
    Font(unsigned fontFlags = 0);
    virtual ~Font();
    virtual const char* GetName() const = 0;
    bool IsItalic() const   { return (Flags & FF_Italic) != 0; }
    bool IsBold() const     { return (Flags & FF_Bold) != 0; }
    bool IsResolved() const { return (Flags & FF_NotResolved) == 0; }
protected:
    float    Ascent;
    float    Descent;
    float    Leading;
    unsigned Flags;
};

}} // Scaleform::Render

namespace Scaleform { namespace Render { namespace Text {

class Allocator;
class DocView;
class FontManagerBase;

// src: Render/Text/Text_FontManager.h:29
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
protected:
    FontManagerBase* pFontManager;
    unsigned         OverridenFontFlags;
    StringLH         FontName;
    float            FontScaleFactor;
    Ptr<Font>        pFont;
public:
    FontHandle(FontManagerBase* pmanager, Font* pfont,
               const char* pfontName = 0, unsigned overridenFontFlags = 0)
        : pFontManager(pmanager), OverridenFontFlags(overridenFontFlags),
          FontScaleFactor(1.0f), pFont(pfont)
    {
        if (pfontName && (String::CompareNoCase(pfont->GetName(), pfontName) != 0))
            FontName = pfontName;
    }
    virtual ~FontHandle();
    Font* GetFont() const { return pFont; }
};

// src: Render/Text/Text_Core.h:85
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};

// src: Render/Text/Text_Core.h:109
struct HTMLImageTagDesc : public ImageDesc
{
};

// src: Render/Text/Text_Core.h:137
class TextFormat
{
private:
    class Allocator* pAllocator;
    mutable unsigned RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
    SInt16                          LetterSpacing;
    UInt16                          FontSize;
    UInt8                           FormatFlags;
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
        PresentMask_SingleFontName = 0x1000
    };
    UInt16                          PresentMask;
public:
    void InitByDefaultValues();
    void SetBold(bool bold = true);
    void SetItalic(bool italic = true);
    void SetColor(const Color& color) { ColorV = color.ToColor32(); PresentMask |= PresentMask_Color; }
    void SetFontSizeInFixp(unsigned fontSize)
    {
        FontSize = (fontSize <= 65536) ? (UInt16)fontSize : (UInt16)65535u;
        PresentMask |= PresentMask_FontSize;
    }
    void SetFontName(const String& fontName);
    void SetFontName(const char* pfontName, UPInt fontNameSz = (UPInt)-1);
    void SetFontHandle(FontHandle* pfontHandle);
};

// src: Render/Text/Text_Core.h:324
class ParagraphFormat
{
public:
    enum AlignType
    {
        Align_Left    = 0,
        Align_Right   = 1,
        Align_Justify = 2,
        Align_Center  = 3
    };
private:
    class Allocator* pAllocator;
    mutable unsigned RefCount;
protected:
    unsigned*  pTabStops;
    UInt16     BlockIndent;
    SInt16     Indent;
    SInt16     Leading;
    UInt16     LeftMargin;
    UInt16     RightMargin;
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
    UInt16     PresentMask;
public:
    ParagraphFormat() :
        pAllocator(NULL),
        RefCount(1), pTabStops(NULL), BlockIndent(0), Indent(0), Leading(0),
        LeftMargin(0), RightMargin(0), PresentMask(0)
    {}
    ~ParagraphFormat();
    void InitByDefaultValues();
    void SetAlignment(AlignType align)
    {
        PresentMask = (UInt16)((PresentMask & (~Mask_Align)) | ((align << Shift_Align) & Mask_Align));
        PresentMask |= PresentMask_Alignment;
    }
    void SetIndent(int value)       { Indent = (SInt16)value; PresentMask |= PresentMask_Indent; }
    void SetLeading(int value)      { Leading = (SInt16)value; PresentMask |= PresentMask_Leading; }
    void SetLeftMargin(unsigned value)  { LeftMargin = (UInt16)value; PresentMask |= PresentMask_LeftMargin; }
    void SetRightMargin(unsigned value) { RightMargin = (UInt16)value; PresentMask |= PresentMask_RightMargin; }
};

}}} // Scaleform::Render::Text

namespace Scaleform { namespace GFx {

class MovieDefImpl;
class ResourceBinding;
struct ResourceBindData;
class FontResource;

// src: GFx/GFx_Resource.h:62
class ResourceId
{
    UInt32 Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask = 0x0000FFFFu,
        InvalidId            = (1 << 18)
    };
    explicit ResourceId() { Id = InvalidId; }
    explicit ResourceId(UInt32 resId) { Id = resId; }
    unsigned GetIdIndex() const { return Id & IdType_Bit_IndexMask; }
};

class ResourceLibBase;
class ResourceReport;
struct ResourceKey
{
};

// src: GFx/GFx_Resource.h:357
class Resource
{
    int              RefCount;
    ResourceLibBase* pLib;
public:
    Resource() : RefCount(1), pLib(0) { }
    virtual ~Resource();
    virtual ResourceKey GetKey();
    virtual unsigned    GetResourceTypeCode() const;
    virtual ResourceReport* GetResourceReport();
    void AddRef();
    void Release();
    enum ResourceType
    {
        RT_None = 0,
        RT_Image,
        RT_Font,
        RT_TypeCode_Mask  = 0xFF00,
        RT_TypeCode_Shift = 8
    };
    ResourceType GetResourceType() const
    {
        return (ResourceType)((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
    }
};

// src: GFx/GFx_Player.h:177
class MovieDef : public Resource
{
};

// src: GFx/GFx_MovieDef.h:1159
class MovieDefImpl : public MovieDef
{
};

class MovieImpl
{
public:
    bool FindExportedResource(MovieDefImpl* localDef, ResourceBindData* pdata, const String& symbol);
};

// src: GFx/GFx_ResourceHandle.h:49
class ResourceHandle
{
protected:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };
    HandleType HType;
    union
    {
        unsigned BindIndex;
        Resource* pResource;
    };
public:
    ResourceHandle()
    {
        HType     = RH_Pointer;
        pResource = 0;
    }
    explicit ResourceHandle(Resource* presource)
    {
        HType     = RH_Pointer;
        pResource = presource;
        if (presource)
            presource->AddRef();
    }
    ResourceHandle(const ResourceHandle& src)
    {
        HType     = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }
    ~ResourceHandle()
    {
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
    }
    bool         IsIndex() const { return (HType == RH_Index); }
    unsigned     GetBindIndex() const { return BindIndex; }
    Resource*    GetResourcePtr() const { return (HType == RH_Pointer) ? pResource : 0; }
};

// src: GFx/GFx_ResourceHandle.h:138
template<class C>
class ResourcePtr : public ResourceHandle
{
public:
    ResourcePtr() : ResourceHandle() { }
    ResourcePtr(C* pres) : ResourceHandle(pres) { }
    ResourcePtr(const ResourcePtr& src) : ResourceHandle(src) { }
};

// src: GFx/GFx_ResourceHandle.h:186
struct ResourceBindData
{
    Ptr<Resource>    pResource;
    ResourceBinding* pBinding;
    ResourceBindData()
    {
        pBinding = 0;
    }
    ResourceBindData(const ResourceBindData& src)
    {
        pResource = src.pResource;
        pBinding  = src.pBinding;
    }
    ResourceBindData& operator = (const ResourceBindData& src)
    {
        pResource = src.pResource;
        pBinding  = src.pBinding;
        return *this;
    }
};

// src: GFx/GFx_ResourceHandle.h:214
class ResourceBinding
{
    MemoryHeap*                     pHeap;
    volatile unsigned               ResourceCount;
    ResourceBindData* volatile      pResources;
    mutable Lock                    ResourceLock;
    volatile bool                   Frozen;
    union
    {
        Resource*        pOwnerDefRes;
        MovieDefImpl*    pOwnerDefImpl;
    };
public:
    MovieDefImpl* GetOwnerDefImpl() const { return pOwnerDefImpl; }
    void GetResourceData_Locked(ResourceBindData* pdata, unsigned index) const;
    void GetResourceData(ResourceBindData* pdata, unsigned index) const
    {
        if (Frozen && (index < ResourceCount))
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }
    ResourceBindData GetResourceData(const ResourceHandle& h)
    {
        ResourceBindData bd;
        if (h.IsIndex())
            GetResourceData(&bd, h.GetBindIndex());
        else
        {
            bd.pBinding  = this;
            bd.pResource = h.GetResourcePtr();
        }
        return bd;
    }
};

// src: GFx/GFx_FontResource.h:544
class FontResource : public Resource
{
    Ptr<Render::Font> pFont;
public:
    Render::Font* GetFont() const { return pFont; }
};

// src: GFx/GFx_CharacterDef.h:70
class CharacterDef : public Resource
{
    ResourceId Id;
};

// src: GFx/GFx_TextFieldDef.h:31
struct TextFieldDef : public CharacterDef
{
    ResourcePtr<FontResource> pFont;
    ResourceId              FontId;
    StringLH                FontClass;
    Render::RectF           TextRect;
    float                   TextHeight;
    Render::Color           ColorV;
    int                     MaxLength;
    float                   LeftMargin;
    float                   RightMargin;
    float                   Indent;
    float                   Leading;
    StringLH                DefaultText;
    StringLH                VariableName;
    enum
    {
        Flags_WordWrap      = 0x1,
        Flags_Multiline     = 0x2,
        Flags_Password      = 0x4,
        Flags_ReadOnly      = 0x8,
        Flags_AutoSize      = 0x10,
        Flags_Selectable    = 0x20,
        Flags_Border        = 0x40,
        Flags_Html          = 0x80,
        Flags_UseDeviceFont = 0x100,
        Flags_HasLayout     = 0x200
    };
    UInt16                  Flags;
    enum alignment
    {
        ALIGN_LEFT = 0,
        ALIGN_RIGHT,
        ALIGN_CENTER,
        ALIGN_JUSTIFY
    };
    alignment Alignment;

    bool IsHtml() const            { return (Flags & Flags_Html) != 0; }
    bool DoesUseDeviceFont() const { return (Flags & Flags_UseDeviceFont) != 0; }
    bool HasLayout() const         { return (Flags & Flags_HasLayout) != 0; }
};

class ASMovieRootBase
{
    char pad[0x10];
public:
    MovieImpl* pMovieImpl;
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

// src: GFx/GFx_DisplayObject.h:118
class DisplayObjectBase
{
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
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual void* v18();
    virtual void* v19();
    virtual void* v20();
    virtual void* v21();
    virtual void* v22();
    virtual void* v23();
    virtual void* v24();
    virtual void* v25();
    virtual void* v26();
    virtual void* v27();
    virtual void* v28();
    virtual void* v29();
    virtual void* v30();
    virtual void* v31();
    virtual void* v32();
    virtual void* v33();
    virtual void* v34();
    virtual void* v35();
    virtual void* v36();
    virtual void* v37();
    virtual void* v38();
    virtual void* v39();
    virtual void* v40();
    virtual void* v41();
    virtual void* v42();
    virtual void* v43();
    virtual void* v44();
    virtual void* v45();
    virtual void* v46();
    virtual void* v47();
    virtual void* v48();
    virtual void* v49();
    virtual void* v50();
    virtual void* v51();
    virtual void* v52();
    virtual void* v53();
    virtual void* v54();
    virtual void* v55();
    virtual void* v56();
    virtual void* v57();
    virtual void* v58();
    virtual void* v59();
    virtual void* v60();
    virtual void* v61();
    virtual void* v62();
    virtual void* v63();
    virtual void* v64();
    virtual void* v65();
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual void* v67();
    virtual void* v68();
    virtual void* v69();
    virtual void* v70();
    virtual void* v71();
    virtual void* v72();
    virtual void* v73();
    virtual void* v74();
    virtual void* v75();
    virtual Log* GetLog() const;
    char             pad[0x20 - 8];
    ASMovieRootBase* pASRoot;
    ResourceId       Id;
    char             padToDef[0xd8 - 0x2c];
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
    ResourceId GetId() const { return Id; }
};

// src: GFx/GFx_FontManager.h:33
class FontHandle : public Render::Text::FontHandle
{
public:
    Ptr<MovieDef> pSourceMovieDef;
    FontHandle(Render::Text::FontManagerBase* pmanager, Render::Font* pfont,
               const char* pfontName = 0, unsigned overridenFontFlags = 0,
               MovieDef* pdefImpl = 0)
        : Render::Text::FontHandle(pmanager, pfont, pfontName, overridenFontFlags),
          pSourceMovieDef(pdefImpl)
    {
    }
    virtual ~FontHandle();
};

// src: GFx/GFx_TextField.h:39
class TextField : public DisplayObjectBase
{
public:
    Ptr<TextFieldDef>             pDef;
    Ptr<Render::Text::DocView>    pDocument;
    ResourceBinding*              pBinding;
    TextFieldDef* GetTextFieldDef() const { return pDef; }
    void GetInitialFormats(Render::Text::TextFormat* ptextFmt, Render::Text::ParagraphFormat* pparaFmt);
};

}} // Scaleform::GFx

namespace Scaleform { namespace GFx {

// src: GFx/GFx_TextField.cpp:263
void TextField::GetInitialFormats(Render::Text::TextFormat* ptextFmt, Render::Text::ParagraphFormat* pparaFmt)
{
    ptextFmt->InitByDefaultValues();
    pparaFmt->InitByDefaultValues();

    ResourceBindData fontData;
    bool lookForResource = true;

    // get font params and use them as initial text format params.
    if (GetTextFieldDef()->FontId.GetIdIndex())
    {
        // resolve font name, if possible
        fontData = pBinding->GetResourceData(GetTextFieldDef()->pFont);
    }
    else if (GetTextFieldDef()->FontClass.GetSize() > 0)
    {
        // If font class is used when we need to look through exports and imports
        // to resolve font name.
        Ptr<MovieDefImpl> md = GetResourceMovieDef();
        if (!GetMovieImpl()->FindExportedResource(md, &fontData, GetTextFieldDef()->FontClass))
        {
            // if font class not found as exported resource, try to use it as a font name;
            // this may happen when fontlib is in use.
            ptextFmt->SetFontName(GetTextFieldDef()->FontClass);
            lookForResource = false;
        }
    }
    if (lookForResource && (GetTextFieldDef()->FontId.GetIdIndex() || GetTextFieldDef()->FontClass.GetSize() > 0))
    {
        if (!fontData.pResource)
        {
            Ptr<Log> plog = GetLog();
            if (plog)
            {
                if (GetTextFieldDef()->FontId.GetIdIndex())
                    plog->LogError("Resource for font id = %d is not found in text field id = %d, def text = '%s'",
                        GetTextFieldDef()->FontId.GetIdIndex(), GetId().GetIdIndex(), GetTextFieldDef()->DefaultText.ToCStr());
                else
                    plog->LogError("Resource for font class = '%s' is not found in text field id = %d, def text = '%s'",
                        GetTextFieldDef()->FontClass.ToCStr(), GetId().GetIdIndex(), GetTextFieldDef()->DefaultText.ToCStr());
            }
        }
        else if (fontData.pResource->GetResourceType() != Resource::RT_Font)
        {
            Ptr<Log> plog = GetLog();
            if (plog)
            {
                plog->LogError("Font id = %d is referring to non-font resource in text field id = %d, def text = '%s'",
                    GetTextFieldDef()->FontId.GetIdIndex(), GetId().GetIdIndex(), GetTextFieldDef()->DefaultText.ToCStr());
            }
        }
        else
        {
            FontResource* pfontRes = (FontResource*)fontData.pResource.GetPtr();
            if (pfontRes)
            {
                Render::Font* pfont = pfontRes->GetFont();
                ptextFmt->SetFontName(pfont->GetName());

                // Don't set bold and italic as part of initial format, if HTML is used.
                // Also, don't use font handle, since HTML should to set its own font by name.
                if (!GetTextFieldDef()->IsHtml() ||
                    GetTextFieldDef()->FontClass.GetSize() > 0)
                {
                    ptextFmt->SetBold(pfont->IsBold());
                    ptextFmt->SetItalic(pfont->IsItalic());
                    if (!GetTextFieldDef()->DoesUseDeviceFont() && pfont->IsResolved() )
                    {
                        Ptr<FontHandle> pfontHandle =
                            *new FontHandle(NULL, pfont, 0, 0, fontData.pBinding->GetOwnerDefImpl());
                        ptextFmt->SetFontHandle(pfontHandle);
                    }
                }
            }
        }
    }
    ptextFmt->SetFontSizeInFixp(unsigned(GetTextFieldDef()->TextHeight));
    ptextFmt->SetColor(GetTextFieldDef()->ColorV);

    Render::Text::ParagraphFormat defaultParagraphFmt;
    switch (GetTextFieldDef()->Alignment)
    {
    case TextFieldDef::ALIGN_LEFT:
        pparaFmt->SetAlignment(Render::Text::ParagraphFormat::Align_Left);
        break;
    case TextFieldDef::ALIGN_RIGHT:
        pparaFmt->SetAlignment(Render::Text::ParagraphFormat::Align_Right);
        break;
    case TextFieldDef::ALIGN_CENTER:
        pparaFmt->SetAlignment(Render::Text::ParagraphFormat::Align_Center);
        break;
    case TextFieldDef::ALIGN_JUSTIFY:
        pparaFmt->SetAlignment(Render::Text::ParagraphFormat::Align_Justify);
        break;
    }
    if (GetTextFieldDef()->HasLayout())
    {
        pparaFmt->SetLeftMargin((unsigned)Render::TwipsToPixels(GetTextFieldDef()->LeftMargin));
        pparaFmt->SetRightMargin((unsigned)Render::TwipsToPixels(GetTextFieldDef()->RightMargin));
        pparaFmt->SetIndent((int)Render::TwipsToPixels(GetTextFieldDef()->Indent));
        pparaFmt->SetLeading((int)Render::TwipsToPixels(GetTextFieldDef()->Leading));
    }
}

}} // namespace Scaleform::GFx
}   // namespace f4m_142293d60
