// src/f4staging/f4blk_1422f0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422f8ed0
namespace f4m_1422f8ed0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextFieldDef.cpp, TextFieldDef::Read
// src: PC_PDB_2019 0x1422f8ed0

namespace Scaleform {

typedef unsigned char  UByte;
typedef unsigned short UInt16;
typedef short          SInt16;
typedef unsigned int   UInt32;
typedef size_t         UPInt;

class String
{
public:
    struct DataDesc
    {
        size_t Size;
        long   RefCount;
        char   Data[1];
    };
    const char* ToCStr() const
    {
        return ((DataDesc*)((UPInt)HeapTypeBits & ~(UPInt)3))->Data;
    }
    UPInt HeapTypeBits;
};

class StringLH : public String
{
};

namespace Render {

template<class T> class __declspec(align(16)) Rect {
public:
    T x1, y1, x2, y2;
};
typedef Rect<float> RectF;

class Color {
public:
    UInt32 Raw;
    Color() {}
    Color(const Color& c) { Raw = c.Raw; }
    Color& operator=(const Color& c) { Raw = c.Raw; return *this; }
};

inline float TwipsToPixels(float x) { return x * 0.05f; }

} // Render

namespace GFx {

enum TagType { Tag_DefineEditText = 37 };

class Resource {
public:
    void AddRef();
    void Release();
};

template<class T> class LogBase {
public:
    void LogParse(const char* pfmt, ...) const;
};

class Stream : public LogBase<Stream>
{
public:
    char     pad0[0x29];
    UByte    UnusedBits;                 // +0x29
    char     pad1[0x4c - 0x2a];
    unsigned Pos;                        // +0x4c
    unsigned DataSize;                   // +0x50
    char     pad2[8];
    UByte*   pBuffer;                    // +0x60

    void Align() { UnusedBits = 0; }
private:
    bool PopulateBuffer(int size);
    bool PopulateBuffer1();
public:
    bool EnsureBufferSize1()
    {
        Align();
        if (((int)DataSize - (int)Pos) < 1)
            return PopulateBuffer1();
        return true;
    }
    bool EnsureBufferSize(int size)
    {
        Align();
        if (((int)DataSize - (int)Pos) < size)
            return PopulateBuffer(size);
        return true;
    }
    UByte ReadU8()
    {
        EnsureBufferSize1();
        return pBuffer[Pos++];
    }
    UInt16 ReadU16()
    {
        EnsureBufferSize(sizeof(UInt16));
        UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos + 1] << 8));
        Pos += sizeof(UInt16);
        return val;
    }
    SInt16 ReadS16() { return (SInt16)ReadU16(); }
    unsigned ReadUInt(unsigned bitcount);
    bool ReadString(String* pstr);
    void ReadRect(Render::RectF* pr);
    void ReadRgba(Render::Color* pc);
};

class ResourceId {
    UInt32 Id;
public:
    explicit ResourceId(UInt32 v) { Id = v; }
    ResourceId(const ResourceId& s) { Id = s.Id; }
    ResourceId operator=(const ResourceId& s) { Id = s.Id; return *this; }
    unsigned GetIdIndex() const { return Id & 0xFFFFu; }
};

class ResourceHandle
{
public:
    enum HandleType { RH_Pointer, RH_Index };
protected:
    HandleType HType;
    union
    {
        unsigned  BindIndex;
        Resource* pResource;
    };
public:
    ResourceHandle()
    {
        HType = RH_Pointer;
        pResource = 0;
    }
    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }
    ~ResourceHandle()
    {
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
    }
    ResourceHandle& operator=(const ResourceHandle& src)
    {
        if ((src.HType == RH_Pointer) && src.pResource)
            src.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType = src.HType;
        pResource = src.pResource;
        return *this;
    }
};

class FontResource;

template<class C> class ResourcePtr : public ResourceHandle
{
public:
    ResourcePtr() : ResourceHandle() {}
    void SetFromHandle(const ResourceHandle& src)
    {
        *((ResourceHandle*)this) = src;
    }
};

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
    };
};

