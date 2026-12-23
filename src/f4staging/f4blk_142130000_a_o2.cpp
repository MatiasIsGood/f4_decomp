// src/f4staging/f4blk_142130000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14213a020
namespace f4m_14213a020 {
struct Obj_14213a020
{
    void* FUN_14213a020();
};

void* Obj_14213a020::FUN_14213a020()
{
    return this;
}
}   // namespace f4m_14213a020

// @f4 0x14213a030
namespace f4m_14213a030 {
struct Obj_14213a030
{
    void* FUN_14213a030();
};

void* Obj_14213a030::FUN_14213a030()
{
    return this;
}
}   // namespace f4m_14213a030

// @f4 0x14213a040
namespace f4m_14213a040 {
struct Obj_14213a040
{
    void* FUN_14213a040();
};

void* Obj_14213a040::FUN_14213a040()
{
    return this;
}
}   // namespace f4m_14213a040

// @f4 0x14213a050
namespace f4m_14213a050 {
struct Object;

struct Object
{
    int m0; // +0x0
};

void FUN_14213a1b0(int, int);

void FUN_14213a050(Object* apArg1)
{
    FUN_14213a1b0(apArg1->m0, 0);
}
}   // namespace f4m_14213a050

// @f4 0x14213a060
namespace f4m_14213a060 {
namespace Scaleform {

inline unsigned int Blocks(unsigned int v) { unsigned int b = (v + 3) >> 2; return b < 1 ? 1 : b; }

namespace Render {

enum ImageFormat { Image_None = 0 };

struct ImageData
{
    static unsigned __int64 GetFormatPitch(ImageFormat format, unsigned long width, unsigned int alignment);
};

class Texture
{
public:
    virtual ~Texture();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ImageFormat GetFormat() const;      // 0x20
    virtual unsigned __int64 GetBytes(int* memRegion) const;

    char pad08[0x28];
    unsigned long ImgSizeW;     // 0x30
    unsigned long ImgSizeH;     // 0x34
};

// src: PC_PDB_2019 0x14213a060
unsigned __int64 Texture::GetBytes(int* memRegion) const
{
    if (memRegion)
        *memRegion = 1;
    unsigned long w = ImgSizeW;
    unsigned long h = ImgSizeH;
    ImageFormat fmt = GetFormat();
    unsigned int base = fmt & 0xfff;
    if (base == 0x32)
        return Blocks(w) * Blocks(h) * 8;
    if (base - 0x33 > 2 && base - 0x40 > 1)
        return ImageData::GetFormatPitch(fmt, w, 0) * h;
    return Blocks(w) * Blocks(h) * 16;
}

}
}
}   // namespace f4m_14213a060

// @f4 0x14213a180
namespace f4m_14213a180 {
struct Obj_14213a180
{
    char pad[40];
    int f;
    int FUN_14213a180();
};

int Obj_14213a180::FUN_14213a180()
{
    return f;
}
}   // namespace f4m_14213a180

// @f4 0x14213a190
namespace f4m_14213a190 {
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
};


void FUN_14213a190(Object* apArg1)
{
    apArg1->m28->vf4();
}
}   // namespace f4m_14213a190

// @f4 0x14213a1a0
namespace f4m_14213a1a0 {
struct Obj_14213a1a0
{
    char pad[40];
    int f;
    int FUN_14213a1a0();
};

int Obj_14213a1a0::FUN_14213a1a0()
{
    return f;
}
}   // namespace f4m_14213a1a0

// @f4 0x14213a1b0
namespace f4m_14213a1b0 {
// src: PC_PDB_2019 0x14213a1b0
unsigned int fn_14213a1b0(int fmt) {
    switch (fmt & 0xfff) {
    case 1:
    case 2:
    case 51:
    case 52:
    case 53:
        return 32;
    case 3:
    case 4:
        return 24;
    case 50:
        return 16;
    case 9:
    case 100:
    case 200:
    case 201:
        return 8;
    case 56:
    case 57:
        return 2;
    case 54:
    case 55:
    case 58:
        return 4;
    default:
        return 0;
    }
}
}   // namespace f4m_14213a1b0

// @f4 0x14213a2f0
namespace f4m_14213a2f0 {
typedef uint64_t (*Callback0R)(void);

uint32_t FUN_14213a2f0(int64_t *argument1)
{
  uint32_t value1;

  value1 = (uint32_t)(((Callback0R)(*(uint64_t *)(*argument1 + 0x20)))());
  return value1 & 0xffefffff;
}
}   // namespace f4m_14213a2f0

// @f4 0x14213a320
namespace f4m_14213a320 {
// src: PC_PDB_2019 0x14213a320
unsigned long long fn_14213a320(int fmt, unsigned int width) {
    switch (fmt & 0xfff) {
    case 9:
    case 61:
    case 64:
    case 100:
    case 200:
    case 201:
        return width;
    case 1:
    case 2:
        return width * 4;
    case 3:
    case 4:
        return (width + 1) * 3 & ~3U;
    case 50:
        return (unsigned int)(((width + 3) >> 2) * 8);
    case 51:
    case 52:
    case 53:
        return (unsigned int)(((width + 3) >> 2) * 16);
    case 56:
    case 57:
        return width >> 2;
    case 54:
    case 55:
    case 58:
    case 60:
    case 62:
    case 63:
        return width >> 1;
    default:
        return 0;
    }
}
}   // namespace f4m_14213a320

