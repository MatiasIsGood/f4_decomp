// src/f4staging/f4blk_142420000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x14242f010
namespace f4m_14242f010 {
// Bilinear blend of four colours of four bytes with 8-bit fractions a_fx and a_fy (0 to 256), rounded; alpha opaque.
// Written in the order of an accumulating bilinear span filter: start at half, add each corner times its weight.
void FUN_14242f010(uint8_t* a_out, const uint8_t* a_c00, const uint8_t* a_c10, const uint8_t* a_c01, const uint8_t* a_c11, int a_fx, int a_fy)
{
	int fg[3];
	fg[0] = fg[1] = fg[2] = 256 * 256 / 2;

	int weight = (256 - a_fx) * (256 - a_fy);
	fg[0] += weight * a_c00[0];
	fg[1] += weight * a_c00[1];
	fg[2] += weight * a_c00[2];

	weight = a_fx * (256 - a_fy);
	fg[0] += weight * a_c10[0];
	fg[1] += weight * a_c10[1];
	fg[2] += weight * a_c10[2];

	weight = (256 - a_fx) * a_fy;
	fg[0] += weight * a_c01[0];
	fg[1] += weight * a_c01[1];
	fg[2] += weight * a_c01[2];

	weight = a_fx * a_fy;
	fg[0] += weight * a_c11[0];
	fg[1] += weight * a_c11[1];
	fg[2] += weight * a_c11[2];

	a_out[0] = (uint8_t)(fg[0] >> 16);
	a_out[1] = (uint8_t)(fg[1] >> 16);
	a_out[2] = (uint8_t)(fg[2] >> 16);
	a_out[3] = 0xff;
}
}   // namespace f4m_14242f010

// @f4 0x14242f120
namespace f4m_14242f120 {
void FUN_14242f120(unsigned char* dest, const unsigned char* source)
{
    *dest = *source;
}
}   // namespace f4m_14242f120

// @f4 0x14242f130
namespace f4m_14242f130 {
// src: reasoned name (copies a pixel of three bytes; passed to the image scaling loop)
void CopyPixel24(uint8_t* destination, const uint8_t* source)
{
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
}
}   // namespace f4m_14242f130

// @f4 0x14242f150
namespace f4m_14242f150 {
// src: reasoned name (copies a pixel of four bytes; passed to the image scaling loop)
void CopyPixel32(uint8_t* destination, const uint8_t* source)
{
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
    destination[3] = source[3];
}
}   // namespace f4m_14242f150

// @f4 0x14242f170
namespace f4m_14242f170 {
// src: reasoned name (copies a pixel of three bytes and makes it opaque; passed to the image scaling loop)
void CopyPixel24To32(uint8_t* destination, const uint8_t* source)
{
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
    destination[3] = 0xFF;
}
}   // namespace f4m_14242f170

// @f4 0x14242f190
namespace f4m_14242f190 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void* Allocate(unsigned long long size, const unsigned int& alignment);
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct Buffer_142310670_14242f190
{
    void* data;
    unsigned long long used;
    unsigned long long capacity;
};

void FUN_14242f190(Buffer_142310670_14242f190* buffer, unsigned long long size, unsigned long long extra)
{
    if (size > buffer->capacity)
    {
        if (buffer->data)
            DAT_146577eb0->Deallocate(buffer->data);
        buffer->capacity = size + extra;
        buffer->data = buffer->capacity ? DAT_146577eb0->Allocate(buffer->capacity, 2) : 0;
    }
    buffer->used = 0;
}
}   // namespace f4m_14242f190

