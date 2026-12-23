// src/f4staging/f4blk_142130000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14213b320
namespace f4m_14213b320 {
struct Obj_14213b320
{
    char pad[44];
    int f;
};

int FUN_14213b320(Obj_14213b320* p)
{
    return p->f;
}
}   // namespace f4m_14213b320

// @f4 0x14213b330
namespace f4m_14213b330 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
};


void FUN_14213b330(Object* apArg1)
{
    apArg1->m28->vf12();
}
}   // namespace f4m_14213b330

// @f4 0x14213b340
namespace f4m_14213b340 {
// src: PC_PDB_2019 0x14213b340
namespace Scaleform {
namespace Render {
class TextureImage {
public:
    virtual unsigned int GetUse() const;
};
}
}

unsigned int Scaleform::Render::TextureImage::GetUse() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x34);
}
}   // namespace f4m_14213b340

// @f4 0x14213b350
namespace f4m_14213b350 {
// src: PC_PDB_2019 0x14213b350

namespace Scaleform
{
namespace Render
{

enum ImageFormat
{
    ImgFormat_None = 0
};

class ImagePlane
{
public:
    unsigned int Width;   // 0x00
};

class ImageData
{
public:
    unsigned long GetWidth() const;

private:
    ImageFormat Format;             // 0x00
    unsigned int Use;               // 0x04
    unsigned char Flags;            // 0x08
    unsigned char LevelCount;       // 0x09
    unsigned short RawPlaneCount;   // 0x0a
    ImagePlane *pPlanes;            // 0x10
};

unsigned long ImageData::GetWidth() const
{
    return pPlanes->Width;
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace f4m_14213b350

// @f4 0x14213b360
namespace f4m_14213b360 {
// Empty stub: returns immediately without touching any state.
void FUN_14213b360() {
}
}   // namespace f4m_14213b360

// @f4 0x14213b370
namespace f4m_14213b370 {
struct Obj_14213b370
{
    char pad[6];
    unsigned char f;
    unsigned char FUN_14213b370();
};

unsigned char Obj_14213b370::FUN_14213b370()
{
    return f;
}
}   // namespace f4m_14213b370

// @f4 0x14213b380
namespace f4m_14213b380 {
namespace Scaleform { namespace Render {

class ImagePlane;
class Palette;

class ImageData
{
public:
    enum ImageDataFlags
    {
        Flag_SeparateMipmaps = 0x01
    };

    bool HasSeparateMipmaps() const;

    unsigned int   Format;
    unsigned int   Use;
    unsigned char  Flags;
    unsigned char  LevelCount;
    unsigned short RawPlaneCount;
    ImagePlane*    pPlanes;
    Palette*       pPalette;
};

// src: PC_PDB_2019 0x14213b380
// True when the mip levels are kept in separate planes.
bool ImageData::HasSeparateMipmaps() const
{
    return (Flags & Flag_SeparateMipmaps) != 0;
}

} }
}   // namespace f4m_14213b380

// @f4 0x14213b390
namespace f4m_14213b390 {
namespace Scaleform
{
    typedef unsigned long UInt32;

    namespace Alg
    {
        template<class T>
        inline const T Max(const T a, const T b)
        {
            return (a < b) ? b : a;
        }
    }

    namespace Render
    {
        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size& sz) : Width(sz.Width), Height(sz.Height) {}

            T Width;
            T Height;
        };

        typedef Size<UInt32> ImageSize;

        // The number of mip levels down to a 1-pixel-wide or 1-pixel-high level.
        // src: PC_PDB_2019 0x14213b390
        unsigned ImageSize_MipLevelCount(ImageSize sz)
        {
            unsigned levels = 1;
            while ((sz.Width > 1) && (sz.Height > 1))
            {
                sz.Width = Alg::Max<UInt32>(sz.Width / 2, 1);
                sz.Height = Alg::Max<UInt32>(sz.Height / 2, 1);
                levels++;
            }
            return levels;
        }
    }
}
}   // namespace f4m_14213b390

// @f4 0x14213b3d0
namespace f4m_14213b3d0 {
struct Size2D_14213b3d0
{
    uint32_t width;   
    uint32_t height;  
};

Size2D_14213b3d0* FUN_14213b3d0(Size2D_14213b3d0* out, Size2D_14213b3d0* in)
{
    uint32_t width = in->width >> 1;
    if (width < 1)
        width = 1;
    uint32_t height = in->height >> 1;
    if (height < 1)
        height = 1;

    in->width = width;
    out->width = width;
    in->height = height;
    out->height = height;

    return out;
}
}   // namespace f4m_14213b3d0

// @f4 0x14213b400
namespace f4m_14213b400 {
struct SizePair_14213b400
{
    uint32_t width;   
    uint32_t height;  
};

SizePair_14213b400* FUN_14213b400(SizePair_14213b400* result, const SizePair_14213b400* source)
{
    result->width = 1;
    result->height = 1;

    uint32_t w = source->width;
    if (w > 1)
    {
        uint32_t pow = 1;
        while (pow < w)
            pow += pow;
        result->width = pow;
    }

    uint32_t h = source->height;
    if (h > 1)
    {
        uint32_t pow = 1;
        while (pow < h)
            pow += pow;
        result->height = pow;
    }

    return result;
}
}   // namespace f4m_14213b400

// @f4 0x14213b440
namespace f4m_14213b440 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    unsigned char m9; // +0x9
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
    int m24; // +0x24
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

void FUN_142138fc0(void*, int, int, void*);

void FUN_14213b440(Object* apArg1, int apArg2, int apArg3, Object2* apArg4, int apArg5, unsigned char apArg6)
{
    FUN_142138fc0(apArg1, apArg2, apArg3, apArg4);
    apArg1->m0 = apArg2;
    apArg1->m9 = apArg3;
    apArg1->ma = apArg5;
    apArg1->m10 = apArg4;
    if (apArg6 != 0)
    {
        apArg1->m8 |= 1;
    }
    if (apArg4 != 0 && apArg5 == 1)
    {
        apArg1->m20 = apArg4->m0;
        apArg1->m24 = apArg4->m4;
        apArg1->m28 = apArg4->m8;
        apArg1->m30 = apArg4->m10;
        apArg1->m38 = apArg4->m18;
    }
}
}   // namespace f4m_14213b440

// @f4 0x14213b4d0
namespace f4m_14213b4d0 {
namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;
};

namespace Render {

enum ImageFormat {
    Image_None = 0,
    Image_Y8_U8_V8 = 0xc8,
    Image_Y8_U8_V8_A8 = 0xc9
};

class Palette;

struct ImagePlane {
    unsigned int Width;
    unsigned int Height;
    unsigned __int64 Pitch;
    unsigned __int64 DataSize;
    unsigned char* pData;