// @f4 0x14213a480
namespace f4m_14213a480 {
// src: PC_PDB_2019 0x14213a480
// Number of image planes for a Scaleform render format.

unsigned int FUN_14213a480(unsigned int fmt)
{
    switch (fmt & 0x0fff)
    {
    case 0:
        return 0;
    case 0xc8:
        return 3;
    case 0xc9:
        return 4;
    default:
        return 1;
    }
}
}   // namespace f4m_14213a480

// @f4 0x14213a4b0
namespace f4m_14213a4b0 {
namespace Scaleform { namespace Render
{
    typedef unsigned long UInt32;

    class Palette;
    class ImagePlane;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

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

    enum ImageFormat
    {
        Image_None = 0,
        Image_Y8_U2_V2 = 200,
        Image_Y8_U2_V2_A8 = 201,
        ImageFormat_Mask = 0xFFF
    };

    class ImageData
    {
    public:
        static ImageSize GetFormatPlaneSize(ImageFormat fmt, const ImageSize& sz, unsigned plane);
    };

    // The U and V planes of the YUV formats are half size in each direction.
    // src: PC_PDB_2019 0x14213a4b0
    ImageSize ImageData::GetFormatPlaneSize(ImageFormat fmt, const ImageSize& sz, unsigned plane)
    {
        switch (fmt & ImageFormat_Mask)
        {
        case Image_Y8_U2_V2:
        case Image_Y8_U2_V2_A8:
            if ((plane == 1) || (plane == 2))
                return ImageSize(sz.Width / 2, sz.Height / 2);
        default:
            break;
        }
        return sz;
    }
} }
}   // namespace f4m_14213a4b0

// @f4 0x14213a4f0
namespace f4m_14213a4f0 {
namespace Scaleform
{
namespace Render
{

enum ImageFormat
{
    ImageFormat_None = 0,
    ImageFormat_Invalid = 0x31,
    ImageFormat_A8R8G8B8 = 0x32,
    ImageFormat_Count
};

class ImageData
{
public:
    static unsigned __int64 GetFormatScanlineCount(ImageFormat fmt, unsigned long height, unsigned int plane);
};

// src: PC_PDB_2019 0x14213a4f0
unsigned __int64 ImageData::GetFormatScanlineCount(ImageFormat fmt, unsigned long height, unsigned int plane)
{
    switch (fmt & 0xfff)
    {
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
        return static_cast<unsigned __int64>(height + 3) >> 2;
    default:
        return height;
    }
}

}
}
}   // namespace f4m_14213a4f0

// @f4 0x14213a510
namespace f4m_14213a510 {
// Fixed result: always reports four.
int FUN_14213a510()
{
    return 4;
}
}   // namespace f4m_14213a510

// @f4 0x14213a520
namespace f4m_14213a520 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};


int FUN_14213a520(Object* apArg1)
{
    return apArg1->m10->m4;
}
}   // namespace f4m_14213a520

// @f4 0x14213a530
namespace f4m_14213a530 {
// src: PC_PDB_2019 0x14213a530
// Scaleform::Render::RawImage::GetImageData

namespace Scaleform { namespace Render {

class ImageData
{
public:
    ImageData& operator=(const ImageData& other);
};

class Image
{
private:
    unsigned char m_state[0x28];    // 0x00, state of the base image
};

class RawImage : public Image
{
public:
    bool GetImageData(ImageData* pdata);

private:
    ImageData Data;                 // 0x28
};

} } // namespace Scaleform::Render

bool Scaleform::Render::RawImage::GetImageData(Scaleform::Render::ImageData* pdata)
{
    *pdata = Data;
    return true;
}
}   // namespace f4m_14213a530

// @f4 0x14213a550
namespace f4m_14213a550 {
extern int DAT_14657d408;
extern unsigned char DAT_142ebb2c8[];
extern void* DAT_14657d400;
void FUN_142936bcc(void (*)());
void FUN_142c016b0();

void* FUN_14213a550()
{
    if ((DAT_14657d408 & 1) == 0)
    {
        DAT_14657d408 = DAT_14657d408 | 1;
        DAT_14657d400 = DAT_142ebb2c8;
        FUN_142936bcc(FUN_142c016b0);
    }
    return &DAT_14657d400;
}
}   // namespace f4m_14213a550