// @f4 0x14242f240
namespace f4m_14242f240 {
// src: PC_PDB_2019 0x14242f240
namespace Scaleform {

struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void* Alloc(unsigned __int64 size, const AllocInfo& info); // slot 10 (+0x50)
    virtual void V11();
    virtual void Free(void* p);                                                                    // slot 12 (+0x60)
    virtual void V13();
    virtual void* AllocAutoHeap(const void* paddr, unsigned __int64 size, const AllocInfo& info); // slot 14 (+0x70)
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Memory::pGlobalHeap

namespace Scaleform {

template <class T, int SID> struct AllocatorGH
{
    static void* Alloc(const void*, unsigned __int64 size, const char*, unsigned)
    {
        return DAT_146577eb0->Alloc(size, AllocInfo(SID));
    }
    static void Free(void* p) { if (p) DAT_146577eb0->Free(p); }
};

template <class T, class Allocator> class ArrayUnsafeBase
{
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void Reserve(unsigned __int64 cap, unsigned __int64 extraTail);
};

template <>
void ArrayUnsafeBase<short, AllocatorGH<short, 2> >::Reserve(unsigned __int64 cap, unsigned __int64 extraTail)
{
    if (cap > Capacity)
    {
        AllocatorGH<short, 2>::Free(Data);
        Capacity = cap + extraTail;
        Data = Capacity ? (short*)AllocatorGH<short, 2>::Alloc(this, Capacity * sizeof(short), 0, 0) : 0;
    }
    Size = 0;
}

}
}   // namespace f4m_14242f240

// @f4 0x14242f2f0
namespace f4m_14242f2f0 {
// src: PC_PDB_2019 0x14242f2f0
namespace Scaleform {

struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void* Alloc(unsigned __int64 size, const AllocInfo& info); // slot 10 (+0x50)
    virtual void V11();
    virtual void Free(void* p);                                                                    // slot 12 (+0x60)
    virtual void V13();
    virtual void* AllocAutoHeap(const void* paddr, unsigned __int64 size, const AllocInfo& info); // slot 14 (+0x70)
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Memory::pGlobalHeap

namespace Scaleform {

template <class T, int SID> struct AllocatorGH
{
    static void* Alloc(const void*, unsigned __int64 size, const char*, unsigned)
    {
        return DAT_146577eb0->Alloc(size, AllocInfo(SID));
    }
    static void Free(void* p) { if (p) DAT_146577eb0->Free(p); }
};

template <class T, class Allocator> class ArrayUnsafeBase
{
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void Reserve(unsigned __int64 cap, unsigned __int64 extraTail);
};

template <>
void ArrayUnsafeBase<int, AllocatorGH<int, 2> >::Reserve(unsigned __int64 cap, unsigned __int64 extraTail)
{
    if (cap > Capacity)
    {
        AllocatorGH<int, 2>::Free(Data);
        Capacity = cap + extraTail;
        Data = Capacity ? (int*)AllocatorGH<int, 2>::Alloc(this, Capacity * sizeof(int), 0, 0) : 0;
    }
    Size = 0;
}

}
}   // namespace f4m_14242f2f0

// @f4 0x14242f3a0
namespace f4m_14242f3a0 {
extern "C" {
    void FUN_14242f190(void* param1);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void FUN_14242f3a0(TargetObject* self, void* arg_rdx) {
    void* rdi = arg_rdx;
    TargetObject* rbx = self;

    FUN_14242f190(rbx);

    rbx->unk_field_1 = rdi;
}
}   // namespace f4m_14242f3a0

// @f4 0x14242f3d0
namespace f4m_14242f3d0 {
extern "C" {
    void FUN_14242f240(void* param1);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void FUN_14242f3d0(TargetObject* self, void* arg_rdx) {
    void* rdi = arg_rdx;
    TargetObject* rbx = self;

    FUN_14242f240(rbx);

    rbx->unk_field_1 = rdi;
}
}   // namespace f4m_14242f3d0

// @f4 0x14242f400
namespace f4m_14242f400 {
extern "C" {
    void FUN_14242f2f0(void* param1);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void FUN_14242f400(TargetObject* self, void* arg_rdx) {
    void* rdi = arg_rdx;
    TargetObject* rbx = self;

    FUN_14242f2f0(rbx);

    rbx->unk_field_1 = rdi;
}
}   // namespace f4m_14242f400

// @f4 0x14242f430
namespace f4m_14242f430 {
namespace Scaleform {
namespace Render {

class ImageFilterLut; // src: PC_PDB_2019 0x14242f430

enum ResizeImageType { // src: PC_PDB_2019 0x14242f430
    ResizeRgbToRgb = 1,
    ResizeRgbaToRgba = 2,
    ResizeRgbToRgba = 3,
    ResizeGray = 4
};

extern "C" {
void FUN_14242d760(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                   const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                   const void* filterX, const void* filterY, const ImageFilterLut& lut);
void FUN_14242da90(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                   const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                   const void* filterX, const void* filterY, const ImageFilterLut& lut);
void FUN_14242ddd0(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                   const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                   const void* filterX, const void* filterY, const ImageFilterLut& lut);
void FUN_14242e110(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                   const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                   const void* filterX, const void* filterY, const ImageFilterLut& lut);
}

void ResizeImage(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                 const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                 ResizeImageType type, const ImageFilterLut& lut) // src: PC_PDB_2019 0x14242f430
{
    char filter;
    if (dstWidth > 0 && dstHeight > 0 && srcWidth > 0 && srcHeight > 0)
    {
        switch (type)
        {
        case ResizeRgbToRgb:
            FUN_14242da90(pDst, dstWidth, dstHeight, dstPitch, pSrc, srcWidth, srcHeight, srcPitch,
                          &filter, &filter, lut);
            break;
        case ResizeRgbaToRgba:
            FUN_14242e110(pDst, dstWidth, dstHeight, dstPitch, pSrc, srcWidth, srcHeight, srcPitch,
                          &filter, &filter, lut);
            break;
        case ResizeRgbToRgba:
            FUN_14242ddd0(pDst, dstWidth, dstHeight, dstPitch, pSrc, srcWidth, srcHeight, srcPitch,
                          &filter, &filter, lut);
            break;
        case ResizeGray:
            FUN_14242d760(pDst, dstWidth, dstHeight, dstPitch, pSrc, srcWidth, srcHeight, srcPitch,
                          &filter, &filter, lut);
            break;
        }
    }
}

} }
}   // namespace f4m_14242f430

// @f4 0x14242f5f0
namespace f4m_14242f5f0 {
typedef void (*PixelConverter_14242f760)(uint8_t* destination, const uint8_t* source, int32_t count);

// Per-pixel converters for the four source formats.
void FUN_14242edd0(uint8_t* destination, const uint8_t* source, int32_t count);
void FUN_14242eed0(uint8_t* destination, const uint8_t* source, int32_t count);
void FUN_14242f010(uint8_t* destination, const uint8_t* source, int32_t count);
void FUN_14242ed60(uint8_t* destination, const uint8_t* source, int32_t count);

// Copies a rectangle row by row, converting each row with the converter.
void FUN_14242c120(uint8_t* destination, int32_t width, int32_t height, int32_t destinationPitch, int32_t destinationBytesPerPixel,
                   const uint8_t* source, int32_t sourceWidth, int32_t sourceHeight, int32_t sourcePitch, int32_t sourceBytesPerPixel,
                   PixelConverter_14242f760 converter);

// Copies a source image of the given format (1-4) into the destination; empty sizes do nothing.
void FUN_14242f760(uint8_t* destination, int32_t width, int32_t height, int32_t destinationPitch, const uint8_t* source,
                   int32_t sourceWidth, int32_t sourceHeight, int32_t sourcePitch, int32_t format)
{
    if (width <= 0 || height <= 0 || sourceWidth <= 0 || sourceHeight <= 0)
        return;
    switch (format)
    {
    case 1:
        FUN_14242c120(destination, width, height, destinationPitch, 3, source, sourceWidth, sourceHeight, sourcePitch, 3, FUN_14242edd0);
        break;
    case 2:
        FUN_14242c120(destination, width, height, destinationPitch, 4, source, sourceWidth, sourceHeight, sourcePitch, 4, FUN_14242eed0);
        break;
    case 3:
        FUN_14242c120(destination, width, height, destinationPitch, 4, source, sourceWidth, sourceHeight, sourcePitch, 3, FUN_14242f010);
        break;
    case 4:
        FUN_14242c120(destination, width, height, destinationPitch, 1, source, sourceWidth, sourceHeight, sourcePitch, 1, FUN_14242ed60);
        break;
    }
}
}   // namespace f4m_14242f5f0

// @f4 0x14242f760
namespace f4m_14242f760 {
typedef void (*PixelConverter_14242f760)(uint8_t* destination, const uint8_t* source, int32_t count);

// Per-pixel converters for the four source formats.
void FUN_14242f130(uint8_t* destination, const uint8_t* source, int32_t count);
void FUN_14242f150(uint8_t* destination, const uint8_t* source, int32_t count);
void FUN_14242f170(uint8_t* destination, const uint8_t* source, int32_t count);
void FUN_14242f120(uint8_t* destination, const uint8_t* source, int32_t count);

// Copies a rectangle row by row, converting each row with the converter.
void FUN_14242be20(uint8_t* destination, int32_t width, int32_t height, int32_t destinationPitch, int32_t destinationBytesPerPixel,
                   const uint8_t* source, int32_t sourceWidth, int32_t sourceHeight, int32_t sourcePitch, int32_t sourceBytesPerPixel,
                   PixelConverter_14242f760 converter);

// Copies a source image of the given format (1-4) into the destination; empty sizes do nothing.
void FUN_14242f760(uint8_t* destination, int32_t width, int32_t height, int32_t destinationPitch, const uint8_t* source,
                   int32_t sourceWidth, int32_t sourceHeight, int32_t sourcePitch, int32_t format)
{
    if (width <= 0 || height <= 0 || sourceWidth <= 0 || sourceHeight <= 0)
        return;
    switch (format)
    {
    case 1:
        FUN_14242be20(destination, width, height, destinationPitch, 3, source, sourceWidth, sourceHeight, sourcePitch, 3, FUN_14242f130);
        break;
    case 2:
        FUN_14242be20(destination, width, height, destinationPitch, 4, source, sourceWidth, sourceHeight, sourcePitch, 4, FUN_14242f150);
        break;
    case 3:
        FUN_14242be20(destination, width, height, destinationPitch, 4, source, sourceWidth, sourceHeight, sourcePitch, 3, FUN_14242f170);
        break;
    case 4:
        FUN_14242be20(destination, width, height, destinationPitch, 1, source, sourceWidth, sourceHeight, sourcePitch, 1, FUN_14242f120);
        break;
    }
}
}   // namespace f4m_14242f760

// @f4 0x14242f8d0
namespace f4m_14242f8d0 {
extern "C" float __cdecl ceilf(float);

namespace Scaleform {
template <class T, int S> struct AllocatorGH;
template <class T, class A> class ArrayUnsafeBase
{
public:
    void Reserve(uint64_t newCapacity, uint64_t extra);
    T* Data;
    uint64_t Size;
    uint64_t Capacity;
};

namespace Render {
class ImageFilterLut
{
public:
    void reallocLut(float radius);