    void GetMipLevel(ImageFormat format, unsigned int levelIndex, ImagePlane* pplane, unsigned int planeIndex = 0) const;
};

class ImageData {
    bool allocPlanes(ImageFormat format, unsigned int mipLevelCount, bool separateMipmaps);
public:
    enum {
        Flag_SeparateMipmaps = 0x01
    };

    ImageFormat Format;
    unsigned int Use;
    unsigned char Flags;
    unsigned char LevelCount;
    unsigned short RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
    ImagePlane Plane0;

    bool HasSeparateMipmaps() const { return (Flags & Flag_SeparateMipmaps) != 0; }

    static unsigned int GetFormatPlaneCount(ImageFormat fmt) {
        switch (fmt & 0xfff) {
        case 0: return 0;
        case 0xc8: return 3;
        case 0xc9: return 4;
        default: return 1;
        }
    }

    void Clear();
    void Initialize(ImageFormat format, unsigned int mipLevelCount, ImagePlane* pplanes, unsigned int planeCount, bool separateMipmaps = false);

    // src: PC_PDB_2019 0x14213b4d0
    bool Initialize(ImageData const& source, unsigned int levelIndex, unsigned int levelCount);
};

bool ImageData::Initialize(ImageData const& source, unsigned int levelIndex, unsigned int levelCount) {
    if (!levelCount)
        levelCount = source.LevelCount - levelIndex;

    if (levelIndex && !source.HasSeparateMipmaps()) {
        ImageFormat format = source.Format;
        Clear();
        if (!allocPlanes(format, levelCount, false))
            return false;

        for (unsigned int i = 0; i < source.RawPlaneCount; ++i)
            source.pPlanes[i].GetMipLevel(source.Format, levelIndex, &pPlanes[i], i);
    } else {
        unsigned int formatPlaneCount = GetFormatPlaneCount(source.Format);
        bool separate = source.HasSeparateMipmaps();
        Initialize(source.Format,
                   levelCount,
                   source.pPlanes + formatPlaneCount * levelIndex,
                   formatPlaneCount * (separate ? levelCount : 1),
                   separate);
    }
    return true;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14213b4d0

// @f4 0x14213b5f0
namespace f4m_14213b5f0 {
void FUN_142138fc0(void* self, int a, int b, uint8_t c);
void FUN_14213d710(void* self, int a, int b, uint8_t c);

void FUN_14213b5f0(void* self, int a, int b, uint8_t c)
{
    FUN_142138fc0(self, a, b, c);
    FUN_14213d710(self, a, b, c);
}
}   // namespace f4m_14213b5f0

// @f4 0x14213b640
namespace f4m_14213b640 {
// Empty stub: returns immediately without touching any state.
void FUN_14213b640() {
}
}   // namespace f4m_14213b640

// @f4 0x14213b650
namespace f4m_14213b650 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Texture;

struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018(Texture* object) = 0;
};

struct Unknown010
{
    uint8_t unknown000[0x40];
    Interface* unknown040;
};

struct Unknown020
{
    uint8_t unknown000[0x10];
    Unknown010* unknown010;
};

struct Texture
{
    uint8_t unknown000[0x20];
    Unknown020* unknown020;
    uint8_t unknown028[0x10];
    uint32_t unknown038;
};

bool FUN_14213b650(Texture* object)
{
    Unknown010* owner = object->unknown020 != NULL ? object->unknown020->unknown010 : NULL;
    Interface* iface = owner->unknown040;
    if (object->unknown038 == 2 && iface != NULL)
    {
        iface->unknown018(object);
    }
    return true;
}
}   // namespace f4m_14213b650

// @f4 0x14213b690
namespace f4m_14213b690 {
struct InnerVTable_14213b690
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    int (*unk20)(void* self);
};

struct InnerSubVTable_14213b690
{
    void* unk00;
    void* unk08;
    void* unk10;
    int (*unk18)(void* self, int value);
};

struct Inner_14213b690
{
    void* vtable;
    uint8_t unk08[0x38];
    void* unk40;
};

struct OuterVTable_14213b690
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    int (*unk20)(void* self);
};