// @f4 0x14213a590
namespace f4m_14213a590 {
namespace Scaleform {
namespace Render {

class ImageBase {
public:
    enum ImageType {
        ImageType_None = 0,
        ImageType_Image = 1,
        ImageType_Texture = 2,
        ImageType_Depth = 3
    };
};

class Image : public ImageBase {
public:
    virtual ImageBase::ImageType GetImageType() const = 0;
};

class TextureImage : public Image {
public:
    virtual ImageBase::ImageType GetImageType() const;
};

// src: PC_PDB_2019 0x14213a590
Scaleform::Render::ImageBase::ImageType Scaleform::Render::TextureImage::GetImageType() const {
    return ImageType_Texture;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14213a590

// @f4 0x14213a5a0
namespace f4m_14213a5a0 {
namespace Scaleform
{
namespace Render
{

class ImageBase
{
public:
    enum ImageType
    {
        ImageType_None = 0,
        ImageType_Image,
        ImageType_SubImage,
        ImageType_Texture,
        ImageType_Aliased,
        ImageType_External
    };
};

class Image
{
};

class SubImage : public Image
{
public:
    virtual ImageBase::ImageType GetImageType() const;
};

// src: PC_PDB_2019 0x14213a5a0
ImageBase::ImageType SubImage::GetImageType() const
{
    return ImageBase::ImageType_External;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14213a5a0

// @f4 0x14213a5b0
namespace f4m_14213a5b0 {
// Fixed result: always reports four.
int FUN_14213a5b0()
{
    return 4;
}
}   // namespace f4m_14213a5b0

// @f4 0x14213a5c0
namespace f4m_14213a5c0 {
struct Quat_14213a5c0
{
    float x;
    float y;
    float z;
    float w;
};

struct Transform_14213a5c0
{
    Quat_14213a5c0 rotate;
    float translateX;
    float translateY;
    float translateZ;
    float scale;
};

struct Node_14213a5c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Transform_14213a5c0* transform;   
};

void FUN_1420b1650(Transform_14213a5c0* out);

void FUN_14213a5c0(Node_14213a5c0* node, Transform_14213a5c0* out)
{
    Transform_14213a5c0* transform = node->transform;
    if (transform != 0)
    {
        *out = *transform;
        FUN_1420b1650(out);
        return;
    }

    out->rotate.x = 1.0f;
    out->rotate.y = 0.0f;
    out->rotate.z = 0.0f;
    out->rotate.w = 0.0f;
    out->translateX = 0.0f;
    out->translateY = 1.0f;
    out->translateZ = 0.0f;
    out->scale = 0.0f;
}
}   // namespace f4m_14213a5c0

// @f4 0x14213a630
namespace f4m_14213a630 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};


bool FUN_14213a630(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        apArg2->m0 = apArg1->m20->m0;
        apArg2->m4 = value->m4;
        apArg2->m8 = value->m8;
        apArg2->mc = value->mc;
        apArg2->m10 = value->m10;
        apArg2->m14 = value->m14;
        apArg2->m18 = value->m18;
        apArg2->m1c = value->m1c;
    }
    return (apArg1->m20 != 0);
}
}   // namespace f4m_14213a630

// @f4 0x14213a680
namespace f4m_14213a680 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct SubImage;
struct Object2;
struct Object3;
struct Object4;

struct SubImage
{
    unsigned char GetMatrixInverse(Object4* mat) const;
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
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
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual unsigned char vf16(void*);
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object4
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};

void* FUN_1421ad690(void*, void*);

// src: PC_PDB_2019 0x14213a680
unsigned char SubImage::GetMatrixInverse(Object4* mat) const
{
    unsigned char result = this->m28->vf16(mat);
    if (result == 0)
    {
        if (this->m20 == 0)
        {
            return result;
        }
        Object3* value2 = this->m20;
        mat->m0 = this->m20->m0;
        mat->m4 = value2->m4;
        mat->m8 = value2->m8;
        mat->mc = value2->mc;
        mat->m10 = value2->m10;
        mat->m14 = value2->m14;
        mat->m18 = value2->m18;
        mat->m1c = value2->m1c;
    }
    if (this->m20 != 0 && result != 0)
    {
        FUN_1421ad690(mat, this->m20);
    }
    return 1;
}
}   // namespace f4m_14213a680

// @f4 0x14213a720
namespace f4m_14213a720 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned short UInt16;
    typedef size_t UPInt;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    namespace Alg
    {
        template<class T>
        inline const T Max(const T a, const T b) { return (a > b) ? a : b; }
    }

    template<class T>
    class Size
    {
    public:
        Size(T w, T h) : Width(w), Height(h) {}

        T Width, Height;
    };

    namespace Render
    {
        typedef Size<unsigned> ImageSize;

        enum ImageFormat
        {
            Image_None = 0,
            Image_DXT1 = 50,
            Image_DXT3 = 51,
            Image_DXT5 = 53,  // 51..53: 16-byte blocks
            Image_BC_First16 = 64,  // 64..65: 16-byte blocks too
            Image_BC_Last16 = 65,
            Image_Y8_U2_V2 = 200,
            Image_Y8_U2_V2_A8 = 201,
            ImageFormat_Mask = 0xfff
        };

        class Palette;

        struct ImagePlane
        {
            void GetMipLevel(ImageFormat format, unsigned level, ImagePlane* p, unsigned plane = 0) const;

            ImageSize GetSize() const { return ImageSize(Width, Height); }

            void SetNextMipSize()
            {
                Width = Alg::Max(1u, (unsigned)Width / 2);
                Height = Alg::Max(1u, (unsigned)Height / 2);
            }

