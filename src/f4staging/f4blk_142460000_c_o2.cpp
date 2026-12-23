// src/f4staging/f4blk_142460000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include <string.h>

// @f4 0x14246c1c0
namespace f4m_14246c1c0 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_14246c1c0()
{
    return 0x1;
}
}   // namespace f4m_14246c1c0

// @f4 0x14246c1d0
namespace f4m_14246c1d0 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_14246c1d0()
{
    return 0x1;
}
}   // namespace f4m_14246c1d0

// @f4 0x14246c1e0
namespace f4m_14246c1e0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp, TextMeshProvider::GetFillData
// src: PC_PDB_2019 0x14246c1e0

namespace Scaleform { namespace Render {

typedef unsigned char UByte;
typedef unsigned int  UInt32;
typedef unsigned short UInt16;
typedef size_t UPInt;

enum FillType { Fill_None, Fill_Mask, Fill_SolidColor, Fill_VColor, Fill_Image, Fill_Gradient, Fill_VColor_TestKey };

enum PrimitiveFillType
{
    PrimFill_None, PrimFill_Mask, PrimFill_SolidColor, PrimFill_VColor, PrimFill_VColor_EAlpha,
    PrimFill_Texture, PrimFill_Texture_EAlpha, PrimFill_Texture_VColor, PrimFill_Texture_VColor_EAlpha,
    PrimFill_2Texture, PrimFill_2Texture_EAlpha, PrimFill_UVTexture, PrimFill_UVTextureAlpha_VColor,
    PrimFill_UVTextureDFAlpha_VColor, PrimFill_Type_Count
};

enum WrapMode { Wrap_Repeat = 0, Wrap_Clamp = 1, Wrap_Mask = 1 };
enum SampleMode { Sample_Point = 0, Sample_Linear = 2, Sample_Mask = 2 };

enum ImageFormat { Image_None = 0, Image_A8 = 9 };

enum TextLayerType
{
    TextLayer_Background, TextLayer_Selection, TextLayer_Shadow, TextLayer_ShadowText,
    TextLayer_RasterText, TextLayer_PackedText, TextLayer_PackedDFAText, TextLayer_Images,
    TextLayer_Shapes, TextLayer_Underline, TextLayer_Cursor, TextLayer_Mask,
    TextLayer_Shapes_Masked, TextLayer_Underline_Masked
};

enum { Mesh_Mask = 2 };

struct ImageFillMode
{
    UByte Fill;
    ImageFillMode() : Fill(Wrap_Repeat | Sample_Point) { }
    ImageFillMode(WrapMode wrap, SampleMode sample) : Fill((UByte)(wrap | sample)) { }
    ImageFillMode(const ImageFillMode& s) : Fill(s.Fill) { }
    void operator = (const ImageFillMode& s) { Fill = s.Fill; }
};

struct VertexFormat;
class GradientData;

class Image
{
public:
    virtual ~Image();
    virtual void Placeholder1();
    virtual void Placeholder2();
    virtual void Placeholder3();
    virtual ImageFormat GetFormat() const;
};

class FillData
{
public:
    FillData(FillType type);
    FillData(Image* p, ImageFillMode fm);

    void operator = (const FillData& s)
    {
        Type = s.Type;
        Color = s.Color;
        pGradient = s.pGradient;
        pImage = s.pImage;
        PrimFill = s.PrimFill;
        FillMode = s.FillMode;
        pVFormat = s.pVFormat;
    }

