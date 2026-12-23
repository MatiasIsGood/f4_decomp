// src/f4staging/f4blk_142280000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14228a170
namespace f4m_14228a170 {
struct CountSource_14228a170
{
    uint32_t flags00;
    uint8_t unk04[0x1d - 0x04];
    uint8_t count1d;
    uint8_t unk1e[0x28 - 0x1e];
    int16_t count28;
};

int FUN_14228a170(CountSource_14228a170* source)
{
    if ((uint8_t)(source->flags00 >> 31) & 1)
    {
        int8_t count = (int8_t)source->count1d;
        if (count > 0)
            return count;
    }
    else
    {
        int16_t count = source->count28;
        if (count > 0)
            return count;
    }
    return 0;
}
}   // namespace f4m_14228a170

// @f4 0x14228a1a0
namespace f4m_14228a1a0 {
struct Object_14228a1a0
{
    uint8_t unk00[0x24];
    int16_t count;   
};

int FUN_14228a1a0(Object_14228a1a0* object)
{
    int16_t value = object->count;
    if (value > 0)
        return value;
    return 0;
}
}   // namespace f4m_14228a1a0

// @f4 0x14228a1b0
namespace f4m_14228a1b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace Render { namespace Text {

struct LineBuffer
{
    struct LineData8
    {
        uint32_t ParagraphId;
        uint32_t TextPosAndLength;
        int32_t OffsetX;
        int32_t OffsetY;
        uint16_t Width;
        uint16_t Height;
        uint16_t ParagraphModId;
        uint16_t BaseLineOffset;
        uint8_t GlyphsCount;
        int8_t Leading;
    };
};

} } }

int FUN_14228a1b0(const Scaleform::Render::Text::LineBuffer::LineData8* object)
{
    int8_t leading = object->Leading;
    if (leading > 0)
        return leading;
    return 0;
}
}   // namespace f4m_14228a1b0

// @f4 0x14228a1c0
namespace f4m_14228a1c0 {
struct Value_14228a1c0
{
    uint32_t flags;      
    uint32_t value04;    
    uint8_t unk08[0x1c - 0x08];
    uint8_t byte1c;      
};

uint32_t FUN_14228a1c0(const Value_14228a1c0* value)
{
    uint32_t flags = value->flags;
    if ((uint8_t)(flags >> 31) & 1)
        return value->byte1c;
    return value->value04;
}
}   // namespace f4m_14228a1c0

// @f4 0x14228a1e0
namespace f4m_14228a1e0 {
// FUN_14228a1e0: reads a 32-bit value at the object's first field and
// returns it.
int FUN_14228a1e0(int* self)
{
    return *self;
}
}   // namespace f4m_14228a1e0

// @f4 0x14228a1f0
namespace f4m_14228a1f0 {
struct Record_14228a1f0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned char value;
};
unsigned char FUN_14228a1f0(const Record_14228a1f0* record)
{
    return record->value;
}
}   // namespace f4m_14228a1f0

// @f4 0x14228a200
namespace f4m_14228a200 {
// The shift of the flag word at offset 0 is computed into a local; the flag
// read is observable, so the sequence is never dropped.
struct FUN_14228a200_Holder {
    volatile unsigned int flag;
    int unk04;
    int unk08;
    int result;
};

int FUN_14228a200(FUN_14228a200_Holder* self) {
    unsigned int v = self->flag >> 31;
    return (v & 1) ? self->result : self->result;
}
}   // namespace f4m_14228a200

// @f4 0x14228a210
namespace f4m_14228a210 {
// src: PC_PDB_2019 0x14228a210
namespace Scaleform {
namespace Render {
namespace Text {
namespace LineBuffer {
class LineData32 {
public:
    int GetOffsetX() const;
};
}
}
}
}

int Scaleform::Render::Text::LineBuffer::LineData32::GetOffsetX() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x8);
}
}   // namespace f4m_14228a210

// @f4 0x14228a220
namespace f4m_14228a220 {
struct Record_14228a220
{
    unsigned __int64 unk00;
    int value;
};
int FUN_14228a220(const Record_14228a220* record)
{
    return record->value;
}
}   // namespace f4m_14228a220

// @f4 0x14228a230
namespace f4m_14228a230 {
struct Flags_14228a230
{
    uint32_t flags;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
    uint32_t value;   
};

uint32_t FUN_14228a230(Flags_14228a230* obj)
{
    uint32_t shifted = obj->flags >> 31;
    if ((uint8_t)shifted & 1)
        return obj->value;
    return obj->value;
}
}   // namespace f4m_14228a230