    float Radius;
    unsigned Diameter;
    int Start;
    uint32_t pad0c;
    ArrayUnsafeBase<short, AllocatorGH<short, 2> > Weights;
};

// src: PC_PDB_2019 0x14242f8d0
void ImageFilterLut::reallocLut(float radius)
{
    Radius = radius;
    unsigned diameter = (unsigned)ceilf(radius) * 2;
    Diameter = diameter;
    Start = 1 - (int)(diameter >> 1);
    unsigned size = diameter << 8;
    if (size > Weights.Size)
    {
        Weights.Reserve(size, 0);
        Weights.Size = size;
    }
}
}}
}   // namespace f4m_14242f8d0

// @f4 0x14242f960
namespace f4m_14242f960 {
extern "C" void FUN_14242fd40(void* self, uint64_t count);

struct Cls_14242f960 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** unk20;
};

extern "C" void FUN_14242f960(Cls_14242f960* self, float a, float b)
{
    uint64_t rdi = self->unk10 >> 4;
    Cls_14242f960* rbx = reinterpret_cast<Cls_14242f960*>(reinterpret_cast<uint8_t*>(self) + 8);
    float pair[2];
    pair[0] = a;
    pair[1] = b;
    if (rdi >= rbx->unk10) {
        FUN_14242fd40(rbx, rdi);
    }
    uint32_t edx = static_cast<uint32_t>(rbx->unk08);
    void** rcx = rbx->unk20;
    uint64_t rax = *reinterpret_cast<uint64_t*>(pair);
    rcx = reinterpret_cast<void**>(rcx[rdi]);
    edx &= 0xf;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + static_cast<uint64_t>(edx) * 8) = rax;
    ++rbx->unk08;
}
}   // namespace f4m_14242f960

// @f4 0x14242f9e0
namespace f4m_14242f9e0 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields20And18And10And28And48And40And38And50And58(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint32_t*>(fields + 88) = 0;
}
}   // namespace f4m_14242f9e0

// @f4 0x14242fa10
namespace f4m_14242fa10 {
class StandInClass {
public:
    void FUN_14242fa10();
};

void StandInClass::FUN_14242fa10()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_14242fa10

// @f4 0x14242fa30
namespace f4m_14242fa30 {
class StandInClass {
public:
    void FUN_14242fa30();
};

void StandInClass::FUN_14242fa30()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_14242fa30

// @f4 0x14242fa50
namespace f4m_14242fa50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_VertexPath.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14242fa50
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
    const T& Back() const
    {
        return (*this)[Size - 1];
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
}}
namespace Scaleform { namespace Render {
struct VertexBasic
{
    float x,y;
};
struct PathBasic
{
};
class TessBase
{
};
class VertexPath : public TessBase
{
public:
    virtual void        ClosePath();
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
void VertexPath::ClosePath()
{
    if (Vertices.GetSize() - LastVertex > 2 &&
        (Vertices[LastVertex].x != Vertices.Back().x ||
         Vertices[LastVertex].y != Vertices.Back().y))
    {
        Vertices.PushBack(Vertices[LastVertex]);
    }
}
}}
}   // namespace f4m_14242fa50

// @f4 0x14242fb50
namespace f4m_14242fb50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_VertexPath.cpp (VertexPath::FinalizePath)
// src: Scaleform GFx 4.3.28, Src/Render/Render_TessDefs.h (VertexPath, TessBase, VertexBasic, PathBasic)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_ArrayPaged.h (ArrayPagedBase accessors, PushBack, CutAt)

namespace Scaleform {

typedef size_t UPInt;

struct LinearHeap;

// The LH allocator holds the heap pointer; it is the first base, so the array starts 8 bytes in.
struct AllocatorBaseLH
{
    LinearHeap* Heap;
};

template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH {};

// Out-of-line page growth (ArrayPagedBase::allocatePage) for the paths array.
extern "C" void FUN_14242fca0(void* self, UPInt nb);

template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    enum PageConsts
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    void PushBack(const T& val)
    {
        *acquireDataPtr() = val;
        ++Size;
    }