struct Outer_14213b690
{
    OuterVTable_14213b690* vtable;
};

struct Context_14213b690
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    Inner_14213b690* inner;
};

uint8_t FUN_14213b690(Outer_14213b690* outer, Context_14213b690* context)
{
    Inner_14213b690* inner = context->inner;
    if (inner != 0)
    {
        InnerSubVTable_14213b690* sub = *(InnerSubVTable_14213b690**)inner;
        int value = outer->vtable->unk20(outer);
        int result = sub->unk18(context->inner, value);
        if (((~result) & context->flags & 0xc0) == 0 && (result & 0x100) != 0 && context->inner->unk40 == 0)
            return false;
    }
    return (context->flags & 0xc0) == 0;
}
}   // namespace f4m_14213b690

// @f4 0x14213b700
namespace f4m_14213b700 {
// src: PC_PDB_2019 0x14213b700

namespace Scaleform
{
namespace Render
{

enum ImageFormat
{
    ImgFormat_None = 0,
    ImgFormat_R8   = 1
};

class TextureManager
{
public:
    virtual bool IsDrawableImageFormat(ImageFormat format) const;
};

bool TextureManager::IsDrawableImageFormat(ImageFormat format) const
{
    return format == ImgFormat_R8;
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace f4m_14213b700

// @f4 0x14213b710
namespace f4m_14213b710 {
// src: REASONED (no name in the shared symbol map; range-checks a 12-bit field)
bool FUN_14213b710(unsigned int value)
{
    const unsigned int field = value & 0xfff;
    return field >= 50 && field <= 65;
}
}   // namespace f4m_14213b710

// @f4 0x14213b720
namespace f4m_14213b720 {
bool FUN_14213b720(const int32_t& value)
{
    int32_t masked = value;
    masked &= ~(1u << 20);
    return masked >= 0x1000;
}
}   // namespace f4m_14213b720

// @f4 0x14213b730
namespace f4m_14213b730 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14213b730()
{
    return true;
}
}   // namespace f4m_14213b730

// @f4 0x14213b740
namespace f4m_14213b740 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14213b740()
{
    return true;
}
}   // namespace f4m_14213b740

// @f4 0x14213b750
namespace f4m_14213b750 {
// Empty stub: returns immediately without touching any state.
void FUN_14213b750() {
}
}   // namespace f4m_14213b750

// @f4 0x14213b760
namespace f4m_14213b760 {
// Empty stub: returns immediately without touching any state.
void FUN_14213b760() {
}
}   // namespace f4m_14213b760

// @f4 0x14213b890
namespace f4m_14213b890 {
namespace Scaleform { namespace Render
{
    class Palette;