            ImagePlane& operator=(const ImagePlane& src)
            {
                Width = src.Width;
                Height = src.Height;
                Pitch = src.Pitch;
                DataSize = src.DataSize;
                pData = src.pData;
                return *this;
            }

            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            UByte* pData;
        };

        class ImageData
        {
        public:
            static unsigned GetFormatPlaneCount(ImageFormat fmt)
            {
                switch (fmt & ImageFormat_Mask)
                {
                case Image_None:
                    return 0;
                case Image_Y8_U2_V2:
                    return 3;
                case Image_Y8_U2_V2_A8:
                    return 4;
                default:
                    return 1;
                }
            }

            ImageFormat GetFormat() const { return Format; }

            static __declspec(noalias) UPInt GetFormatPitch(ImageFormat fmt, unsigned long width, unsigned plane = 0);

            static UPInt GetMipLevelSize(ImageFormat format, const ImageSize& sz, unsigned plane = 0)
            {
                unsigned fmt = format & ImageFormat_Mask;
                if (fmt == Image_DXT1)
                    return Alg::Max(1u, (sz.Width + 3) / 4) * Alg::Max(1u, (sz.Height + 3) / 4) * 8;
                if ((fmt >= Image_DXT3 && fmt <= Image_DXT5) || (fmt >= Image_BC_First16 && fmt <= Image_BC_Last16))
                    return Alg::Max(1u, (sz.Width + 3) / 4) * Alg::Max(1u, (sz.Height + 3) / 4) * 16;
                return GetFormatPitch(format, sz.Width, plane) * sz.Height;
            }

            void GetMipLevelPlane(unsigned mipLevel, unsigned plane, ImagePlane* pplane) const;

            ImageFormat Format;
            unsigned Use;
            UByte Flags;
            UByte LevelCount;
            UInt16 RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };
    }
}

// Describes mip level `level` of this plane: steps the data pointer past each larger level, halving the size.
// src: PC_PDB_2019 0x14213a720
void Scaleform::Render::ImagePlane::GetMipLevel(ImageFormat format, unsigned level, ImagePlane* p, unsigned plane) const
{
    *p = *this;
    UPInt offset = 0;
    for (unsigned i = level; i > 0; i--)
    {
        UPInt levelSize = ImageData::GetMipLevelSize(format, p->GetSize(), plane);
        p->pData += levelSize;
        p->SetNextMipSize();
        p->Pitch = ImageData::GetFormatPitch(format, p->Width, plane);
        offset += levelSize;
    }
    p->DataSize = DataSize - offset;
}
}   // namespace f4m_14213a720

// @f4 0x14213a8b0
namespace f4m_14213a8b0 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned short UInt16;
    typedef size_t UPInt;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    namespace Render
    {
        enum ImageFormat
        {
            Image_None = 0,
            Image_Y8_U2_V2 = 200,
            Image_Y8_U2_V2_A8 = 201,
            ImageFormat_Mask = 0xfff
        };

        class Palette;

        struct ImagePlane
        {
            void GetMipLevel(ImageFormat format, unsigned level, ImagePlane* p, unsigned plane = 0) const;

            ImagePlane& operator=(const ImagePlane& src)
            {
                Width = src.Width;
                Height = src.Height;
                Pitch = src.Pitch;
                DataSize = src.DataSize;
                pData = src.pData;
                return *this;
            }

            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            UByte* pData;
        };

        class ImageData
        {
        public:
            static unsigned GetFormatPlaneCount(ImageFormat fmt)
            {
                switch (fmt & ImageFormat_Mask)
                {
                case Image_None:
                    return 0;
                case Image_Y8_U2_V2:
                    return 3;
                case Image_Y8_U2_V2_A8:
                    return 4;
                default:
                    return 1;
                }
            }

            ImageFormat GetFormat() const { return Format; }

            void GetMipLevelPlane(unsigned mipLevel, unsigned plane, ImagePlane* pplane) const;

            ImageFormat Format;
            unsigned Use;
            UByte Flags;
            UByte LevelCount;
            UInt16 RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };
    }
}

// Returns plane `plane` of mip level mipLevel: stored directly when the image keeps one plane per level, otherwise
// computed from the level-0 plane.
// src: PC_PDB_2019 0x14213a8b0
void Scaleform::Render::ImageData::GetMipLevelPlane(unsigned mipLevel, unsigned plane, ImagePlane* pplane) const
{
    unsigned formatPlaneCount = GetFormatPlaneCount(GetFormat());
    unsigned planeIndex = mipLevel * formatPlaneCount + plane;

    if (planeIndex < RawPlaneCount)
    {
        *pplane = pPlanes[planeIndex];
    }
    else
    {
        unsigned rawPlane = planeIndex % RawPlaneCount;
        pPlanes[rawPlane].GetMipLevel(GetFormat(), planeIndex / RawPlaneCount, pplane, rawPlane);
    }
}
}   // namespace f4m_14213a8b0