    FillType            Type;
    union
    {
        UInt32          Color;
        GradientData*   pGradient;
        Image*          pImage;
    };
    PrimitiveFillType   PrimFill;
    ImageFillMode       FillMode;
    const VertexFormat* pVFormat;
};

extern const VertexFormat DAT_143872f80;
extern const VertexFormat DAT_1438a2ee0;
extern const VertexFormat DAT_1438a3020;

struct PackedGlyph { char pad[16]; Image* pImage; };

struct TextMeshEntry
{
    UInt16 LayerType;
    UInt16 TextureId;
    UInt32 mColor;
    void*  pFill;
    union
    {
        struct { float Coord[4]; PackedGlyph* pGlyph; } PackedData;
        struct { float Coord[4]; Image* pImage; } ImageData;
    } EntryData;
};

struct TextMeshLayer
{
    TextLayerType Type;
    unsigned      Start;
    char          pad[56];
};

class GlyphCache
{
public:
    Image* GetImage(unsigned id);
};

class TextMeshProvider
{
public:
    virtual void GetFillData(FillData* data, unsigned layer, unsigned fillIndex, unsigned meshGenFlags);

    char          pad0[16];
    GlyphCache*   pCache;
    unsigned      Flags;
    char          pad1[36];
    TextMeshEntry* Entries;
    char          pad2[24];
    TextMeshLayer* Layers;
};

void TextMeshProvider::GetFillData(FillData* data, unsigned layer, unsigned fillIndex, unsigned meshGenFlags)
{
    if (meshGenFlags & Mesh_Mask)
    {
        *data = FillData(Fill_Mask);
        return;
    }

    switch (Layers[layer].Type)
    {
    case TextLayer_Background:
    case TextLayer_Selection:
    case TextLayer_Shapes:
    case TextLayer_Underline:
    case TextLayer_Cursor:
    case TextLayer_Shapes_Masked:
    case TextLayer_Underline_Masked:
        {
            *data = FillData(Fill_VColor);
            data->PrimFill = PrimFill_VColor;
            data->pVFormat = &DAT_143872f80;
            break;
        }

    case TextLayer_Shadow:
    case TextLayer_ShadowText:
    case TextLayer_RasterText:
        {
            Image* img = pCache->GetImage(Entries[Layers[layer].Start].TextureId);
            *data = FillData(img, ImageFillMode(Wrap_Clamp, Sample_Linear));
            data->PrimFill = PrimFill_UVTextureAlpha_VColor;
            data->pVFormat = &DAT_1438a2ee0;
            break;
        }

    case TextLayer_PackedText:
        {
            Image* img = Entries[Layers[layer].Start].EntryData.PackedData.pGlyph->pImage;
            *data = FillData(img, ImageFillMode(Wrap_Clamp, Sample_Linear));
            if (img->GetFormat() == Image_A8)
            {
                data->PrimFill = PrimFill_UVTextureAlpha_VColor;
                data->pVFormat = &DAT_1438a2ee0;
            }
            else
            {
                data->PrimFill = PrimFill_UVTexture;
                data->pVFormat = &DAT_1438a3020;
            }
            break;
        }

    case TextLayer_PackedDFAText:
        {
            Image* img = Entries[Layers[layer].Start].EntryData.PackedData.pGlyph->pImage;
            *data = FillData(img, ImageFillMode(Wrap_Clamp, Sample_Linear));
            data->PrimFill = PrimFill_UVTextureDFAlpha_VColor;
            data->pVFormat = &DAT_1438a2ee0;
            break;
        }

    case TextLayer_Images:
        {
            unsigned idx = Layers[layer].Start;
            Image* img = Entries[idx].EntryData.ImageData.pImage;
            *data = FillData(img, ImageFillMode(Wrap_Clamp, Sample_Linear));
            data->PrimFill = PrimFill_UVTexture;
            data->pVFormat = &DAT_1438a3020;
            break;
        }

    case TextLayer_Mask:
        {
            *data = FillData(Fill_Mask);
            break;
        }
    }
}

}}
}   // namespace f4m_14246c1e0

// @f4 0x14246c4d0
namespace f4m_14246c4d0 {
struct GFxValue {
    uint32_t type;
    uint32_t unk04;
    union {
        uint32_t intValue;
        double numberValue;
        void* objectValue;
    } data;
    uint32_t flags;
    bool managed;
    uint8_t unk15[3];
    const void* interface;
};

extern const uint8_t DAT_143872f80[];
GFxValue* FUN_14232a550(GFxValue* value, uint32_t kind);

void FUN_14246c4d0(void* unused, GFxValue* out) {
    GFxValue temp;
    GFxValue* source = FUN_14232a550(&temp, 3);
    out->type = source->type;
    out->data.intValue = source->data.intValue;
    out->data.numberValue = source->data.numberValue;
    out->data.objectValue = source->data.objectValue;
    out->flags = source->flags;
    out->managed = source->managed;
    out->flags = 3;
    out->interface = DAT_143872f80;
}
}   // namespace f4m_14246c4d0