class LoadProcess
{
public:
    char     pad0[0x38];
    MovieDataDef::LoadTaskData* pLoadData;     // +0x38
    char     pad1[0x50 - 0x40];
    char     ProcessInfoStream[0x418 - 0x50];  // Stream at +0x50
    Stream*  pAltStream;                       // +0x418

    Stream* GetStream() { return !pAltStream ? reinterpret_cast<Stream*>(ProcessInfoStream) : pAltStream; }
    bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) { return pLoadData->GetResourceHandle(phandle, rid); }
};

class CharacterDef
{
public:
    virtual ~CharacterDef();
    char pad[0x18];
};

struct TextFieldDef : public CharacterDef
{
    ResourcePtr<FontResource> pFont;        // +0x20
    ResourceId              FontId;         // +0x30
    StringLH                FontClass;      // +0x38
    Render::RectF           TextRect;       // +0x40
    float                   TextHeight;     // +0x50
    Render::Color           ColorV;         // +0x54
    int                     MaxLength;      // +0x58
    float                   LeftMargin;
    float                   RightMargin;
    float                   Indent;
    float                   Leading;
    StringLH                DefaultText;    // +0x70
    StringLH                VariableName;   // +0x78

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
        Flags_HasLayout     = 0x200,
        Flags_AAReadability = 0x400,
        Flags_EmptyTextDef  = 0x800,
        Flags_WasStatic     = 0x1000
    };
    UInt16                  Flags;          // +0x80
    enum alignment
    {
        ALIGN_LEFT = 0,
        ALIGN_RIGHT,
        ALIGN_CENTER,
        ALIGN_JUSTIFY
    };
    alignment               Alignment;      // +0x84

    void SetWordWrap(bool v = true)     { (v) ? Flags |= Flags_WordWrap : Flags &= (~Flags_WordWrap); }
    bool IsWordWrap() const             { return (Flags & Flags_WordWrap) != 0; }
    void SetMultiline(bool v = true)    { (v) ? Flags |= Flags_Multiline : Flags &= (~Flags_Multiline); }
    bool IsMultiline() const            { return (Flags & Flags_Multiline) != 0; }
    void SetPassword(bool v = true)     { (v) ? Flags |= Flags_Password : Flags &= (~Flags_Password); }
    bool IsPassword() const             { return (Flags & Flags_Password) != 0; }
    void SetReadOnly(bool v = true)     { (v) ? Flags |= Flags_ReadOnly : Flags &= (~Flags_ReadOnly); }
    bool IsReadOnly() const             { return (Flags & Flags_ReadOnly) != 0; }
    void SetAutoSize(bool v = true)     { (v) ? Flags |= Flags_AutoSize : Flags &= (~Flags_AutoSize); }
    bool IsAutoSize() const             { return (Flags & Flags_AutoSize) != 0; }
    void SetSelectable(bool v = true)   { (v) ? Flags |= Flags_Selectable : Flags &= (~Flags_Selectable); }
    bool IsSelectable() const           { return (Flags & Flags_Selectable) != 0; }
    void SetBorder(bool v = true)       { (v) ? Flags |= Flags_Border : Flags &= (~Flags_Border); }
    bool IsBorder() const               { return (Flags & Flags_Border) != 0; }
    void SetHtml(bool v = true)         { (v) ? Flags |= Flags_Html : Flags &= (~Flags_Html); }
    bool IsHtml() const                 { return (Flags & Flags_Html) != 0; }
    void SetUseDeviceFont(bool v = true){ (v) ? Flags |= Flags_UseDeviceFont : Flags &= (~Flags_UseDeviceFont); }
    bool DoesUseDeviceFont() const      { return (Flags & Flags_UseDeviceFont) != 0; }
    void SetHasLayout(bool v = true)    { (v) ? Flags |= Flags_HasLayout : Flags &= (~Flags_HasLayout); }
    void SetWasStatic(bool v = true)    { (v) ? Flags |= Flags_WasStatic : Flags &= (~Flags_WasStatic); }

    void Read(LoadProcess* p, TagType tagType);
};