// @f4 0x14213a950
namespace f4m_14213a950 {
namespace Scaleform
{
    typedef size_t UPInt;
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
            T Width;
            T Height;
        };

        typedef Size<UInt32> ImageSize;

        enum ImageFormat
        {
            Image_DXT1 = 50,
            Image_DXT3 = 51,
            Image_DXT5 = 52,
            Image_BC4 = 53,
            Image_BC6 = 64,
            Image_BC7 = 65,
            ImageFormat_Mask = 0xFFF
        };

        class ImageData
        {
        public:
            static UPInt GetFormatPitch(ImageFormat format, UInt32 width, unsigned plane);
            static UPInt GetMipLevelSize(ImageFormat format, const ImageSize& sz, unsigned plane);
        };

        // Block-compressed formats store 4x4 blocks of 8 (DXT1) or 16 bytes.
        // src: PC_PDB_2019 0x14213a950
        UPInt ImageData::GetMipLevelSize(ImageFormat format, const ImageSize& sz, unsigned plane)
        {
            const unsigned fmt = format & ImageFormat_Mask;
            if (fmt == Image_DXT1)
                return Alg::Max<UInt32>((sz.Width + 3) / 4, 1) * Alg::Max<UInt32>((sz.Height + 3) / 4, 1) * 8;
            else if (fmt == Image_DXT3 || fmt == Image_DXT5 || fmt == Image_BC4 || fmt == Image_BC6 || fmt == Image_BC7)
                return Alg::Max<UInt32>((sz.Width + 3) / 4, 1) * Alg::Max<UInt32>((sz.Height + 3) / 4, 1) * 16;
            return GetFormatPitch(format, sz.Width, plane) * sz.Height;
        }
    }
}
}   // namespace f4m_14213a950

// @f4 0x14213a9f0
namespace f4m_14213a9f0 {
namespace Scaleform {
namespace Render {

enum ImageFormat { Image_None = 0 };

template <class T>
class Size
{
public:
    T Width, Height;
};

class ImageData
{
public:
    static unsigned __int64 GetFormatPitch(ImageFormat format, unsigned long width, unsigned int plane);
    static unsigned __int64 GetMipLevelsSize(ImageFormat format, const Size<unsigned long>& sz, unsigned int levels, unsigned int plane);
};

inline unsigned int MaxOne(unsigned int v) { return 1 > v ? 1 : v; }

// src: PC_PDB_2019 0x14213a9f0
unsigned __int64 ImageData::GetMipLevelsSize(ImageFormat format, const Size<unsigned long>& sz, unsigned int levels, unsigned int plane)
{
    unsigned __int64 size = 0;
    unsigned int w = sz.Width;
    unsigned int h = sz.Height;
    for (; levels; --levels)
    {
        unsigned __int64 delta;
        unsigned int fmt = format & 0xfff;
        if (fmt == 0x32)
            delta = (MaxOne((h + 3) / 4) * MaxOne((w + 3) / 4)) * 8;
        else if (fmt - 0x33 <= 2 || fmt - 0x40 <= 1)
            delta = (MaxOne((w + 3) / 4) * MaxOne((h + 3) / 4)) * 16;
        else
            delta = GetFormatPitch(format, w, plane) * h;
        size += delta;
        w = MaxOne(w >> 1);
        h = MaxOne(h >> 1);
    }
    return size;
}

}
}
}   // namespace f4m_14213a9f0

// @f4 0x14213aae0
namespace f4m_14213aae0 {
namespace Scaleform {
namespace Render {

struct ImageData
{
    unsigned short Width;
    unsigned short Height;
    unsigned int Pitch;
    unsigned char Format;
    unsigned char MipCount;
};

class Image
{
    unsigned char _base[40];
};

class RawImage : public Image
{
public:
    ImageData Data;

    // src: PC_PDB_2019 0x14213aae0
    unsigned int GetMipmapCount() const;
};

unsigned int RawImage::GetMipmapCount() const
{
    return Data.MipCount;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14213aae0

// @f4 0x14213aaf0
namespace f4m_14213aaf0 {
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
};


void FUN_14213aaf0(Object* apArg1)
{
    apArg1->m28->vf7();
}
}   // namespace f4m_14213aaf0

// @f4 0x14213ab00
namespace f4m_14213ab00 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

class Texture
{
public:
    unsigned int FUN_14213ab00() const;

    uint8_t unknown000[0x3c];
    uint8_t mipmapCount;
    uint8_t unknown03d;
    uint8_t flags;
};

unsigned int Texture::FUN_14213ab00() const
{
    if (flags & 2)
        return 1;
    return mipmapCount;
}

} }
}   // namespace f4m_14213ab00

// @f4 0x14213ab20
namespace f4m_14213ab20 {
namespace Scaleform {

template <class T>
class AtomicPtr {
public:
    T* volatile Value;

    operator T*() const { return Value; }
    T* operator->() const { return Value; }
};

namespace Render {

class Texture {
public:
    uint8_t pad00[0x3C];
    uint8_t MipLevels;
    uint8_t pad3D;
    uint8_t TextureFlags;