// @f4 0x14246c530
namespace f4m_14246c530 {
struct Arg2;

#pragma pack(push, 1)
struct Arg2
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)



void FUN_14246c530(void*, void*, Arg2* apArg2)
{
	apArg2->u0 = 0x3f800000;
	apArg2->u14 = 0x3f800000;
	apArg2->u8 = 0;
	apArg2->u10 = 0;
	apArg2->u1c = 0;
}
}   // namespace f4m_14246c530

// @f4 0x14246c550
namespace f4m_14246c550 {
// src: reasoned (two rows of four floats)
struct Rows2x4_14246c550
{
    float m[8];
};

// Writes the identity rows (1,0,0,0) and (0,1,0,0); the first two arguments are unused.
void FUN_14246c550(void* unused1, void* unused2, Rows2x4_14246c550* out)
{
    out->m[0] = 1.0f;
    out->m[1] = 0.0f;
    out->m[2] = 0.0f;
    out->m[3] = 0.0f;
    out->m[4] = 0.0f;
    out->m[5] = 1.0f;
    out->m[6] = 0.0f;
    out->m[7] = 0.0f;
}
}   // namespace f4m_14246c550

// @f4 0x14246c570
namespace f4m_14246c570 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* FUN_14246c570(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_14246c570

// @f4 0x14246c580
namespace f4m_14246c580 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword50To0And54To4And58To8And5CToC_14246c580(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[20];
    dest[1] = src[21];
    dest[2] = src[22];
    dest[3] = src[23];
    return dest;
}
}   // namespace f4m_14246c580

// @f4 0x14246c700
namespace f4m_14246c700 {
// Object whose 32-bit field at +0x70 is read by the getter.
struct FieldHolder {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint32_t unk70;

    uint32_t FUN_14246c700() const;
};

// Returns the 32-bit value stored at +0x70.
uint32_t FieldHolder::FUN_14246c700() const
{
    return unk70;
}
}   // namespace f4m_14246c700

// @f4 0x14246c710
namespace f4m_14246c710 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_14246c710()
{
    return 0x1;
}
}   // namespace f4m_14246c710

// @f4 0x14246c720
namespace f4m_14246c720 {
extern unsigned char DAT_143873020[];

uint64_t FUN_14246c720(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe8);
    *reinterpret_cast<uint64_t*>(arg2) = value1;
    if (value1 == reinterpret_cast<uintptr_t>(DAT_143873020)) {
        return arg2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint32_t*>(value3 + 0x8) = (*reinterpret_cast<const uint32_t*>(value3 + 0x8) + 1);
    return arg2;
}
}   // namespace f4m_14246c720

// @f4 0x14246c740
namespace f4m_14246c740 {
struct Obj {
    char m_pad_0x0[0x10ac];
    int m_value;
};

int FUN_14246c740(Obj* self) { return self->m_value; }
}   // namespace f4m_14246c740

// @f4 0x14246c750
namespace f4m_14246c750 {
struct Obj {
    char m_pad[0x3c];
    float m_value;
};

float FUN_14246c750(Obj* self) { return self->m_value; }
}   // namespace f4m_14246c750

// @f4 0x14246c760
namespace f4m_14246c760 {
// 4x4 float matrix stored by rows.
struct Matrix14246c760 {
    float m[4][4];
};

// Largest scale of the matrix's x/y axes: the longer of its first two columns,
// measured over the first two rows.
// src: reasoned (FUN_ placeholder until the owning class is known)
float FUN_14246c760(const Matrix14246c760* matrix)
{
    float scaleX = matrix->m[0][0] * matrix->m[0][0] + matrix->m[1][0] * matrix->m[1][0];
    float scaleY = matrix->m[0][1] * matrix->m[0][1] + matrix->m[1][1] * matrix->m[1][1];
    return sqrtf(scaleX > scaleY ? scaleX : scaleY);
}
}   // namespace f4m_14246c760