// @f4 0x14228a240
namespace f4m_14228a240 {
// src: PC_PDB_2019 0x14228a240
namespace Scaleform {
namespace Render {
namespace Text {
namespace LineBuffer {
class LineData8 {
public:
    int GetOffsetY() const;
};
}
}
}
}

int Scaleform::Render::Text::LineBuffer::LineData8::GetOffsetY() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0xc);
}
}   // namespace f4m_14228a240

// @f4 0x14228a250
namespace f4m_14228a250 {
struct Record_14228a250
{
    unsigned __int64 unk00;
    unsigned int unk08;
    int value;
};
int FUN_14228a250(const Record_14228a250* record)
{
    return record->value;
}
}   // namespace f4m_14228a250

// @f4 0x14228a260
namespace f4m_14228a260 {
struct Object;

struct Object
{
    uint8_t pad0[0x144];
    float m144; // +0x144
};


float FUN_14228a260(Object* apArg1)
{
    return apArg1->m144;
}
}   // namespace f4m_14228a260

// @f4 0x14228a270
namespace f4m_14228a270 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
namespace Text {

class Paragraph;

class StyledText
{
public:
    uint8_t unknown000[0x18];
    Paragraph* const* paragraphs;
    uint32_t paragraphCount;
};

}
}
}

const Scaleform::Render::Text::Paragraph* FUN_14228a270(const Scaleform::Render::Text::StyledText* object, uint32_t paragraphIndex)
{
    if (paragraphIndex < object->paragraphCount) {
        return object->paragraphs[paragraphIndex];
    }
    return 0;
}
}   // namespace f4m_14228a270

// @f4 0x14228a290
namespace f4m_14228a290 {
struct Value_14228a290
{
    uint32_t flags;      
    uint32_t value04;    
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t value1c;    
};

uint32_t FUN_14228a290(const Value_14228a290* obj)
{
    if ((uint8_t)(obj->flags >> 31) & 1)
        return obj->value04;
    return obj->value1c;
}
}   // namespace f4m_14228a290

// @f4 0x14228a2b0
namespace f4m_14228a2b0 {
// src: PC_PDB_2019 0x14228a2b0
namespace Scaleform {
namespace Render {
namespace Text {
namespace LineBuffer {
class LineData32 {
public:
    unsigned int GetParagraphId() const;
};
}
}
}
}

unsigned int Scaleform::Render::Text::LineBuffer::LineData32::GetParagraphId() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x18);
}
}   // namespace f4m_14228a2b0

// @f4 0x14228a2c0
namespace f4m_14228a2c0 {
// FUN_14228a2c0: reads a 32-bit value at the object's first field and
// returns it.
int FUN_14228a2c0(int* self)
{
    return *self;
}
}   // namespace f4m_14228a2c0

// @f4 0x14228a2d0
namespace f4m_14228a2d0 {
struct LookupResult_1422896b0;
struct Object_142289840;

struct Container_14228a2d0 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x133];
    uint8_t flags;              
};

struct Object_14228a2d0 {
    void** items;               
    int32_t count;              
};

struct Handle_14228a2d0 {
    Object_14228a2d0* array;     
    int64_t index;              
};
void FUN_1422861a0(Object_142289840*);
void FUN_14227ca50(void*,LookupResult_1422896b0*,void*,int64_t*);
int64_t FUN_14227c8a0(void* item);

int64_t FUN_14228a2d0(Container_14228a2d0* container, void* arg)
{
    if ((container->flags & 3) != 0)
    {
        FUN_1422861a0((Object_142289840*)container);
        container->flags &= 0xfc;
    }

    Handle_14228a2d0 handle;
    void* out = 0;
    FUN_14227ca50(container->unk10, (LookupResult_1422896b0*)&handle, arg, (int64_t*)&out);

    Object_14228a2d0* array = handle.array;
    if (array != 0)
    {
        int64_t index = handle.index;
        if (index >= 0 && index < array->count)
        {
            void* item = array->items[index];
            return FUN_14227c8a0(item);
        }
    }
    return -1;
}
}   // namespace f4m_14228a2d0

// @f4 0x14228a460
namespace f4m_14228a460 {
namespace Scaleform {
namespace Render {
class Color {
    unsigned char Blue, Green, Red, Alpha;

public:
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
    {
        Red = red;
        Green = green;
        Blue = blue;
        Alpha = alpha;
    }

    unsigned long ToColor32() const { return *reinterpret_cast<const unsigned long*>(this); }
};

namespace Text {
struct HighlightInfo {
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned Flags;

    enum { BackgroundColorFlag = 0x08 };