    unsigned int GetMipmapCount() const {
        return (TextureFlags & 2) ? 1 : MipLevels;
    }
};

class Image {
public:
    virtual ~Image();
    uint8_t pad08[0x08];
    AtomicPtr<Texture> pTexture;
};

class TextureImage : public Image {
public:
    virtual unsigned int GetMipmapCount() const;
};

// src: PC_PDB_2019 0x14213ab20
unsigned int TextureImage::GetMipmapCount() const {
    if (pTexture) {
        return pTexture->GetMipmapCount();
    }
    return 1;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14213ab20

// @f4 0x14213ab40
namespace f4m_14213ab40 {
extern void FUN_14213ab90(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t * FUN_14213ab40(int64_t argument1,uint32_t *argument2,uint32_t argument3,uint32_t argument4)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x10);
  if ((argument3 < *value1) && (argument4 < value1[1])) {
    FUN_14213ab90((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(*(int64_t *)(value1 + 2) * (uint64_t)argument4 + *(int64_t *)(value1 + 6)), (uint32_t)(argument3));
    return argument2;
  }
  *argument2 = 0;
  return argument2;
}
}   // namespace f4m_14213ab40

// @f4 0x14213ab90
namespace f4m_14213ab90 {
// src: PC_PDB_2019 0x14213ab90 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, enum values)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enum values)
        enum ImageFormat
        {
            Image_R8G8B8A8 = 1,
            Image_B8G8R8A8 = 2,
            Image_R8G8B8 = 3,
            Image_B8G8R8 = 4,
            Image_A8 = 9,
            Image_PS3_A8R8G8B8 = 0x3001,
            ImageFormat_Convertible = 0x100000
        };

        // src: PDB 1.10.155 (members, constructors, SetRGBA, SetColor)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            Color(const Color& c) : Channels(c.Channels) {}

            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }
            void SetColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { SetRGBA(r, g, b, a); }

            Rgb32 Channels;
        };

        // src: PDB 1.10.155 (member, GetFormatNoConv, GetPixelInScanline)
        class ImageData
        {
        public:
            ImageFormat GetFormatNoConv() const { return (ImageFormat)(Format & ~ImageFormat_Convertible); }

            Color GetPixelInScanline(const unsigned char* pline, unsigned int x) const;

            ImageFormat Format;
        };

        Color ImageData::GetPixelInScanline(const unsigned char* pline, unsigned int x) const
        {
            // four bytes per pixel, channel order by format
            Color color;
            switch (GetFormatNoConv())
            {
            case Image_B8G8R8A8:
                color.SetColor(*(pline + x * 4 + 2), *(pline + x * 4 + 1), *(pline + x * 4 + 0), *(pline + x * 4 + 3));
                break;
            case Image_R8G8B8A8:
                color.SetColor(*(pline + x * 4 + 0), *(pline + x * 4 + 1), *(pline + x * 4 + 2), *(pline + x * 4 + 3));
                break;
            case Image_R8G8B8:
                color.SetColor(*(pline + x * 4 + 0), *(pline + x * 4 + 1), *(pline + x * 4 + 2), 0xFF);
                break;
            case Image_B8G8R8:
                color.SetColor(*(pline + x * 4 + 2), *(pline + x * 4 + 1), *(pline + x * 4 + 0), 0xFF);
                // no break here: this format goes on into the alpha-only case, as in the game
            case Image_A8:
                color.SetColor(0xFF, 0xFF, 0xFF, *(pline + x * 4 + 0));
                break;
            case Image_PS3_A8R8G8B8:
                color.SetColor(*(pline + x * 4 + 1), *(pline + x * 4 + 2), *(pline + x * 4 + 3), *(pline + x * 4 + 0));
                break;
            default:
                break;
            }
            return color;
        }
    }
}
}   // namespace f4m_14213ab90

// @f4 0x14213acd0
namespace f4m_14213acd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};

void FUN_14213ab90(void*, void*, void*);

void* FUN_14213acd0(void* apArg1, void* apArg2, Object* apArg3)
{
    FUN_14213ab90(apArg3->m10, apArg2, apArg3->m8);
    return apArg2;
}
}   // namespace f4m_14213acd0

// @f4 0x14213acf0
namespace f4m_14213acf0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

enum ImageFormat {
    ImageFormat_Unknown = 0
};

struct ImagePlane {
    uint32_t unknown000;
    uint32_t unknown004;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;

    void GetMipLevel(ImageFormat format, unsigned int level, ImagePlane* outPlane, unsigned int index) const;
};

struct ImageData {
    ImageFormat format;
    uint8_t unknown004[0x6];
    uint16_t count;
    uint8_t unknown00c[0x4];
    ImagePlane* planes;
};

}
}

void FUN_14213acf0(const Scaleform::Render::ImageData* image, unsigned int index, Scaleform::Render::ImagePlane* outPlane)
{
    if (index < image->count) {
        const Scaleform::Render::ImagePlane* source = &image->planes[index];
        outPlane->unknown000 = source->unknown000;
        outPlane->unknown004 = source->unknown004;
        outPlane->unknown008 = source->unknown008;
        outPlane->unknown010 = source->unknown010;
        outPlane->unknown018 = source->unknown018;
    } else {
        unsigned int level = index / image->count;
        unsigned int planeIndex = index % image->count;
        image->planes[planeIndex].GetMipLevel(image->format, level, outPlane, planeIndex);
    }
}
}   // namespace f4m_14213acf0