// @f4 0x14246c7a0
namespace f4m_14246c7a0 {
struct Record_14246c7a0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int FUN_14246c7a0(const Record_14246c7a0* record)
{
    return record->unk14;
}
}   // namespace f4m_14246c7a0

// @f4 0x14246c7b0
namespace f4m_14246c7b0 {
struct Element_14246c7b0 {
    int kind;                       
    uint64_t unk08;                 
    void* object;                   
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
};

struct Container_14246c7b0 {
    virtual void unk00_14246c7b0();
    virtual void unk08_14246c7b0();
    virtual void unk10_14246c7b0();
    virtual void unk18_14246c7b0();
    virtual void unk20_14246c7b0();
    virtual void unk28_14246c7b0();
    virtual void unk30_14246c7b0();
    virtual void unk38_14246c7b0();
    virtual void unk40_14246c7b0();
    virtual uint32_t count_14246c7b0();

    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t unk50;                 
    uint64_t unk58;                 
    uint64_t unk60;                 
    Element_14246c7b0* elements;    
    uint64_t unk70;                 
    uint64_t unk78;                 
    uint64_t unk80;                 
    uint64_t flag;                  
};

int FUN_14232d1b0(void* object);

int FUN_14246c7b0(Container_14246c7b0* container)
{
    int result = 0;
    if (container->flag != 0)
        return 5;

    for (uint64_t i = 0; i < container->count_14246c7b0(); ++i)
    {
        Element_14246c7b0* element = &container->elements[(uint32_t)i];
        if (element->kind > 4)
            break;
        if (element->kind >= 2 && element->object != 0)
        {
            int value = FUN_14232d1b0(element->object);
            if (value > result)
                result = value;
        }
    }
    return result;
}
}   // namespace f4m_14246c7b0

// @f4 0x14246c910
namespace f4m_14246c910 {
// Always false (a trivial override).
bool FUN_14246c910()
{
    return false;
}
}   // namespace f4m_14246c910

// @f4 0x14246c920
namespace f4m_14246c920 {
// An object with packed flags at +0xc.  src: reasoned name
struct Flags {
    char unknown000[0xc];
    uint16_t bits;

    uint32_t FUN_14246c920() const;
};

// The 1-bit field at bit 8.
uint32_t Flags::FUN_14246c920() const
{
    return (bits >> 8) & 1;
}
}   // namespace f4m_14246c920

// @f4 0x14246c930
namespace f4m_14246c930 {
// An object with packed flags at +0xc.  src: reasoned name
struct Flags {
    char unknown000[0xc];
    uint16_t bits;

    uint32_t FUN_14246c930() const;
};

// The 1-bit field at bit 3.
uint32_t Flags::FUN_14246c930() const
{
    return (bits >> 3) & 1;
}
}   // namespace f4m_14246c930

// @f4 0x14246c940
namespace f4m_14246c940 {
// An object with packed flags at +0xc.  src: reasoned name
struct Flags {
    char unknown000[0xc];
    uint16_t bits;

    uint32_t FUN_14246c940() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::FUN_14246c940() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_14246c940

// @f4 0x14246c950
namespace f4m_14246c950 {
bool FUN_14246c950(const void* self)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x20) & 0x6u) != 0;
}
}   // namespace f4m_14246c950

// @f4 0x14246c960
namespace f4m_14246c960 {
// An object with flag bits at +0x20.
struct Flags_14246c960
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	unsigned int m_flags;  // 20

	bool FUN_14246c960() const;
};

// True when, of bits 1 and 2, only bit 2 is set.
bool Flags_14246c960::FUN_14246c960() const
{
	return (m_flags & 6) == 4;
}
}   // namespace f4m_14246c960