    void CutAt(UPInt newSize)
    {
        if (newSize < Size)
        {
            Size = newSize;
        }
    }

    UPInt GetSize() const { return Size; }

    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }

    const T& At(UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& At(UPInt i) { return Pages[i >> PageShift][i & PageMask]; }

    const T& Back() const { return At(Size - 1); }
    T& Back() { return At(Size - 1); }

private:
    T* acquireDataPtr()
    {
        UPInt np = Size >> PageShift;
        if (np >= NumPages)
        {
            FUN_14242fca0(this, np);
        }
        return Pages[np] + (Size & PageMask);
    }

    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};

template<class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 2>
class ArrayPagedPOD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};

namespace Render {

struct VertexBasic
{
    float x, y;
};

struct PathBasic
{
    unsigned Start, Count;
};

struct Matrix2F
{
    float M[2][3];
};

class TessBase
{
public:
    virtual ~TessBase() {}
    virtual void        Clear() = 0;
    virtual float       GetLastX() const = 0;
    virtual float       GetLastY() const = 0;
    virtual void        AddVertex(float x, float y) = 0;
    virtual void        ClosePath() = 0;
    virtual void        FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                     bool leftComplex, bool rightComplex) = 0;
    virtual void        Transform(const Matrix2F& m) = 0;
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2) = 0;
    virtual unsigned    GetVertexCount() const = 0;
    virtual unsigned    GetMeshCount() const = 0;
    virtual unsigned    GetMeshVertexCount(unsigned meshIdx) const = 0;
    virtual unsigned    GetMeshTriangleCount(unsigned meshIdx) const = 0;
};

class VertexPath : public TessBase
{
public:
    typedef float CoordType;
    typedef VertexBasic VertexType;