    enum ImageFormat
    {
        Image_None = 0
    };

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class ImagePlane
    {
    public:
        unsigned Width;
        unsigned Height;
        size_t   Pitch;
        size_t   DataSize;
        uint8_t* pData;
    };

    class ImageData
    {
    public:
        enum ImageDataFlags
        {
            Flag_ImageMapped = 0x10
        };

        bool Initialize(const ImageData& source, unsigned levelIndex, unsigned levelCount);

        ImageFormat   Format;
        unsigned      Use;
        uint8_t       Flags;
        uint8_t       LevelCount;
        uint16_t      RawPlaneCount;
        ImagePlane*   pPlanes;
        Ptr<Palette>  pPalette;
        ImagePlane    Plane0;
    };

    class Image
    {
    public:
        virtual ~Image();
        virtual bool Map(ImageData* pdata, unsigned levelIndex, unsigned levelCount);

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };

    class RawImage : public Image
    {
    public:
        virtual bool Map(ImageData* pdata, unsigned levelIndex, unsigned levelCount);

        ImageData Data;
    };

    // src: PC_PDB_2019 0x14213b890
    bool RawImage::Map(ImageData* pdata, unsigned levelIndex, unsigned levelCount)
    {
        if (pdata->Initialize(Data, levelIndex, levelCount))
        {
            Data.Flags |= ImageData::Flag_ImageMapped;
            return true;
        }
        return false;
    }
} }
}   // namespace f4m_14213b890

// @f4 0x14213b8c0
namespace f4m_14213b8c0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_14213b8c0()
{
    return false;
}
}   // namespace f4m_14213b8c0

// @f4 0x14213b8d0
namespace f4m_14213b8d0 {
struct SourceObject_14213b8d0;
struct Provider_14213b8d0;
struct Resolver_14213b8d0;
struct Detail_14213b8d0;
struct Payload_14213b8d0;
struct OutputObject_14213b8d0;

struct Payload_14213b8d0
{
    uint32_t field00;                    
    uint32_t field04;                    
    uint64_t field08;                    
    uint64_t field10;                    
    uint64_t field18;                    
};

struct Detail_14213b8d0
{
    uint8_t unk00[0x22];                 
    uint16_t kind;                       
    uint8_t unk24[4];                    
    Payload_14213b8d0* payload;          
};

struct Resolver_14213b8d0
{
    virtual void unk00_14213b8d0() = 0;
    virtual void unk01_14213b8d0() = 0;
    virtual void unk02_14213b8d0() = 0;
    virtual void unk03_14213b8d0() = 0;
    virtual void unk04_14213b8d0() = 0;
    virtual void unk05_14213b8d0() = 0;
    virtual void unk06_14213b8d0() = 0;
    virtual void unk07_14213b8d0() = 0;
    virtual void unk08_14213b8d0() = 0;
    virtual void unk09_14213b8d0() = 0;
    virtual void unk0a_14213b8d0() = 0;
    virtual void unk0b_14213b8d0() = 0;
    virtual void unk0c_14213b8d0() = 0;
    virtual void unk0d_14213b8d0() = 0;
    virtual void unk0e_14213b8d0() = 0;
    virtual void unk0f_14213b8d0() = 0;
    virtual void unk10_14213b8d0() = 0;
    virtual void unk11_14213b8d0() = 0;
    virtual void unk12_14213b8d0() = 0;
    virtual void unk13_14213b8d0() = 0;
    virtual void unk14_14213b8d0() = 0;
    virtual void* resolve_14213b8d0(SourceObject_14213b8d0* source, uint32_t arg2, uint32_t arg3) = 0;
};

struct Provider_14213b8d0
{
    void* unk00;                         
    void* unk08;                         
    Resolver_14213b8d0* resolver;        
};

struct SourceObject_14213b8d0
{
    virtual void unk00_14213b8d0() = 0;
    virtual void unk01_14213b8d0() = 0;
    virtual void unk02_14213b8d0() = 0;
    virtual void unk03_14213b8d0() = 0;
    virtual void unk04_14213b8d0() = 0;
    virtual uint32_t getStatus_14213b8d0() = 0;