// @f4 0x14246c970
namespace f4m_14246c970 {
// Always true (a trivial override).
bool FUN_14246c970()
{
    return true;
}
}   // namespace f4m_14246c970

// @f4 0x14246c980
namespace f4m_14246c980 {
// Always true (a trivial override).
bool FUN_14246c980()
{
    return true;
}
}   // namespace f4m_14246c980

// @f4 0x14246c990
namespace f4m_14246c990 {
// Always true (a trivial override).
bool FUN_14246c990()
{
    return true;
}
}   // namespace f4m_14246c990

// @f4 0x14246c9a0
namespace f4m_14246c9a0 {
struct Object_14246c9a0
{
    uint32_t FUN_14246c9a0() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 7; // 0x1C
    uint32_t flag : 1;    // bit 7
};

// Returns flag bit 7.
uint32_t Object_14246c9a0::FUN_14246c9a0() const
{
    return flag;
}
}   // namespace f4m_14246c9a0

// @f4 0x14246c9b0
namespace f4m_14246c9b0 {
struct Options_14246c9b0
{
    char pad[0xc];
    uint8_t flags;      // 0x0c
};

extern float DAT_142c57bb8;
extern float DAT_142c5bf74;

float FUN_14246f270(void* a, void* b, void* c);

class Obj_14246c9b0
{
public:
    bool FUN_14246c9b0(void* a, void* b, void* c, Options_14246c9b0* options);

    char pad[0xa0];
    float limit;        // 0xa0
};

bool Obj_14246c9b0::FUN_14246c9b0(void* a, void* b, void* c, Options_14246c9b0* options)
{
    float value = FUN_14246f270(a, b, c);
    float scale = DAT_142c57bb8;
    if (options->flags & 1)
        scale = DAT_142c5bf74;
    float lim = limit;
    bool result = false;
    if (lim * scale > value || value > lim / scale)
        result = true;
    return result;
}
}   // namespace f4m_14246c9b0

// @f4 0x14246ca20
namespace f4m_14246ca20 {
// Does nothing (an empty override or callback).
void FUN_14246ca20()
{
}
}   // namespace f4m_14246ca20

// @f4 0x14246ca30
namespace f4m_14246ca30 {
void FUN_14246a460();

void FUN_14246ca30(void)
{
    FUN_14246a460();
    return;
}
}   // namespace f4m_14246ca30

// @f4 0x14246ca40
namespace f4m_14246ca40 {
extern void FUN_142474870(void* value);

void FUN_14246ca40(void*, void* value)
{
    FUN_142474870(value);
}
}   // namespace f4m_14246ca40

// @f4 0x14246ca50
namespace f4m_14246ca50 {
struct ListItem_14246ca50 {
    uint8_t unk00[0x18];
    void* target;
};

struct ItemArray_14246ca50 {
    uint8_t unk00[0x28];
    ListItem_14246ca50** items;
    uint64_t count;
};

struct Container_14246ca50 {
    uint8_t unk00[0x28];
    ListItem_14246ca50** items;
    uint64_t count;
};

void FUN_142474870(void* target);

void FUN_14246ca50(Container_14246ca50* container)
{
    for (uint64_t i = 0; i < container->count; ++i) {
        FUN_142474870(container->items[i]->target);
    }
}
}   // namespace f4m_14246ca50

// @f4 0x14246caa0
namespace f4m_14246caa0 {
struct ArrayData_14246caa0;

void FUN_14246cdc0(ArrayData_14246caa0* self, void* heap, uint64_t capacity) throw();

// Scaleform-style growable array of 8-byte values.
struct ArrayData_14246caa0
{
    uint64_t* data;         // 0x00
    uint64_t size;          // 0x08
    uint64_t capacity;      // 0x10
    void* heap;             // 0x18

