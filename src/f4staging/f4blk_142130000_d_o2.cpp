// src/f4staging/f4blk_142130000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14213d470
namespace f4m_14213d470 {
// src: Scaleform GFx 4.3.28, Render/Render_Image.cpp, ImageData::Write
// src: PC_PDB_2019 0x14213d470

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef int SInt32;
typedef size_t UPInt;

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

    void PWrite32(UInt32 v) { Write((UByte*)&v, 4); }
    void PWrite16(UInt16 v) { Write((UByte*)&v, 2); }
    void PWrite8(UInt8 v) { Write((UByte*)&v, 1); }

    inline void WriteUByte(UByte v) { PWrite8((UInt8)v); }
    inline void WriteUInt16(UInt16 v) { PWrite16((UInt16)v); }
    inline void WriteUInt32(UInt32 v) { PWrite32((UInt32)v); }
    inline void WriteSInt32(SInt32 v) { PWrite32((UInt32)v); }
};

namespace Render {

typedef int ImageFormat;

struct Color
{
    UInt32 Raw;
    UInt32 ToColor32() const { return Raw; }
};

class Palette
{
    mutable int RefCount;
protected:
    UInt16 ColorCount;
    bool HasAlphaFlag;
    Color Colors[1];

public:
    bool HasAlpha() const { return HasAlphaFlag; }
    unsigned GetColorCount() const { return ColorCount; }
    const Color& operator[] (unsigned i) const { return Colors[i]; }
};

struct ImagePlane
{
    UInt32 Width, Height;
    UPInt Pitch;
    UPInt DataSize;
    UByte* pData;
};

template<class T>
class Ptr
{
public:
    T* operator -> () const { return pObject; }
    operator T* () const { return pObject; }
    T* pObject;
};

class ImageData
{
public:
    void Write(File& file, UInt32 version) const;

    ImageFormat Format;
    unsigned Use;
    UByte Flags;
    UByte LevelCount;
    UInt16 RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;

private:
    ImagePlane Plane0;
};

void ImageData::Write(File& file, UInt32 version) const
{
    file.WriteSInt32(Format);
    file.WriteUInt32(Use);
    file.WriteUByte(Flags);
    file.WriteUByte(LevelCount);
    file.WriteUInt16(RawPlaneCount);
    for (UInt16 i = 0; i < RawPlaneCount; ++i)
    {
        file.WriteUInt32(pPlanes[i].Width);
        file.WriteUInt32(pPlanes[i].Height);
        file.WriteUInt32((UInt32)pPlanes[i].Pitch);
        file.WriteUInt32((UInt32)pPlanes[i].DataSize);
        for (UPInt j = 0; j < pPlanes[i].DataSize; ++j)
        {
            file.WriteUByte(pPlanes[i].pData[j]);
        }
    }

    if (pPalette)
    {
        file.WriteUInt16(static_cast<UInt16>(pPalette->GetColorCount()));
        file.WriteUByte(pPalette->HasAlpha() ? 1 : 0);
        for (unsigned i = 0; i < pPalette->GetColorCount(); ++i)
        {
            file.WriteUInt32((*pPalette)[i].ToColor32());
        }
    }
    else
    {
        file.WriteUInt16(0);
    }
}

}}
}   // namespace f4m_14213d470

// @f4 0x14213d6b0
namespace f4m_14213d6b0 {
// src: REASONED 0x14213d6b0

namespace Scaleform
{
class File
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();

    // The byte sink the typed writers funnel into.
    virtual void Write(const void* pData, unsigned int size);

    void WriteUInt32(unsigned int v);
};
}

void Scaleform::File::WriteUInt32(unsigned int v)
{
    unsigned int value = v;
    Write(&value, sizeof(value));
}
}   // namespace f4m_14213d6b0

// @f4 0x14213d6d0
namespace f4m_14213d6d0 {
// src: PC_PDB_2019 0x14213d6d0

namespace Scaleform
{
class File
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();

    // The byte sink the typed writers funnel into.
    virtual void Write(const void* pData, unsigned int size);

    void WriteUByte(unsigned char v);
};
}

void Scaleform::File::WriteUByte(unsigned char v)
{
    unsigned char value = v;
    Write(&value, sizeof(value));
}
}   // namespace f4m_14213d6d0

// @f4 0x14213d6f0
namespace f4m_14213d6f0 {
// src: PC_PDB_2019 0x14213d6f0

namespace Scaleform
{
class File
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();

    // The byte sink the typed writers funnel into.
    virtual void Write(const void* pData, unsigned int size);

    void WriteUInt16(unsigned short v);
};
}

void Scaleform::File::WriteUInt16(unsigned short v)
{
    unsigned short value = v;
    Write(&value, sizeof(value));
}
}   // namespace f4m_14213d6f0