    uint8_t unk08[0x18];                 
    Provider_14213b8d0* provider;        
    uint8_t unk28[0x14];                 
    uint8_t count;                       
    uint16_t code;                       
    uint8_t unk40[0x08];                 
    Detail_14213b8d0* detail;            
};

struct OutputObject_14213b8d0
{
    uint32_t status;                     
    uint32_t code;                       
    uint8_t flags;                       
    uint8_t count;                       
    uint16_t kind;                       
    uint8_t unk0c[4];                    
    Payload_14213b8d0* payloadPtr;       
    uint8_t unk18[8];                    
    Payload_14213b8d0 data;              
};

void FUN_142138fc0(OutputObject_14213b8d0* object);

bool FUN_14213b8d0(SourceObject_14213b8d0* source, OutputObject_14213b8d0* output, uint32_t subtract, uint32_t supplied)
{
    uint32_t value = supplied;
    if (supplied == 0)
        value = (uint32_t)source->count - subtract;

    Resolver_14213b8d0* resolver;
    if (source->provider)
        resolver = source->provider->resolver;
    else
        resolver = 0;

    void* result = resolver->resolve_14213b8d0(source, subtract, value);
    if (!result)
        return false;

    Detail_14213b8d0* detail = source->detail;
    Payload_14213b8d0* payload = detail->payload;
    uint32_t kind = detail->kind;
    uint32_t status = source->getStatus_14213b8d0();

    FUN_142138fc0(output);

    output->flags |= 1;
    output->status = status;
    output->count = (uint8_t)value;
    output->payloadPtr = payload;
    output->kind = (uint16_t)kind;

    if (payload && kind == 1)
    {
        output->data.field00 = payload->field00;
        output->data.field04 = payload->field04;
        output->data.field08 = payload->field08;
        output->data.field10 = payload->field10;
        output->data.field18 = payload->field18;
    }

    output->code = source->code;
    return true;
}
}   // namespace f4m_14213b8d0

// @f4 0x14213b9b0
namespace f4m_14213b9b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
};


void FUN_14213b9b0(Object* apArg1)
{
    apArg1->m10->vf13();
}
}   // namespace f4m_14213b9b0

// @f4 0x14213b9c0
namespace f4m_14213b9c0 {
uint8_t FUN_14213b9c0(uint32_t *argument1,uint32_t *argument2)
{
  uint64_t value1;

  value1 = (uint64_t)*argument2;
  if ((((*argument1 == *argument2) && (value1 = (uint64_t)argument2[1], argument1[1] == argument2[1])) &&
      (value1 = *(uint64_t *)(argument2 + 2), *(uint64_t *)(argument1 + 2) == value1)) &&
     (value1 = *(uint64_t *)(argument2 + 4), *(uint64_t *)(argument1 + 4) == value1)) {
    return (1);
  }
  return (uint8_t)(value1 & 0xffffffffffffff00);
}
}   // namespace f4m_14213b9c0

// @f4 0x14213b9f0
namespace f4m_14213b9f0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_14213b9f0()
{
    return false;
}
}   // namespace f4m_14213b9f0

// @f4 0x14213ba00
namespace f4m_14213ba00 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10(void*, int);
};


int FUN_14213ba00(Object* apArg1)
{
    unsigned short tmp;
    tmp = 0;
    apArg1->vf10(&tmp, 2);
    return tmp;
}
}   // namespace f4m_14213ba00

// @f4 0x14213ba30
namespace f4m_14213ba30 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void FUN_14213ba30(int64_t *argument1,uint16_t argument2)
{

  ((Callback3V)(*(uint64_t *)(*argument1 + 0x48)))((uint64_t)(argument1), (uint64_t)(&argument2), (uint64_t)(2));
  return;
}
}   // namespace f4m_14213ba30

// @f4 0x14213ba50
namespace f4m_14213ba50 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void FUN_14213ba50(int64_t *argument1,uint8_t argument2)
{

  ((Callback3V)(*(uint64_t *)(*argument1 + 0x48)))((uint64_t)(argument1), (uint64_t)(&argument2), (uint64_t)(1));
  return;
}
}   // namespace f4m_14213ba50

// @f4 0x14213ba70
namespace f4m_14213ba70 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4() {}

    Matrix2x4(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
    {
        M[0][0] = sx;
        M[0][1] = shx;
        M[0][2] = 0;
        M[0][3] = tx;
        M[1][0] = shy;
        M[1][1] = sy;
        M[1][2] = 0;
        M[1][3] = ty;
    }

    static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, sy, 0); }

    // Multiplies m in before this matrix (this = this * m).
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t(*this);
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[1][2] = 0;
        M[0][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    // Scales by (sx, sy) before applying this matrix.
    // src: PC_PDB_2019 0x14213ba70
    Matrix2x4& PrependScaling(T sx, T sy)
    {
        return Prepend(Scaling(sx, sy));
    }

    T M[2][4];
};