    void FUN_14246caa0(const uint64_t* value);
};

void ArrayData_14246caa0::FUN_14246caa0(const uint64_t* value)
{
    void* h = heap;
    uint64_t newSize = size + 1;
    if (newSize < size)
    {
        if (newSize < (capacity >> 1))
            FUN_14246cdc0(this, h, newSize);
    }
    else if (newSize > capacity)
    {
        FUN_14246cdc0(this, h, newSize + (newSize >> 2));
    }
    size = newSize;
    data[newSize - 1] = *value;
}
}   // namespace f4m_14246caa0

// @f4 0x14246cb10
namespace f4m_14246cb10 {
namespace Scaleform {

typedef uint64_t UPInt;

class MemoryHeap;

namespace Render {
struct TextNotifier;
}

// Plain-data elements: construction is a copy, destruction does nothing.
template <class T>
struct ConstructorPOD {
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void DestructArray(T*, UPInt) {}
};

// Allocates array storage from an explicitly given heap under the stat id SID.
template <class T, int SID>
struct AllocatorDH_POD : ConstructorPOD<T> {};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val);

    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x14246cb10
template <class T, class Allocator, class SizePolicy>
void ArrayDataDH<T, Allocator, SizePolicy>::PushBack(const T& val) {
    BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
    Allocator::Construct(this->Data + this->Size - 1, val);
}

template void ArrayDataDH<Render::TextNotifier*, AllocatorDH_POD<Render::TextNotifier*, 2>, ArrayDefaultPolicy>::PushBack(
    Render::TextNotifier* const& val);

}  // namespace Scaleform
}   // namespace f4m_14246cb10

// @f4 0x14246cb80
namespace f4m_14246cb80 {
namespace Scaleform { namespace Render {

class LinearHeap;
class PrimitiveFill;

struct TmpTextMeshEntry
{
    unsigned short LayerType;       // 0x00
    unsigned short TextureId;       // 0x02
    unsigned int EntryIdx;          // 0x04
    unsigned long mColor;           // 0x08
    PrimitiveFill* pFill;           // 0x10
    unsigned char EntryData[24];    // 0x18
};

template <class T, unsigned S, unsigned PageSize>
class ArrayPaged
{
public:
    void PushBack(const T& val);

private:
    void allocPage(unsigned __int64 pageIdx);

    LinearHeap* pHeap;              // 0x00
    unsigned __int64 Size;          // 0x08
    unsigned __int64 NumPages;      // 0x10
    unsigned __int64 MaxPages;      // 0x18
    T** Pages;                      // 0x20
};

// src: PC_PDB_2019 0x14246cb80
template <>
void ArrayPaged<TmpTextMeshEntry, 6, 4>::PushBack(const TmpTextMeshEntry& val)
{
    unsigned __int64 pageIdx = Size >> 6;
    if (pageIdx >= NumPages)
        allocPage(pageIdx);
    Pages[pageIdx][Size & 63] = val;
    ++Size;
}

}}
}   // namespace f4m_14246cb80

// @f4 0x14246cc10
namespace f4m_14246cc10 {
struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_14246f1d0(Container* container, uint64_t blockIndex);

void FUN_14246cc10(Container* container, Element* source)
{
    uint64_t blockIndex = container->count >> 4;
    if (blockIndex >= container->capacity)
        FUN_14246f1d0(container, blockIndex);
    uint32_t slot = (uint32_t)container->count & 0xf;
    Element* block = container->blocks[blockIndex];
    Element* dest = &block[slot];
    dest->unknown000 = source->unknown000;
    dest->unknown008 = source->unknown008;
    dest->unknown010 = source->unknown010;
    ++container->count;
}
}   // namespace f4m_14246cc10

// @f4 0x14246cc80
namespace f4m_14246cc80 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct MemoryHeap_1421d8ac0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8ac0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1421d8ac0*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8ac0*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1421d8ac0* DAT_146577eb0;


struct ArrayStaticBuffPOD_1421d8ac0 {
    MemoryHeap_1421d8ac0* pHeap;
    size_t Size;
    size_t Reserved;
    uint32_t StaticBuff[16];
    uint32_t* Data;

    void PushBack_14246cc80(const uint32_t& val);
};