void TextFieldDef::Read(LoadProcess* p, TagType tagType)
{
    Stream* in = p->GetStream();

    in->ReadRect(&TextRect);

    in->LogParse("  TextRect = { l: %f, t: %f, r: %f, b: %f }\n",
        (float)TextRect.x1, (float)TextRect.y1, (float)TextRect.x2, (float)TextRect.y2);

    in->Align();
    bool    hasText = in->ReadUInt(1) ? true : false;
    SetWordWrap(in->ReadUInt(1) != 0);
    SetMultiline(in->ReadUInt(1) != 0);
    SetPassword(in->ReadUInt(1) != 0);
    SetReadOnly(in->ReadUInt(1) != 0);

    in->LogParse("  WordWrap = %d, Multiline = %d, Password = %d, ReadOnly = %d\n",
        (int)IsWordWrap(), (int)IsMultiline(), (int)IsPassword(), (int)IsReadOnly());

    bool    hasColor = in->ReadUInt(1) ? true : false;
    bool    hasMaxLength = in->ReadUInt(1) ? true : false;
    bool    hasFont = in->ReadUInt(1) ? true : false;
    bool    hasFontClass = in->ReadUInt(1) ? true : false;

    SetAutoSize(in->ReadUInt(1) != 0);
    bool    hasLayout = in->ReadUInt(1) ? true : false;
    SetSelectable(in->ReadUInt(1) == 0);
    SetBorder(in->ReadUInt(1) != 0);
    SetWasStatic(in->ReadUInt(1) != 0);

    SetHtml(in->ReadUInt(1) != 0);
    SetUseDeviceFont(in->ReadUInt(1) == 0);

    in->LogParse("  AutoSize = %d, Selectable = %d, Border = %d, Html = %d, UseDeviceFont = %d\n",
        (int)IsAutoSize(), (int)IsSelectable(), (int)IsBorder(), (int)IsHtml(), (int)DoesUseDeviceFont());

    if (hasFont)
    {
        FontId = ResourceId(in->ReadU16());
        in->LogParse("  HasFont: font id = %d\n", FontId.GetIdIndex());

        ResourceHandle hres;
        p->GetResourceHandle(&hres, FontId);
        pFont.SetFromHandle(hres);
    }
    else if (hasFontClass)
    {
        in->ReadString(&FontClass);
        in->LogParse("  HasFontClass: font class = %s\n", FontClass.ToCStr());
    }
    if (hasFont || hasFontClass)
    {
        TextHeight = (float) in->ReadU16();
        in->LogParse("  FontHeight = %f\n", Render::TwipsToPixels(TextHeight));
    }

    if (hasColor)
    {
        in->ReadRgba(&ColorV);
        in->LogParse("  HasColor\n");
    }

    if (hasMaxLength)
    {
        MaxLength = in->ReadU16();
        in->LogParse("  HasMaxLength: len = %d\n", MaxLength);
    }

    if (hasLayout)
    {
        SetHasLayout();
        Alignment = (alignment) in->ReadU8();
        LeftMargin = (float) in->ReadU16();
        RightMargin = (float) in->ReadU16();
        Indent = (float) in->ReadS16();
        Leading = (float) in->ReadS16();
        in->LogParse("  HasLayout: alignment = %d, leftmarg = %f, rightmarg = %f, indent = %f, leading = %f\n",
            (int)Alignment, LeftMargin, RightMargin, Indent, Leading);
    }

    in->ReadString(&VariableName);
    if (hasText)
        in->ReadString(&DefaultText);

    in->LogParse("EditTextChar, varname = %s, text = %s\n",
        VariableName.ToCStr(), DefaultText.ToCStr());
}

}}
}   // namespace f4m_1422f8ed0