template Matrix2x4<float>& Matrix2x4<float>::PrependScaling(float sx, float sy);

}
}
}   // namespace f4m_14213ba70

// @f4 0x14213bb80
namespace f4m_14213bb80 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    uint8_t pad8[0x40];
    Object2* m48; // +0x48
    unsigned char m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14203f5b0(void*);
void FUN_142040300(void*);
void FUN_14213bbe0(void*, Object*);

void FUN_14213bb80(Object* apArg1)
{
    Object2* value = apArg1->m48;
    FUN_14203f5b0(&apArg1->m48->m40);
    apArg1->vf16();
    apArg1->vf17();
    FUN_14213bbe0(&apArg1->m50, apArg1);
    FUN_142040300(&value->m40);
}
}   // namespace f4m_14213bb80

// @f4 0x14213bbe0
namespace f4m_14213bbe0 {
// src: PC_PDB_2019 0x14213bbe0
// Scaleform::Render::ImageUpdateQueue::ProcessUpdates (Scaleform/Render/Render_Image.cpp): runs every queued image
// update (tagged pointers: bit 0 set = an image whose texture must be refreshed) and empties the queue.

namespace Scaleform
{
    typedef size_t UPInt;

    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap; the overloaded virtuals sit in reverse order in the vtable)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info);
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
        virtual void Free(void* ptr);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo* info);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, unsigned __int64 align,
                                    const AllocInfo* info);
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

    // src: Scaleform SDK (Memory)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
        {
            return DAT_146577eb0->AllocAutoHeap(p, size, &info);
        }
        static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    };

    // src: Scaleform SDK (AllocatorLH: allocations from the heap that holds the array)
    template <class T, int SID>
    struct AllocatorLH
    {
        static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
        static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
        static void DestructArray(T*, UPInt) {}
    };

    // src: Scaleform SDK (ArrayConstPolicy)
    template <int MinCapacity, int Granularity, bool NeverShrink>
    struct ArrayConstPolicy
    {
        UPInt GetMinCapacity() const { return MinCapacity; }
        UPInt GetGranularity() const { return Granularity; }
        bool NeverShrinking() const { return NeverShrink; }
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }

        UPInt Capacity;
    };

    // src: Scaleform SDK (ArrayDataBase / ArrayData, reduced)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;

            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
                else
                    Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;

            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        void Resize(UPInt newSize) { ResizeNoConstruct(this, newSize); }

        T* Data;             // 00
        UPInt Size;          // 08
        SizePolicy Policy;   // 10
    };

    // src: Scaleform SDK (ArrayLH<T, SID, SizePolicy>, reduced)
    template <class T, int SID, class SizePolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        void Clear() { Data.Resize(0); }

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    // src: Scaleform SDK (RefCountVImpl: virtual AddRef/Release)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        virtual void AddRef();
        virtual void Release();
    };

    void FUN_14210ec90(void* pobject);   // the update's (non-virtual) Release

    namespace Render
    {
        class TextureManager;
        class ImageData;
        struct UpdateDesc;
        struct ImagePlane;

        // src: Scaleform SDK (Render::Texture; slot order from the D3D1x texture vtable)
        class Texture
        {
        public:
            virtual ~Texture();
            virtual bool Initialize();
            virtual bool IsValid() const;
            virtual void* GetImage() const;
            virtual int GetFormat() const;
            virtual int GetImageFormat() const;
            virtual void GetTextureSize() const;
            virtual void GetUVGenMatrix() const;
            virtual void ImageLost();
            virtual void LoseManager();
            virtual void LoseTextureData();
            virtual void ReleaseHWTextures(bool);
            virtual void ApplyTexture();
            virtual bool Map(ImageData* pdata, unsigned mipLevel, unsigned levelCount);
            virtual bool Unmap();
            virtual bool Copy(ImageData* pdata);
            virtual bool Upload(unsigned itemIndex, unsigned level, const ImagePlane& plane);
            virtual bool Update(const UpdateDesc* updates, unsigned count, unsigned mipLevel);
            virtual bool Update();
        };

        // src: Scaleform SDK (Render::Image; slot order from its vtable)
        class Image : public RefCountVImpl
        {
        public:
            virtual int GetImageType() const;
            virtual int GetFormat() const;
            virtual unsigned GetUse() const;
            virtual void GetSize() const;
            virtual unsigned GetMipmapCount() const;
            virtual Image* GetAsImage();
            virtual bool Decode() const;
            virtual bool IsDataCompressed() const;
            virtual Image* CreateSubImage();
            virtual unsigned GetBitsPerPixel() const;
            virtual void SetMatrix();
            virtual void GetMatrix() const;
            virtual void SetMatrixInverse();
            virtual bool GetMatrixInverse() const;
            virtual bool Map(ImageData* pdata, unsigned mipLevel, unsigned levelCount);
            virtual bool Unmap();
            virtual bool Update(void* pupdate);
            virtual bool Update();
            virtual Texture* GetTexture(TextureManager* pmanager);
        };

        // src: Scaleform SDK (Render::ImageUpdate)
        class ImageUpdate
        {
        public:
            virtual ~ImageUpdate();
            virtual void HandleUpdate(TextureManager* pmanager);

            void Release() { FUN_14210ec90(this); }
        };

        // src: PC_PDB_2019
        struct ImageUpdateQueue
        {
            void ProcessUpdates(TextureManager* pmanager);

            ArrayLH<UPInt, 72, ArrayConstPolicy<4, 4, false> > Queue;   // 00
        };

        void ImageUpdateQueue::ProcessUpdates(TextureManager* pmanager)
        {
            for (unsigned i = 0; i < Queue.GetSize(); i++)
            {
                UPInt data = Queue[i];
                if (data & 1)
                {
                    Image* pimage = (Image*)(data & ~(UPInt)1);
                    Texture* ptexture = pimage->GetTexture(pmanager);
                    if (ptexture)
                        ptexture->Update();
                    pimage->Release();
                }
                else
                {
                    ImageUpdate* pupdate = (ImageUpdate*)data;
                    pupdate->HandleUpdate(pmanager);
                    pupdate->Release();
                }
            }
            Queue.Clear();
        }
    }
}
}   // namespace f4m_14213bbe0