// src: PC_PDB_2019 0x14246cc80
void ArrayStaticBuffPOD_1421d8ac0::PushBack_14246cc80(const uint32_t& val) {
    if (Size < 16) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 16) {
        Reserved *= 2;
        uint32_t* newData;
        if (pHeap) {
            newData = static_cast<uint32_t*>(pHeap->Alloc(Reserved * sizeof(uint32_t), 0));
        } else {
            newData = static_cast<uint32_t*>(DAT_146577eb0->AllocAutoHeap(this, Reserved * sizeof(uint32_t), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<uint32_t*>(DAT_146577eb0->Realloc(Data, Reserved * sizeof(uint32_t)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_14246cc80

// @f4 0x14246cdc0
namespace f4m_14246cdc0 {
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
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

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
template <class T, int SID>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace Render {
struct TextNotifier;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14246cdc0
template <>
void ArrayDataBase<Scaleform::Render::TextNotifier*, AllocatorDH_POD<Scaleform::Render::TextNotifier*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH_POD<Scaleform::Render::TextNotifier*, 2> Allocator;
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
            Data = (Scaleform::Render::TextNotifier**)Allocator::Realloc(Data, sizeof(Scaleform::Render::TextNotifier*) * newCapacity);
        } else {
            Data = (Scaleform::Render::TextNotifier**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::TextNotifier*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14246cdc0

// @f4 0x14246ce70
namespace f4m_14246ce70 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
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
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <int Stat>
	class AllocatorBaseDH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { AllocInfo info(Stat); return ((MemoryHeap*)pheapAddr)->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorDH : AllocatorBaseDH<Stat> {
		static bool IsMovable() { return true; }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { struct TextMeshEntry { char data[40]; }; }

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14246ce70
	template <>
	void ArrayDataBase<Render::TextMeshEntry, AllocatorDH<Render::TextMeshEntry, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorDH<Render::TextMeshEntry, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::TextMeshEntry*)AllocatorDH<Render::TextMeshEntry, 2>::Realloc(Data, sizeof(Render::TextMeshEntry) * capacity);
			else
				Data = (Render::TextMeshEntry*)AllocatorDH<Render::TextMeshEntry, 2>::Alloc(pheapAddr, sizeof(Render::TextMeshEntry) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_14246ce70

// @f4 0x14246cf20
namespace f4m_14246cf20 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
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
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <int Stat>
	class AllocatorBaseDH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { AllocInfo info(Stat); return ((MemoryHeap*)pheapAddr)->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorDH : AllocatorBaseDH<Stat> {
		static bool IsMovable() { return true; }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { struct TextMeshLayer { char data[64]; }; }

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14246cf20
	template <>
	void ArrayDataBase<Render::TextMeshLayer, AllocatorDH<Render::TextMeshLayer, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorDH<Render::TextMeshLayer, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::TextMeshLayer*)AllocatorDH<Render::TextMeshLayer, 2>::Realloc(Data, sizeof(Render::TextMeshLayer) * capacity);
			else
				Data = (Render::TextMeshLayer*)AllocatorDH<Render::TextMeshLayer, 2>::Alloc(pheapAddr, sizeof(Render::TextMeshLayer) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_14246cf20

// @f4 0x14246cfc0
namespace f4m_14246cfc0 {
struct Item
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint8_t unknown010[0x18];
};

struct Container
{
    Item* items;
    uint64_t count;
    uint64_t unknown010;
    uint64_t capacity;
};

void FUN_14246d190(Container* container, uint64_t capacity, uint64_t count);

void FUN_14246cfc0(Container* container, uint64_t count)
{
    uint64_t oldCount = container->count;
    FUN_14246d190(container, container->capacity, count);
    if (count <= oldCount)
        return;
    Item* item = container->items + oldCount;
    uint64_t remaining = count - oldCount;
    while (remaining != 0)
    {
        if (item)
            item->unknown008 = 0;
        ++item;
        --remaining;
    }
}
}   // namespace f4m_14246cfc0