    Color GetBackgroundColor() const
    {
        return Flags & BackgroundColorFlag ? BackgroundColor : Color(0, 0, 0, 0);
    }
};

struct HighlightDesc {
    size_t StartPos;
    size_t Length;
    ptrdiff_t Offset;
    size_t AdjStartPos;
    size_t GlyphNum;
    unsigned Id;
    HighlightInfo Info;
};

class DocView {
protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;

public:
    unsigned long GetSelectionBackgroundColor() const;
};

// src: PC_PDB_2019 0x14228a460
unsigned long DocView::GetSelectionBackgroundColor() const
{
    const HighlightDesc* selection = GetSelectionHighlighterDesc();
    return selection ? selection->Info.GetBackgroundColor().ToColor32() : 0xFF000000UL;
}
}
}
}
}   // namespace f4m_14228a460

// @f4 0x14228a4b0
namespace f4m_14228a4b0 {
struct HighlightDesc {
};

struct HighlightDescLoc : HighlightDesc {
};

struct DocView_28a4b0 {
    uint8_t pad0[0x28];
    HighlightDescLoc* pHighlight;
    uint8_t pad1[0x11b];
    uint8_t RTFlags;

    HighlightDesc* GetSelectionHighlighterDesc();
};

struct Manager {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual HighlightDescLoc* create(DocView_28a4b0* object, uint32_t type, uint32_t* out);
};

extern Manager* DAT_146577eb0;

extern "C" void FUN_1423e76e0(HighlightDescLoc* object);
extern "C" HighlightDesc* FUN_14228a540(DocView_28a4b0* object);

// src: PC_PDB_2019 0x14228a4b0
HighlightDesc* DocView_28a4b0::GetSelectionHighlighterDesc()
{
    if (RTFlags & 0x40) {
        return nullptr;
    }

    if (!pHighlight) {
        uint32_t local = 0x4a;
        HighlightDescLoc* created = DAT_146577eb0->create(this, 0x48, &local);
        if (created) {
            FUN_1423e76e0(created);
            *(float*)((uint8_t*)created + 0x38) = -1.0f;
            *(uint16_t*)((uint8_t*)created + 0x40) = 0;
            *(float*)((uint8_t*)created + 0x3c) = -1.0f;
        } else {
            created = nullptr;
        }
        pHighlight = created;
    }

    return FUN_14228a540(this);
}
}   // namespace f4m_14228a4b0