// @f4 0x14213bdb0
namespace f4m_14213bdb0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Image.cpp, ImageData::Read (Palette::Create, freePlanes inlined)
// src: PC_PDB_2019 0x14213bdb0
// Note: volatile is copied from the library's own declaration: Value (Kernel/SF_Atomic.h:733), Store_Release (Kernel/SF_Atomic.h:664).

extern "C" void* memset(void*, int, size_t);

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned long UInt32L;
typedef int SInt32;
typedef size_t UPInt;

class MemoryHeap
{
public:
    virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void h5(); virtual void h6(); virtual void h7(); virtual void h8(); virtual void h9();
    virtual void* Alloc(UPInt size, const void* pinfo);
    virtual void h11();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class File
{
public:
    virtual ~File();
    virtual const char* GetFilePath() = 0;
    virtual bool IsValid() = 0;
    virtual bool IsWritable() = 0;
    virtual int Tell() = 0;
    virtual long long LTell() = 0;
    virtual int GetLength() = 0;
    virtual long long LGetLength() = 0;
    virtual int GetErrorCode() = 0;
    virtual int Write(const UByte* pbuffer, int numBytes) = 0;
    virtual int Read(UByte* pbuffer, int numBytes) = 0;

    UInt32 PRead32() { UInt32 v = 0; Read((UByte*)&v, 4); return v; }
    UInt16 PRead16() { UInt16 v = 0; Read((UByte*)&v, 2); return v; }
    UInt8  PRead8()  { UInt8  v = 0; Read((UByte*)&v, 1); return v; }

    inline UByte  ReadUByte()  { return (UByte)PRead8(); }
    inline UInt16 ReadUInt16() { return (UInt16)PRead16(); }
    inline UInt32 ReadUInt32() { return (UInt32)PRead32(); }
    inline SInt32 ReadSInt32() { return (SInt32)PRead32(); }
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

namespace Render {

enum ImageFormat { Image_None = 0 };

struct ImageSize
{
    UInt32 Width, Height;
    ImageSize(UInt32 w, UInt32 h) : Width(w), Height(h) {}
};

class Color
{
public:
    UInt32 Raw;
    Color() {}
    Color(UInt32 c) { Raw = c; }
    Color(const Color& c) { Raw = c.Raw; }
    const Color& operator = (const Color& c) { Raw = c.Raw; return *this; }
    static Color FromColor32(const UInt32 c) { return Color(c); }
};

struct AtomicInt
{
    volatile int Value;
    int operator = (int val) { Store_Release(val); return val; }
    void Store_Release(int val) { StoreRelease(&Value, val); }
    static void StoreRelease(volatile int* p, int val) { *p = val; }
    int ExchangeAdd_NoSync(int val) { return _InterlockedExchangeAdd((long*)&Value, val); }
};

class Palette
{
    mutable AtomicInt RefCount;
protected:
    UInt16 ColorCount;
    bool HasAlphaFlag;
    Color Colors[1];

public:
    Color& operator[] (unsigned i) { return Colors[i]; }

    void AddRef() { RefCount.ExchangeAdd_NoSync(1); }
    void Release() { if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0) DAT_146577eb0->Free(this); }

    static Palette* Create(unsigned colorCount, bool hasAlpha, MemoryHeap* pheap = 0)
    {
        if (!pheap)
            pheap = DAT_146577eb0;
        Palette* pmap = (Palette*)pheap->Alloc(sizeof(Palette) + (colorCount - 1) * sizeof(Color), 0);
        if (pmap)
        {
            pmap->RefCount = 1;
            pmap->ColorCount = (UInt16)colorCount;
            pmap->HasAlphaFlag = hasAlpha;
            memset(pmap->Colors, 0, sizeof(Color) * colorCount);
        }
        return pmap;
    }
};

struct ImagePlane
{
    UInt32 Width, Height;
    UPInt Pitch;
    UPInt DataSize;
    UByte* pData;

    void SetData(const ImageSize& sz, UPInt pitch, UPInt dataSize = 0, UByte* pdata = 0)
    {
        Width = sz.Width;
        Height = sz.Height;
        Pitch = pitch;
        DataSize = dataSize;
        pData = pdata;
    }
};

class ImageData
{
public:
    enum { Flag_AllocPlanes = 2, Flag_SeparateMipmaps = 1 };

    void Read(File& file, UInt32L version);

    ImageFormat Format;
    unsigned Use;
    UByte Flags;
    UByte LevelCount;
    UInt16 RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
    ImagePlane Plane0;

private:
    bool allocPlanes(ImageFormat format, unsigned mipLevelCount, bool separateMipmaps);
public:
    void SetPlane(unsigned plane, const ImageSize& sz, UPInt pitch, UPInt dataSize = 0, UByte* pdata = 0)
    {
        pPlanes[plane].SetData(sz, pitch, dataSize, pdata);
    }
    void freePlanes()
    {
        if (Flags & Flag_AllocPlanes)
        {
            Flags &= ~Flag_AllocPlanes;
            DAT_146577eb0->Free(pPlanes);
        }
        pPlanes = &Plane0;
    }
};

void ImageData::Read(File& file, UInt32L version)
{
    freePlanes();

    Format = static_cast<ImageFormat>(file.ReadSInt32());
    Use = file.ReadUInt32();
    Flags = UByte((file.ReadUByte() & (~Flag_AllocPlanes)));
    LevelCount = file.ReadUByte();
    RawPlaneCount = file.ReadUInt16();

    allocPlanes(Format, LevelCount, (Flags & Flag_SeparateMipmaps) != 0);
    for (UInt16 i = 0; i < RawPlaneCount; ++i)
    {
        UInt32 width = file.ReadUInt32();
        UInt32 height = file.ReadUInt32();
        ImageSize planeSize(width, height);
        UInt32 pitch = file.ReadUInt32();
        UInt32 dataSize = file.ReadUInt32();
        UByte* pdata = (UByte*)DAT_146577eb0->Alloc(dataSize, 0);
        SetPlane(i, planeSize, pitch, dataSize, pdata);
        for (UPInt j = 0; j < pPlanes[i].DataSize; ++j)
        {
            pPlanes[i].pData[j] = file.ReadUByte();
        }
    }

    UInt16 colorCount = file.ReadUInt16();
    if (colorCount > 0)
    {
        bool hasAlpha = (file.ReadUByte() != 0);
        pPalette = Palette::Create(colorCount, hasAlpha);
        for (UInt16 i = 0; i < colorCount; ++i)
        {
            (*pPalette)[i] = Color::FromColor32(file.ReadUInt32());
        }
    }
    else
    {
        pPalette = 0;
    }
}

}}
}   // namespace f4m_14213bdb0