    virtual void        Clear();
    virtual float       GetLastX() const { return Vertices.Back().x; }
    virtual float       GetLastY() const { return Vertices.Back().y; }
    virtual void        AddVertex(float x, float y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);

    virtual void        Transform(const Matrix2F&) {}
    virtual Matrix2F    StretchTo(float, float, float, float) { Matrix2F m; return m; }

    virtual unsigned    GetVertexCount() const { return 0; }
    virtual unsigned    GetMeshCount() const { return 0; }
    virtual unsigned    GetMeshVertexCount(unsigned) const { return 0; }
    virtual unsigned    GetMeshTriangleCount(unsigned) const { return 0; }

private:
    ArrayPagedPOD<VertexBasic, 4, 16>  Vertices;
    ArrayPagedPOD<PathBasic, 2, 4>     Paths;
    unsigned                           LastVertex;
};

void VertexPath::FinalizePath(unsigned, unsigned, bool, bool)
{
    if (Vertices.GetSize() - LastVertex < 3)
    {
        Vertices.CutAt(LastVertex);
    }
    else
    {
        PathBasic p = { LastVertex, (unsigned)Vertices.GetSize() - LastVertex };
        Paths.PushBack(p);
        LastVertex = (unsigned)Vertices.GetSize();
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14242fb50

// @f4 0x14242fbe0
namespace f4m_14242fbe0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    uint64_t** blocks;
};

void FUN_14242fca0(Object* object, uint64_t blockIndex);

void FUN_14242fbe0(Object* object, uint64_t* value)
{
    uint64_t blockIndex = object->count >> 2;
    if (blockIndex >= object->capacity)
        FUN_14242fca0(object, blockIndex);
    uint32_t slot = (uint32_t)object->count & 3;
    object->blocks[blockIndex][slot] = *value;
    ++object->count;
}
}   // namespace f4m_14242fbe0

// @f4 0x14242fc40
namespace f4m_14242fc40 {
// A segmented array of pointers: 16 items per block.
struct BlockList14242fc40 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void FUN_14242fc40(void* const& item);
};
// Make room for block `block`.
void FUN_14242fd40(BlockList14242fc40* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList14242fc40::FUN_14242fc40(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        FUN_14242fd40(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_14242fc40

// @f4 0x14242fca0
namespace f4m_14242fca0 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize20_14242fca0(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x20);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_14242fca0

// @f4 0x14242fd40
namespace f4m_14242fd40 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize80_14242fd40(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_14242fd40

// @f4 0x14242fde0
namespace f4m_14242fde0 {
struct Element
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_14242fca0(Object* object, uint64_t blockIndex);

Element* FUN_14242fde0(Object* object)
{
    uint64_t blockIndex = object->count >> 2;
    if (blockIndex >= object->capacity)
    {
        FUN_14242fca0(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 3;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14242fde0

// @f4 0x14242fe20
namespace f4m_14242fe20 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void FUN_14242fd40(PagedStorage* storage, size_t pageIndex);

uint64_t* FUN_14242fe20(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        FUN_14242fd40(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14242fe20

// @f4 0x14242ff30
namespace f4m_14242ff30 {
struct GlyphKey_14242ff30 {
    uint64_t id;        // 0x00
    uint16_t w08;       // 0x08
    uint8_t b0a;        // 0x0a
    uint8_t b0b;        // 0x0b
    uint16_t w0c;       // 0x0c
    uint16_t w0e;       // 0x0e
};

struct Entry_14242ff30 {
    char data[0x18];
};

struct Table_14242ff30 {
    uint64_t pad00;
    uint64_t sizeMask;  // 0x08
    char pad10[0x10];
    Entry_14242ff30 entries[1];     // 0x20
};

struct HashSet_14242ff30;
int64_t FUN_1424312f0(const HashSet_14242ff30* set, const GlyphKey_14242ff30* key, uint64_t hash) throw();

struct HashSet_14242ff30 {
    Table_14242ff30* table;

    Entry_14242ff30* FUN_14242ff30(const GlyphKey_14242ff30* key) const;
};

Entry_14242ff30* HashSet_14242ff30::FUN_14242ff30(const GlyphKey_14242ff30* key) const
{
    Table_14242ff30* t = table;
    if (t) {
        uint64_t hash = (uint64_t)key->w0e ^ key->w0c ^ key->b0b ^ key->b0a ^ key->w08 ^ (key->id >> 6) ^ key->id;
        hash &= t->sizeMask;
        int64_t index = FUN_1424312f0(this, key, hash);
        if (index >= 0)
            return &t->entries[index];
    }
    return 0;
}
}   // namespace f4m_14242ff30

// @f4 0x14242ffa0
namespace f4m_14242ffa0 {
// src: PC_PDB_2019 0x14242ffa0 (function name, class names, template arguments)
// src: PDB 1.10.155 (members, method and parameter names, layouts, base classes)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        typedef T Element;

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize); the shared symbol map names Resize for both instances used here
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize);
    };

    // src: PDB 1.10.155 (member, Resize, operator[])
    template <class Storage>
    class ArrayBase
    {
    public:
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }
        typename Storage::Element& operator[](unsigned __int64 index) { return Data.Data[index]; }

        Storage Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, GetWidth, GetHeight, GetPixel, CopySpanTo): a rectangle of an 8-bit image, read
        // and written row by row
        class ImgBlurWrapperX
        {
        public:
            unsigned GetWidth() const { return W; }
            unsigned GetHeight() const { return H; }
            unsigned char GetPixel(unsigned column, unsigned row) const { return Img[Pitch * (Sy + row) + Sx + column]; }

            void CopySpanTo(unsigned column, unsigned row, unsigned count, const unsigned char* source)
            {
                memcpy(Img + Pitch * (Sy + row) + Sx + column, source, count);
            }

        private:
            unsigned char* Img;
            unsigned Pitch;
            unsigned Sx;
            unsigned Sy;
            unsigned W;
            unsigned H;
        };

        template <class Image, class SumArray, class ByteArray>
        void RecursiveBlur(Image& img, float radius, SumArray& sum, ByteArray& buf);

        // A recursive Gaussian blur of the image along its rows: each row runs forward through the third-order filter
        // into the sum buffer, padded on both sides, then backward into the byte buffer, which is copied back.
        template <>
        void RecursiveBlur<ImgBlurWrapperX, ArrayLH_POD<float, 2, ArrayDefaultPolicy>,
                           ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >(
            ImgBlurWrapperX& img, float radius, ArrayLH_POD<float, 2, ArrayDefaultPolicy>& sum,
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>& buf)
        {
            if (radius < 0.62f)
                radius = 0.62f;

            int width = img.GetWidth();
            int height = img.GetHeight();
            int margin = int(ceilf(radius)) + 3;
            int column, row;

            // the filter's coefficients for this radius
            float sigma = radius * 0.5f;
            float scale = (sigma < 2.5f) ?
                          3.97156f - 4.14554f * sqrtf(1 - 0.26891f * sigma) :
                          0.98711f * sigma - 0.96330f;

            float scale2 = scale * scale;
            float scale3 = scale2 * scale;

            float norm = 1.0f / (1.578250f + 2.444130f * scale + 1.428100f * scale2 + 0.422205f * scale3);
            float back1 = 2.44413f * scale + 2.85619f * scale2 + 1.26661f * scale3;
            float back2 = -1.42810f * scale2 + -1.26661f * scale3;
            float back3 = 0.422205f * scale3;

            float gain = 1.0f - (back1 + back2 + back3) * norm;

            back1 *= norm;
            back2 *= norm;
            back3 *= norm;

            sum.Resize(width + 2 * margin);
            buf.Resize(width + 2 * margin);

            for (row = 0; row < height; row++)
            {
                float out0 = 0, out1 = 0, out2 = 0, out3 = 0;

                for (column = 0; column < margin; ++column)
                    sum[column] = 0;

                // forward
                for (column = 0; column < width; ++column)
                {
                    out0 = sum[column + margin] = gain * img.GetPixel(column, row) + back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                }

                for (column = 0; column < margin; ++column)
                {
                    out0 = sum[column + width + margin] = back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                }

                out0 = out1 = out2 = out3 = 0;

                // backward, rounded into the byte buffer
                for (column = width + margin + margin - 1; column >= margin; --column)
                {
                    out0 = gain * sum[column] + back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                    buf[column] = (unsigned char)(out0 + 0.5f);
                }
                img.CopySpanTo(0, row, width, &buf[margin]);
            }
        }
    }
}
}   // namespace f4m_14242ffa0