// @f4 0x14213d710
namespace f4m_14213d710 {
// src: PC_PDB_2019 0x14213d710 (Scaleform/Render/Render_Image.cpp)
// Sets up the plane table of an image: more than one plane (multi-plane formats, or one plane per mip level when
// mipmaps are kept separate) comes from the image's heap; on failure it falls back to the embedded first plane.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;
typedef unsigned short UInt16;

struct AllocInfo;
struct HeapDesc;
class SysAllocPaged;

// src: Scaleform SDK (MemoryHeap virtual interface, in declaration order)
class MemoryHeap
{
public:
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
    virtual void DestroyArena(UPInt arena);
    virtual bool ArenaIsEmpty(UPInt arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(UPInt newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

// Memory::pGlobalHeap
extern MemoryHeap* DAT_146577eb0;

namespace Render {

enum ImageFormat
{
    Image_None = 0,
    Image_Y8_U2_V2 = 200,
    Image_Y8_U2_V2_A8 = 201,
    ImageFormat_Mask = 0xFFF
};

class Palette;

// src: PC_PDB_2019 (Scaleform::Render::ImagePlane, 32 bytes)
struct ImagePlane
{
    unsigned Width;
    unsigned Height;
    UPInt Pitch;
    UPInt DataSize;
    UByte* pData;
};

// src: PC_PDB_2019 (Scaleform::Render::ImageData)
class ImageData
{
public:
    enum ImageDataFlags
    {
        Flag_SeparateMipmaps = 0x01,
        Flag_AllocPlanes = 0x02,
        Flag_LocalHeap = 0x04
    };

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
        }
        return 1;
    }

private:
    bool allocPlanes(ImageFormat format, unsigned mipLevelCount, bool separateMipmaps);

public:
    ImageFormat Format;      // 00
    unsigned Use;            // 04
    UByte Flags;             // 08
    UByte LevelCount;        // 09
    UInt16 RawPlaneCount;    // 0a
    ImagePlane* pPlanes;     // 10
    Palette* pPalette;       // 18 Ptr<Palette>
    ImagePlane Plane0;       // 20
};

bool ImageData::allocPlanes(ImageFormat format, unsigned mipLevelCount, bool separateMipmaps)
{
    unsigned planeCount = GetFormatPlaneCount(format) * (separateMipmaps ? mipLevelCount : 1);

    if (planeCount > 1)
    {
        MemoryHeap* pheap = DAT_146577eb0;
        if (Flags & Flag_LocalHeap)
            pheap = pheap->GetAllocHeap(this);
        pPlanes = (ImagePlane*)pheap->Alloc(sizeof(ImagePlane) * planeCount);
        if (!pPlanes)
        {
            RawPlaneCount = 1;
            pPlanes = &Plane0;
            return false;
        }
        memset(pPlanes, 0, sizeof(ImagePlane) * planeCount);
        Flags |= Flag_AllocPlanes;
    }

    Format = format;
    RawPlaneCount = (UInt16)planeCount;
    LevelCount = (UByte)mipLevelCount;
    if (separateMipmaps)
        Flags |= Flag_SeparateMipmaps;
    return true;
}

}
}
}   // namespace f4m_14213d710

// @f4 0x14213d810
namespace f4m_14213d810 {
class Allocator_14213d810
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_14213d810* DAT_146577eb0;

namespace Scaleform { namespace Render {

struct ImagePlane
{
    unsigned int Width;
    unsigned int Height;
    unsigned int Pitch;
    unsigned int DataSize;
    unsigned long long Extra;
    unsigned char* pData;
};

struct ImageData
{
    unsigned char hdr[10];
    unsigned short RawPlaneCount;
    unsigned char pad[4];
    ImagePlane* pPlanes;
};

class Image
{
public:
    virtual void v0();
    unsigned char pad[0x20];
};

class RawImage : public Image
{
public:
    ImageData Data;
    void freeData();
};

// src: PC_PDB_2019 0x14213d810
void RawImage::freeData()
{
    for (unsigned i = 0; i < Data.RawPlaneCount; i++)
    {
        if (Data.pPlanes[i].pData)
        {
            DAT_146577eb0->Free(Data.pPlanes[i].pData);
            Data.pPlanes[i].pData = 0;
        }
    }
}

}}
}   // namespace f4m_14213d810

// @f4 0x14213d880
namespace f4m_14213d880 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* planes);
};

extern Allocator* DAT_146577eb0;

struct ImageData
{
    uint8_t unknown000[8];
    uint8_t flags;
    uint8_t unknown009[7];
    void* planes;
};