// @f4 0x14213ad60
namespace f4m_14213ad60 {
struct Dims_14213ad60
{
    uint64_t unk00;
    uint8_t flags;   
    uint8_t count;   
    uint16_t size;   
};

int FUN_14213ad60(const Dims_14213ad60* dims)
{
    int count;
    if ((dims->flags & 1) != 0)
        count = dims->count;
    else
        count = 1;

    int size = dims->size;
    return size * count;
}
}   // namespace f4m_14213ad60

// @f4 0x14213ad80
namespace f4m_14213ad80 {
struct Table_14213ad80
{
    uint64_t unk00;
    uint64_t unk08;
    void* entries;
};

void* FUN_14213ad80(Table_14213ad80* table, uint32_t index)
{
    return (uint8_t*)table->entries + (uint64_t)index * 32;
}
}   // namespace f4m_14213ad80

// @f4 0x14213ad90
namespace f4m_14213ad90 {
struct Table_14213ad90
{
    uint64_t unk00;
    uint64_t unk08;
    void* entries;
};

void* FUN_14213ad90(Table_14213ad90* table, uint32_t index)
{
    return (uint8_t*)table->entries + (uint64_t)index * 32;
}
}   // namespace f4m_14213ad90

// @f4 0x14213ada0
namespace f4m_14213ada0 {
struct Obj_14213ada0
{
    void* f;
    void* FUN_14213ada0();
};

void* Obj_14213ada0::FUN_14213ada0()
{
    return f;
}
}   // namespace f4m_14213ada0

// @f4 0x14213adb0
namespace f4m_14213adb0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};


Object2* FUN_14213adb0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m30;
    apArg2->m4 = apArg1->m34;
    apArg2->m8 = apArg1->m38;
    apArg2->mc = apArg1->m3c;
    return apArg2;
}
}   // namespace f4m_14213adb0

// @f4 0x14213add0
namespace f4m_14213add0 {
namespace Scaleform { namespace Render {

enum ImageFormat { Image_None = 0 };

// One plane of image pixels.
struct ImagePlane {
    const uint8_t* GetScanline(unsigned y) const { return pData + Pitch * y; }

    unsigned Width;
    unsigned Height;
    size_t Pitch;       // 0x08
    size_t DataSize;    // 0x10
    uint8_t* pData;     // 0x18
};

class Palette;

// The pixels of an image, as one or more planes.
class ImageData {
public:
    const uint8_t* GetScanline(unsigned y) const;

    ImageFormat Format;
    unsigned Use;
    uint8_t Flags;
    uint8_t LevelCount;
    uint16_t RawPlaneCount;
    ImagePlane* pPlanes;    // 0x10
    Palette* pPalette;      // 0x18
    ImagePlane Plane0;      // 0x20
};

// src: PC_PDB_2019 0x14213add0
const uint8_t* ImageData::GetScanline(unsigned y) const
{
    return pPlanes[0].GetScanline(y);
}

} }
}   // namespace f4m_14213add0

// @f4 0x14213adf0
namespace f4m_14213adf0 {
int64_t FUN_14213adf0(int64_t argument1,uint32_t argument2)
{
  return *(int64_t *)(*(int64_t *)(argument1 + 0x10) + 8) * (uint64_t)argument2 +
         *(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x18);
}
}   // namespace f4m_14213adf0

// @f4 0x14213ae10
namespace f4m_14213ae10 {
struct Object_14213ae10 {
    uint64_t unk00;
    uint64_t stride;
    uint64_t unk10;
    uint8_t* base;
};

uint8_t* FUN_14213ae10(Object_14213ae10* self, uint32_t index) {
    return self->base + self->stride * index;
}
}   // namespace f4m_14213ae10

// @f4 0x14213ae20
namespace f4m_14213ae20 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213ae20();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213ae20()
{
    return form;
}
}   // namespace f4m_14213ae20

// @f4 0x14213ae30
namespace f4m_14213ae30 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213ae30();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213ae30()
{
    return form;
}
}   // namespace f4m_14213ae30

// @f4 0x14213ae40
namespace f4m_14213ae40 {
struct FUN_14213ae40_Point
{
    int32_t x;
    int32_t y;
    int32_t endX;
    int32_t endY;
};

FUN_14213ae40_Point& FUN_14213ae40(const FUN_14213ae40_Point* source, FUN_14213ae40_Point* result)
{
    result->x = source->endX - source->x;
    result->y = source->endY - source->y;
    return *result;
}
}   // namespace f4m_14213ae40

// @f4 0x14213ae60
namespace f4m_14213ae60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
};


Object3* FUN_14213ae60(Object* apArg1, Object3* apArg2)
{
    Object2* value = apArg1->m10;
    apArg2->m0 = apArg1->m10->m0;
    apArg2->m4 = value->m4;
    return apArg2;
}
}   // namespace f4m_14213ae60