// @f4 0x14228a540
namespace f4m_14228a540 {
namespace Scaleform {
namespace Render {
namespace Text {

struct HighlightInfo
{
    unsigned int BackColor;
    unsigned int Color;
    unsigned int Style;
    unsigned char Type;
};

struct HighlightDesc
{
    uint64_t StartPos;
    uint64_t Length;
    int64_t Offset;
    uint64_t AdjStartPos;
    uint64_t GlyphNum;
    unsigned int Id;
    HighlightInfo Info;
};

class Highlighter
{
public:
    HighlightDesc* GetHighlighterPtr(unsigned int id);
    HighlightDesc* CreateHighlighter(const HighlightDesc& desc);
};

class DocView
{
    char basePart[16];
    void* pDocument;
    void* pFontManager;
    void* pDocumentListener;
    Highlighter* pHighlight;
    char middlePart[283];
    unsigned char RTFlags;

protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;
};

// src: PC_PDB_2019 0x14228a540
HighlightDesc* DocView::GetSelectionHighlighterDesc() const
{
    if (!pHighlight || (RTFlags & 0x40))
        return 0;

    HighlightDesc* desc = pHighlight->GetHighlighterPtr(0x7fffffffu);
    if (desc)
        return desc;

    HighlightDesc newDesc;
    newDesc.Offset = -1;
    newDesc.AdjStartPos = 0;
    newDesc.GlyphNum = 0;
    newDesc.Info.Style = 0;
    newDesc.StartPos = 0;
    newDesc.Length = 0;
    newDesc.Id = 0x7fffffffu;
    newDesc.Info.BackColor = 0xff000000u;
    newDesc.Info.Color = 0xffffffffu;
    newDesc.Info.Type = 0x18;
    return pHighlight->CreateHighlighter(newDesc);
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14228a540

// @f4 0x14228a5c0
namespace f4m_14228a5c0 {
namespace Scaleform {
namespace Render {
class Color {
    unsigned char Blue, Green, Red, Alpha;

public:
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
    {
        Red = red;
        Green = green;
        Blue = blue;
        Alpha = alpha;
    }

    unsigned long ToColor32() const { return *reinterpret_cast<const unsigned long*>(this); }
};

namespace Text {
struct HighlightInfo {
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned Flags;

    enum { BackgroundColorFlag = 0x08 };

    Color GetBackgroundColor() const
    {
        return Flags & BackgroundColorFlag ? BackgroundColor : Color(0, 0, 0, 0);
    }
};

struct HighlightDesc {
    size_t StartPos;
    size_t Length;
    ptrdiff_t Offset;
    size_t AdjStartPos;
    size_t GlyphNum;
    unsigned Id;
    HighlightInfo Info;
};

class DocView {
protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;

public:
    unsigned long GetSelectionTextColor() const;
};

// src: PC_PDB_2019 0x14228a5c0
unsigned long DocView::GetSelectionTextColor() const
{
    const HighlightDesc* selection = GetSelectionHighlighterDesc();
    return selection ? selection->Info.GetBackgroundColor().ToColor32() : 0xFFFFFFFFUL;
}
}
}
}
}   // namespace f4m_14228a5c0

// @f4 0x14228a650
namespace f4m_14228a650 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_14227cca0(void*, void*);

void* FUN_14228a650(Object* apArg1, void* apArg2)
{
    FUN_14227cca0(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace f4m_14228a650

// @f4 0x14228a670
namespace f4m_14228a670 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_14227cce0(void*);

void FUN_14228a670(Object* apArg1)
{
    FUN_14227cce0(apArg1->m10);
}
}   // namespace f4m_14228a670

// @f4 0x14228a680
namespace f4m_14228a680 {
struct UnkObject_14228a680 {
    uint8_t unk00[0x149];
    uint8_t unk149;
};

uint32_t FUN_14228a680(const UnkObject_14228a680* obj)
{
    return (obj->unk149 >> 4) & 3;
}
}   // namespace f4m_14228a680

// @f4 0x14228a690
namespace f4m_14228a690 {
namespace Scaleform {
namespace Render {
class Color {
    unsigned char Blue, Green, Red, Alpha;

public:
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
    {
        Red = red;
        Green = green;
        Blue = blue;
        Alpha = alpha;
    }
};

namespace Text {
struct HighlightInfo {
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned Flags;

    enum { TextColorFlag = 0x10 };

    Color GetTextColor() const;
};

// src: PC_PDB_2019 0x14228a690
Color HighlightInfo::GetTextColor() const
{
    return Flags & TextColorFlag ? TextColor : Color(0, 0, 0, 0);
}
}
}
}
}   // namespace f4m_14228a690

// @f4 0x14228a6d0
namespace f4m_14228a6d0 {
extern void FUN_1422861a0(void);

float FUN_14228a6d0(int64_t argument1)
{
  float value1;

  if ((*(uint8_t *)(argument1 + 0x14b) & 3) != 0) {
    FUN_1422861a0();
    *(uint8_t *)(argument1 + 0x14b) = *(uint8_t *)(argument1 + 0x14b) & 0xfc;
  }
  value1 = 0.0;
  if (*(uint32_t *)(argument1 + 0xc4) != 0) {
    value1 = (float)*(uint32_t *)(argument1 + 0xc4);
  }
  return value1;
}
}   // namespace f4m_14228a6d0

// @f4 0x14228a7b0
namespace f4m_14228a7b0 {
extern void FUN_1422861a0(void);

float FUN_14228a7b0(int64_t argument1)
{
  float value1;

  if ((*(uint8_t *)(argument1 + 0x14b) & 3) != 0) {
    FUN_1422861a0();
    *(uint8_t *)(argument1 + 0x14b) = *(uint8_t *)(argument1 + 0x14b) & 0xfc;
  }
  value1 = 0.0;
  if (*(uint32_t *)(argument1 + 0xc0) != 0) {
    value1 = (float)*(uint32_t *)(argument1 + 0xc0);
  }
  return value1;
}
}   // namespace f4m_14228a7b0

// @f4 0x14228a800
namespace f4m_14228a800 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace Render
{
namespace Text
{
struct DocView
{
    uint8_t unknown000[0x70];
    uint32_t unknown070;
    uint8_t unknown074[0xd7];
    uint8_t unknown14b;

    void Format();
    unsigned int FUN_14228a800();
};
}
}
}

unsigned int Scaleform::Render::Text::DocView::FUN_14228a800()
{
    if (this->unknown14b & 3)
    {
        this->Format();
        this->unknown14b &= 0xfc;
    }
    return this->unknown070;
}
}   // namespace f4m_14228a800

// @f4 0x14228a840
namespace f4m_14228a840 {
struct Object_142289840;

struct Obj_14228a840 {
    uint8_t unk00[0xb0];
    uint8_t data;              
    uint8_t unk_b1[0x14b - 0xb1];
    uint8_t flags;             
};
void FUN_1422861a0(Object_142289840*);

uint8_t* FUN_14228a840(Obj_14228a840* obj)
{
    if (obj->flags & 3) {
        FUN_1422861a0((Object_142289840*)obj);
        obj->flags &= 0xfc;
    }
    return &obj->data;
}
}   // namespace f4m_14228a840