void FUN_14213d880(ImageData* image)
{
    uint8_t value = image->flags;
    if ((value & 2) != 0)
    {
        void* planes = image->planes;
        image->flags = value & 0xfd;
        DAT_146577eb0->unknown060(planes);
        image->planes = &image->unknown000[0x20];
    }
    else
    {
        image->planes = &image->unknown000[0x20];
    }
}
}   // namespace f4m_14213d880

// @f4 0x14213d8d0
namespace f4m_14213d8d0 {
struct Item_14213d8d0 {
    virtual void unk00();
    virtual int unk08();
};

struct ItemList_14213d8d0 {
    uint8_t unk00[0x68];
    Item_14213d8d0** items;
    uint64_t count;
};

Item_14213d8d0* FUN_14213d8d0(ItemList_14213d8d0* list, int id)
{
    uint32_t index = 0;
    if (list->count > index)
    {
        do
        {
            Item_14213d8d0* item = list->items[index];
            if (item != 0 && item->unk08() == id)
                return list->items[index];
            ++index;
        } while (index < list->count);
    }
    return 0;
}
}   // namespace f4m_14213d8d0

// @f4 0x14213d950
namespace f4m_14213d950 {
struct Object_14213d950
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct Container_14213d950
{
    uint8_t unk00[0x32];
    uint16_t count;          
    uint8_t unk34[4];
    Object_14213d950* entries; 
};

bool FUN_14213d950(const Container_14213d950* container)
{
    uint16_t count = container->count;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (container->entries[index].unk18 != 0)
            return true;
    }
    return false;
}
}   // namespace f4m_14213d950

// @f4 0x14213d980
namespace f4m_14213d980 {
namespace Scaleform { namespace Render {
class Texture;
class Image { public: unsigned __int64 baseImage[2]; Texture* pTexture; void initTexture_NoAddRef(Texture* ptexture); };
// src: PC_PDB_2019 0x14213d980
void Image::initTexture_NoAddRef(Texture* ptexture) { pTexture = ptexture; }
} }
}   // namespace f4m_14213d980

// @f4 0x14213d990
namespace f4m_14213d990 {
extern "C" long _InterlockedCompareExchange(volatile long*, long, long);

namespace Scaleform { namespace Render {

class Texture;

class MappedTextureBase
{
public:
    virtual ~MappedTextureBase();
    virtual bool Map(Texture* ptexture, unsigned mipLevel, unsigned levelCount);

    Texture* pTexture;
    unsigned StartMipLevel;
    long LevelCount;
};

class TextureManager
{
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual MappedTextureBase* getDefaultMappedTexture();   // slot 23
    virtual MappedTextureBase* createMappedTexture();       // slot 24
    virtual MappedTextureBase* mapTexture(Texture* ptexture, unsigned mipLevel, unsigned levelCount);
};

// src: PC_PDB_2019 0x14213d990
MappedTextureBase* TextureManager::mapTexture(Texture* ptexture, unsigned mipLevel, unsigned levelCount)
{
    MappedTextureBase* pdefault = getDefaultMappedTexture();
    MappedTextureBase* pmap;
    _InterlockedCompareExchange(&pdefault->LevelCount, -1, 0);
    if (pdefault->LevelCount == -1)
    {
        pmap = pdefault;
    }
    else
    {
        pmap = createMappedTexture();
        if (!pmap)
            return 0;
    }
    if (pmap->Map(ptexture, mipLevel, levelCount))
        return pmap;
    if (pmap != pdefault)
        delete pmap;
    return 0;
}

}}
}   // namespace f4m_14213d990

// @f4 0x14213dce0
namespace f4m_14213dce0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Image.cpp, TextureManager::precreateTexture
// src: PC_PDB_2019 0x14213dce0