// @f4 0x14213ae80
namespace f4m_14213ae80 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};


Object2* FUN_14213ae80(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m0;
    apArg2->m4 = apArg1->m4;
    return apArg2;
}
}   // namespace f4m_14213ae80

// @f4 0x14213ae90
namespace f4m_14213ae90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
};


Object3* FUN_14213ae90(Object* apArg1, Object3* apArg2)
{
    Object2* value = apArg1->m38;
    apArg2->m0 = apArg1->m38->m0;
    apArg2->m4 = value->m4;
    return apArg2;
}
}   // namespace f4m_14213ae90

// @f4 0x14213aeb0
namespace f4m_14213aeb0 {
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
    virtual void vf5(void*);
};


void* FUN_14213aeb0(Object* apArg1, void* apArg2)
{
    apArg1->m28->vf5(apArg2);
    return apArg2;
}
}   // namespace f4m_14213aeb0

// @f4 0x14213aee0
namespace f4m_14213aee0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x2c];
    int m2c; // +0x2c
    int m30; // +0x30
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};


Object2* FUN_14213aee0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m2c;
    apArg2->m4 = apArg1->m30;
    return apArg2;
}
}   // namespace f4m_14213aee0

// @f4 0x14213aef0
namespace f4m_14213aef0 {
namespace Scaleform
{
namespace Render
{
    class TextureManager;
    class ImageBase;
    class ImageUpdateSync;
    class ImageHeap;
    class Matrix2F;

    struct ImageSize
    {
        unsigned long Width;
        unsigned long Height;

        ImageSize(unsigned long width, unsigned long height) : Width(width), Height(height) {}
        ImageSize(const ImageSize& size) : Width(size.Width), Height(size.Height) {}
    };

    struct ImagePlane
    {
        unsigned long Width;
        unsigned long Height;
        size_t Pitch;
        size_t DataSize;
        unsigned char* pData;
    };

    struct ImageData
    {
        unsigned int Format;
        unsigned int Use;
        unsigned char Flags;
        unsigned char LevelCount;
        uint16_t RawPlaneCount;
        ImagePlane* pPlanes;

        ImageSize GetSize() const
        {
            return ImageSize(pPlanes[0].Width, pPlanes[0].Height);
        }
    };

    struct TextureManagerLocks
    {
        const void* dispatch;
        long refCount;
        TextureManager* pManager;
    };

    struct Texture
    {
        const void* dispatch;
        long refCount;
        Texture* pPrev;
        Texture* pNext;
        TextureManagerLocks* pManagerLocks;

        TextureManager* GetManager() const
        {
            TextureManagerLocks* locks = pManagerLocks;
            return locks ? locks->pManager : 0;
        }
    };

    class ImageBase
    {
    public:
        virtual ~ImageBase();

    private:
        long refCount;
    };

    class Image : public ImageBase
    {
    protected:
        Texture* volatile pTexture;
        ImageUpdateSync* pUpdateSync;
        Matrix2F* pInverseMatrix;
    };

    class TextureManager
    {
    public:
        virtual ~TextureManager();
        virtual Texture* CreateTexture(unsigned int format, unsigned char mipLevels,
                                       const ImageSize& size, unsigned int use, ImageBase* image,
                                       ImageHeap* heap);
    };

    class RawImage : public Image
    {
        ImageData Data;

    public:
        Texture* FUN_14213aef0(TextureManager* pmanager);
    };
}
}

Scaleform::Render::Texture* Scaleform::Render::RawImage::FUN_14213aef0(TextureManager* pmanager)
{
    if (pTexture && pTexture->GetManager() == pmanager)
        return pTexture;
    if (!pmanager)
        return 0;

    pTexture = 0;
    Texture* texture = pmanager->CreateTexture(Data.Format, (&Data.LevelCount)[0], Data.GetSize(),
                                               Data.Use & ~0xc0u, this, 0);
    pTexture = texture;
    return texture;
}
}   // namespace f4m_14213aef0

// @f4 0x14213af90
namespace f4m_14213af90 {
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
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
};


void FUN_14213af90(Object* apArg1)
{
    apArg1->m28->vf21();
}
}   // namespace f4m_14213af90

// @f4 0x14213afa0
namespace f4m_14213afa0 {
// src: PC_PDB_2019 0x14213afa0
namespace Scaleform {
namespace Render {

class TextureCache;

class TextureManager {
public:
    TextureCache* GetTextureCache() const;
private:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    TextureCache* pTextureCache;
};

TextureCache* TextureManager::GetTextureCache() const {
    return pTextureCache;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14213afa0

// @f4 0x14213afb0
namespace f4m_14213afb0 {
struct Inner_14213afb0
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;   
};

struct Outer_14213afb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Inner_14213afb0* unk20;   
};

void* FUN_14213afb0(Outer_14213afb0* obj)
{
    Inner_14213afb0* inner = obj->unk20;
    if (inner != 0)
        return inner->unk10;
    return inner;
}
}   // namespace f4m_14213afb0