namespace Scaleform { namespace Render {

enum
{
    ImageFormat_Mask        = 0xFFF,
    ImageUse_GenMipmaps     = 0x02,
    ImageUse_PartialUpdate  = 0x20,
    ImageUse_Update         = 0x10,
    ImageUse_Map_Mask       = 0xC0,
    ImageUse_InitOnly       = 0x100,
    ImageUse_RenderTarget   = 0x400,
    ImageUse_ReadOnly_Mask  = ImageUse_Update | ImageUse_PartialUpdate | ImageUse_Map_Mask,
    Image_Compressed_Start  = 0x32,
    Image_Compressed_End    = 0x41,
    Type_ImageBase_Value    = 0
};

struct TextureFormat
{
    unsigned Format;
};

class ImageBase
{
public:
    virtual ~ImageBase() {}
    virtual int      Reserved1() { return 0; }
    virtual int      Reserved2() { return 0; }
    virtual int      GetImageType() const { return 0; }
    virtual unsigned GetFormatNoConv() const { return 0; }
};

class TextureManager
{
public:
    virtual ~TextureManager() {}
    virtual void Slot1()  {}
    virtual void Slot2()  {}
    virtual void Slot3()  {}
    virtual void Slot4()  {}
    virtual void Slot5()  {}
    virtual void Slot6()  {}
    virtual void Slot7()  {}
    virtual void Slot8()  {}
    virtual void Slot9()  {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual const TextureFormat* getTextureFormat(unsigned format) { return 0; }
    virtual bool isScanlineCompatible(const TextureFormat* p) { return false; }

    const TextureFormat* precreateTexture(unsigned format, unsigned use, ImageBase* pimage);
};

const TextureFormat* TextureManager::precreateTexture(unsigned format, unsigned use, ImageBase* pimage)
{
    if (pimage)
    {
        if ((format & ImageFormat_Mask) != (pimage->GetFormatNoConv() & ImageFormat_Mask))
            return 0;
        if ((pimage->GetImageType() == Type_ImageBase_Value) && !(use & ImageUse_InitOnly))
            return 0;
    }
    else
    {
        if (!(use & (ImageUse_ReadOnly_Mask | ImageUse_RenderTarget)))
            return 0;
    }

    const TextureFormat* ptformat = getTextureFormat(format);
    if (!ptformat)
        return 0;
    unsigned baseFormat = format & ImageFormat_Mask;
    if ((baseFormat >= Image_Compressed_Start && baseFormat <= Image_Compressed_End) &&
        (use & (ImageUse_GenMipmaps | ImageUse_Map_Mask | ImageUse_PartialUpdate | ImageUse_RenderTarget)))
        return 0;
    if (((use & ImageUse_Map_Mask) != 0) && !isScanlineCompatible(ptformat))
        return 0;
    return ptformat;
}

} }
}   // namespace f4m_14213dce0

// @f4 0x14213ddb0
namespace f4m_14213ddb0 {
// Empty stub: returns immediately without touching any state.
void FUN_14213ddb0() {
}
}   // namespace f4m_14213ddb0

// @f4 0x14213ddc0
namespace f4m_14213ddc0 {
// Empty stub: returns immediately without touching any state.
void FUN_14213ddc0() {
}
}   // namespace f4m_14213ddc0

// @f4 0x14213ddd0
namespace f4m_14213ddd0 {
// src: PC_PDB_2019 0x14213ddd0  Scaleform::Render::Image::releaseTexture

void FUN_14210ec90(void* pobject);  // Scaleform::RefCountVImpl::Release

namespace Scaleform {

typedef void* volatile* VoidPtrVolatilePtr;

template <class T>
class AtomicPtr
{
public:
    T* Exchange(T* pvalue)
    {
        return reinterpret_cast<T*>(_InterlockedExchangePointer((VoidPtrVolatilePtr)&pObject, pvalue));
    }

    T* pObject;
};

namespace Render {

class Image;

// The texture interface: the virtual slot order below is the interface's own (the
// texture classes of each renderer fill in the slots).
class Texture
{
public:
    virtual ~Texture();
    virtual bool Initialize() = 0;
    virtual bool IsValid() const = 0;
    virtual Image* GetImage() const = 0;
    virtual int GetFormat() const = 0;
    virtual int GetImageFormat() const;
    virtual void GetTextureSize() const = 0;
    virtual void GetUVGenMatrix(void* pmatrix) const;
    virtual void ImageLost();
    virtual void LoseManager();
    virtual void LoseTextureData();
};

class ImageBase
{
public:
    void* pVTable;        // 0x00
    int32_t RefCount;     // 0x08
    int32_t Pad;          // 0x0c
};

class Image : public ImageBase
{
public:
    AtomicPtr<Texture> pTexture;      // 0x10
    void* pUpdateSync;                // 0x18
    void* pInverseMatrix;             // 0x20

protected:
    void releaseTexture();
};

void Image::releaseTexture()
{
    Texture* ptexture = pTexture.Exchange(0);
    if (ptexture)
    {
        ptexture->ImageLost();
        FUN_14210ec90(ptexture);
    }
}

}}  // namespace Scaleform::Render
}   // namespace f4m_14213ddd0

// @f4 0x14213de00
namespace f4m_14213de00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2(int, unsigned char);
};

struct Object3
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
    virtual void vf22();
    virtual void* vf23();
};


void FUN_14213de00(Object3* apArg1, Object* apArg2, unsigned char apArg3)
{
    Object2* value = apArg2->m48;
    apArg2->m48->vf2(apArg3, apArg3);
    if ((void*)value != (void*)apArg1->vf23())
    {
        value->vf0(1);
    }
}
}   // namespace f4m_14213de00

// @f4 0x14213de50
namespace f4m_14213de50 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14213de50(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_14213de50
