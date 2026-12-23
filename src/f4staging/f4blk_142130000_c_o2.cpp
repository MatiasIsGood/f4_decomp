// src/f4staging/f4blk_142130000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x14213c0d0
namespace f4m_14213c0d0 {
// src: PC_PDB_2019 0x14213c0d0

namespace Scaleform
{
    // The file interface: the read entry sits at vtable slot 10.
    class File
    {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Slot2();
        virtual void Slot3();
        virtual void Slot4();
        virtual void Slot5();
        virtual void Slot6();
        virtual void Slot7();
        virtual void Slot8();
        virtual void Slot9();
        virtual void Read(void* pData, unsigned int numBytes);
        virtual void Slot11();

    private:
        unsigned long PRead32();
    };

    // src: PC_PDB_2019 0x14213c0d0
    unsigned long FUN_14213c0d0(File* pFile)
    {
        unsigned long value = 0;
        pFile->Read(&value, sizeof(value));
        return value;
    }
}
}   // namespace f4m_14213c0d0

// @f4 0x14213c100
namespace f4m_14213c100 {
namespace Scaleform {
class File {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual int Read(uint8_t* pbufer, int numBytes);

    uint16_t ReadUInt16();
};
}

// src: PC_PDB_2019 0x14213c100
uint16_t Scaleform::File::ReadUInt16() {
    uint16_t v = 0;
    Read(reinterpret_cast<uint8_t*>(&v), 2);
    return v;
}
}   // namespace f4m_14213c100

// @f4 0x14213c150
namespace f4m_14213c150 {
struct Node_14213c150 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Holder_14213c150 {
    uint8_t pad00[0x20];
    Node_14213c150* node;
};

struct Target_14213c150 {
    uint8_t pad00[0x40];
    void* unk40;
};

struct Vtable_14213c150 {
    void* pad0[6];
    void (*unk30)(void* self, void* arg);
};

void FUN_14213c150(Holder_14213c150* self) {
    Node_14213c150* node = self->node;
    void* inner = node ? node->unk10 : 0;
    void* target = ((Target_14213c150*)inner)->unk40;
    if (target) {
        Vtable_14213c150* vt = *(Vtable_14213c150**)target;
        vt->unk30(target, self);
    }
}
}   // namespace f4m_14213c150

// @f4 0x14213c180
namespace f4m_14213c180 {
void FUN_14213c180(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 0x18) = argument1[1];
  *(int64_t *)(argument1[1] + 0x10) = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace f4m_14213c180

// @f4 0x14213c1b0
namespace f4m_14213c1b0 {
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
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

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
namespace Render {
struct TextureFormat;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14213c1b0
template <>
void ArrayDataBase<Scaleform::Render::TextureFormat*, AllocatorLH<Scaleform::Render::TextureFormat*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::TextureFormat*, 2> Allocator;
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
            Data = (Scaleform::Render::TextureFormat**)Allocator::Realloc(Data, sizeof(Scaleform::Render::TextureFormat*) * newCapacity);
        } else {
            Data = (Scaleform::Render::TextureFormat**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::TextureFormat*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14213c1b0

// @f4 0x14213c320
namespace f4m_14213c320 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace Render { struct TextureFormat; }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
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

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x14213c320
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<Render::TextureFormat*, AllocatorLH<Render::TextureFormat*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_14213c320

// @f4 0x14213c420
namespace f4m_14213c420 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_14213c1b0(ArrData* self, void* heap, uint64_t newCap);

void target_14213c420(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_14213c1b0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_14213c1b0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_14213c420

// @f4 0x14213c480
namespace f4m_14213c480 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_14213c250(ArrData* self, void* heap, uint64_t newCap);

void target_14213c480(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_14213c250(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_14213c250(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_14213c480

// @f4 0x14213c550
namespace f4m_14213c550 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void FUN_1421383e0(void*, void*);
void FUN_14213d810(void*, void*);

void FUN_14213c550(Object* apArg1, void* apArg2)
{
    FUN_14213d810(apArg1, apArg2);
    FUN_1421383e0(&apArg1->m28, apArg2);
}
}   // namespace f4m_14213c550

// @f4 0x14213c580
namespace f4m_14213c580 {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

struct AllocInfo;
class SysAllocPaged;
struct HeapDesc;
class MemoryHeap;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
    virtual void DestroyArena(UPInt arena);
    virtual bool ArenaIsEmpty(UPInt arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(UPInt newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
    virtual void* AllocAutoHeapAligned(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info);
    virtual void* AllocAutoHeapTracked(const void* thisPtr, UPInt size, const AllocInfo* info);
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

namespace Render
{
template <class T>
class Matrix2x4
{
public:
    T M[2][4];
    Matrix2x4& Invert();
};

class Image
{
public:
    virtual void SetMatrix(const Matrix2x4<float>& mat, MemoryHeap* heap);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    Matrix2x4<float>* pInverseMatrix;
};
}
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

// src: PC_PDB_2019 0x14213c580
void Scaleform::Render::Image::SetMatrix(const Matrix2x4<float>& mat, MemoryHeap* heap)
{
    if (!pInverseMatrix)
    {
        MemoryHeap* allocHeap = heap ? heap : DAT_146577eb0->GetAllocHeap(this);
        pInverseMatrix = (Matrix2x4<float>*)allocHeap->Alloc(sizeof(Matrix2x4<float>), 16, 0);
    }
    *pInverseMatrix = mat;
    pInverseMatrix->Invert();
}
}   // namespace f4m_14213c580

// @f4 0x14213c610
namespace f4m_14213c610 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void vh0();
    virtual void vh1();
    virtual void vh2();
    virtual void vh3();
    virtual void vh4();
    virtual void vh5();
    virtual void vh6();
    virtual void vh7();
    virtual void vh8();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info = 0);
    virtual void vh9();
    virtual void vh10();
    virtual void vh11();
    virtual void vh12();
    virtual void vh13();
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace Render {

template <class T>
struct Matrix2x4 {
    Matrix2x4& operator=(const Matrix2x4& src)
    {
        M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
        M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
        return *this;
    }
    T M[2][4];
};

class Image {
public:
    virtual void vi0();
    virtual void vi1();
    virtual void vi2();
    virtual void vi3();
    virtual void vi4();
    virtual void vi5();
    virtual void vi6();
    virtual void vi7();
    virtual void vi8();
    virtual void vi9();
    virtual void vi10();
    virtual void vi11();
    virtual void vi12();
    virtual void vi13();
    virtual void vi14();
    virtual void SetMatrixInverse(const Matrix2x4<float>& mat, MemoryHeap* heap);

    char pad08[0x20 - 8];
    Matrix2x4<float>* pInverseMatrix;   // 0x20
};

// src: PC_PDB_2019 0x14213c610
void Image::SetMatrixInverse(const Matrix2x4<float>& mat, MemoryHeap* heap)
{
    if (!pInverseMatrix) {
        MemoryHeap* h = heap ? heap : DAT_146577eb0->GetAllocHeap(this);
        pInverseMatrix = (Matrix2x4<float>*)h->Alloc(sizeof(Matrix2x4<float>), 16, 0);
    }
    *pInverseMatrix = mat;
}
}}
}   // namespace f4m_14213c610

// @f4 0x14213c750
namespace f4m_14213c750 {
// src: PC_PDB_2019 0x14213c750 (function name, class names)
// src: PDB 1.10.155 (member, parameter names, layouts, enum values)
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

        // src: PDB 1.10.155 (member, GetFormatNoConv, SetPixelInScanline)
        class ImageData
        {
        public:
            ImageFormat GetFormatNoConv() const { return (ImageFormat)(Format & ~ImageFormat_Convertible); }

            void SetPixelInScanline(unsigned char* pline, unsigned int x, unsigned long color);

            ImageFormat Format;
            uint8_t unknown004[0x3c];
        };

        // stores one 32-bit ARGB color into a scanline in the image's channel order
        void ImageData::SetPixelInScanline(unsigned char* pline, unsigned int x, unsigned long color)
        {
            switch (GetFormatNoConv())
            {
            case Image_B8G8R8A8:
                *(pline + x * 4 + 0) = (unsigned char)color;
                *(pline + x * 4 + 1) = (unsigned char)(color >> 8);
                *(pline + x * 4 + 2) = (unsigned char)(color >> 16);
                *(pline + x * 4 + 3) = (unsigned char)(color >> 24);
                break;
            case Image_R8G8B8A8:
                *(pline + x * 4 + 0) = (unsigned char)(color >> 16);
                *(pline + x * 4 + 1) = (unsigned char)(color >> 8);
                *(pline + x * 4 + 2) = (unsigned char)color;
                *(pline + x * 4 + 3) = (unsigned char)(color >> 24);
                break;
            case Image_R8G8B8:
                // three bytes per pixel, red first
                *(pline + x * 3 + 0) = (unsigned char)(color >> 16);
                *(pline + x * 3 + 1) = (unsigned char)(color >> 8);
                *(pline + x * 3 + 2) = (unsigned char)color;
                break;
            case Image_B8G8R8:
                *(pline + x * 3 + 0) = (unsigned char)color;
                *(pline + x * 3 + 1) = (unsigned char)(color >> 8);
                *(pline + x * 3 + 2) = (unsigned char)(color >> 16);
                break;
            case Image_A8:
                *(pline + x) = (unsigned char)(color >> 24);
                break;
            case Image_PS3_A8R8G8B8:
                *(pline + x * 4 + 0) = (unsigned char)(color >> 24);
                *(pline + x * 4 + 1) = (unsigned char)(color >> 16);
                *(pline + x * 4 + 2) = (unsigned char)(color >> 8);
                *(pline + x * 4 + 3) = (unsigned char)color;
                break;
            default:
                break;
            }
        }
    }
}
}   // namespace f4m_14213c750

// @f4 0x14213c860
namespace f4m_14213c860 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};

void FUN_14213c750(void*, void*);

void FUN_14213c860(void* apArg1, Object* apArg2)
{
    FUN_14213c750(apArg2->m10, apArg2->m8);
}
}   // namespace f4m_14213c860

// @f4 0x14213c870
namespace f4m_14213c870 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*, void*, int);
};

struct Object2
{
    int m0; // +0x0
};


void FUN_14213c870(Object* apArg1, void* apArg2, void* apArg3, Object2* apArg4)
{
    apArg1->vf3(apArg2, apArg3, apArg4->m0);
}
}   // namespace f4m_14213c870

// @f4 0x14213c880
namespace f4m_14213c880 {
void FUN_14213c880(int64_t argument1,uint32_t argument2,uint32_t *argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6)
{
  uint32_t value1;
  uint32_t *value2;

  value2 = (uint32_t *)((uint64_t)argument2 * 0x20 + *(int64_t *)(argument1 + 0x10));
  *value2 = *argument3;
  value1 = argument3[1];
  *(uint64_t *)(value2 + 2) = argument4;
  value2[1] = value1;
  *(uint64_t *)(value2 + 4) = argument5;
  *(uint64_t *)(value2 + 6) = argument6;
  return;
}
}   // namespace f4m_14213c880

// @f4 0x14213c8b0
namespace f4m_14213c8b0 {
// src: reasoned name - no symbol is bound to 0x14213c8b0 in the 2019-10-20 PC build

// The pair of counts carried by the source record.
struct BSCountPair
{
   unsigned int m_uiCount;      // 0x00
   unsigned int m_uiCapacity;   // 0x04
};

// A counted block with a back link. Detaching it clears the link and copies
// the counts into the block itself.
struct BSCountedLink
{
   void* mpPrev;                // 0x00
   unsigned int m_uiCount;      // 0x08
   unsigned int m_uiCapacity;   // 0x0c
};

void FUN_14213c8b0(BSCountedLink* dst, const BSCountPair* src)
{
   unsigned int capacity = src->m_uiCapacity;
   unsigned int count = src->m_uiCount;
   const unsigned int* pCount = &count;
   const unsigned int* pCapacity = &capacity;

   void* pNull;
   memset(&pNull, 0, sizeof(pNull));

   dst->m_uiCount = *pCount;
   dst->m_uiCapacity = *pCapacity;
   dst->mpPrev = pNull;
}
}   // namespace f4m_14213c8b0

// @f4 0x14213c8d0
namespace f4m_14213c8d0 {
// src: PC_PDB_2019 0x14213c8d0

namespace Scaleform
{
    namespace Render
    {
        // A width and a height.
        template <class T>
        class Size
        {
        public:
            // src: PC_PDB_2019 0x14213c8d0
            void SetSize(const Size<T>& sz)
            {
                T width = sz.Width;
                T height = sz.Height;
                Width = width;
                Height = height;
            }

            T Width;
            T Height;
        };

        template class Size<unsigned long>;
    }
}
}   // namespace f4m_14213c8d0

// @f4 0x14213c8e0
namespace f4m_14213c8e0 {
namespace Scaleform {
namespace Render {

template <class T>
class Size
{
public:
    T Width;
    T Height;

    void SetSize(T val);
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x14213c8e0
void Scaleform::Render::Size<unsigned long>::SetSize(unsigned long val)
{
    Width = val;
    Height = val;
}
}   // namespace f4m_14213c8e0

// @f4 0x14213c8f0
namespace f4m_14213c8f0 {
// Writes a 32-bit value through the given pointer.
void FUN_14213c8f0(int* target, int value)
{
    *target = value;
}
}   // namespace f4m_14213c8f0

// @f4 0x14213c900
namespace f4m_14213c900 {
// Writes a 32-bit value through the given pointer.
void FUN_14213c900(int* target, int value)
{
    *target = value;
}
}   // namespace f4m_14213c900

// @f4 0x14213c910
namespace f4m_14213c910 {
struct Obj_14213c910
{
    __int64 f;
};

void FUN_14213c910(Obj_14213c910* p, __int64 v)
{
    p->f = v;
}
}   // namespace f4m_14213c910

// @f4 0x14213c920
namespace f4m_14213c920 {
// src: PC_PDB_2019 0x14213c920
namespace Scaleform { namespace Alg { namespace ByteUtil { unsigned char SystemToLE(unsigned char); } } }

unsigned char Scaleform::Alg::ByteUtil::SystemToLE(unsigned char value)
{
    return value;
}
}   // namespace f4m_14213c920

// @f4 0x14213c930
namespace f4m_14213c930 {
// src: PC_PDB_2019 0x14213c930
namespace Scaleform { namespace Alg { namespace ByteUtil { unsigned short SystemToLE(unsigned short); } } }

unsigned short Scaleform::Alg::ByteUtil::SystemToLE(unsigned short value)
{
    return value;
}
}   // namespace f4m_14213c930

// @f4 0x14213c940
namespace f4m_14213c940 {
// src: PC_PDB_2019 0x14213c940  long Scaleform::Alg::ByteUtil::SystemToLE(long v)
int FUN_14213c940(int v)
{
    return v;
}
}   // namespace f4m_14213c940

// @f4 0x14213c950
namespace f4m_14213c950 {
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
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
};


void FUN_14213c950(Object* apArg1)
{
    apArg1->m28->vf24();
}
}   // namespace f4m_14213c950

// @f4 0x14213c960
namespace f4m_14213c960 {
// TextureImage and Image, Render_Image.h.

namespace Scaleform
{

// Base for classes with a virtual destructor and a thread-safe reference count.
class RefCountVImpl
{
protected:
    int RefCount;

public:
    RefCountVImpl() : RefCount(1) { }
    virtual ~RefCountVImpl() { }
    void AddRef() { ++RefCount; }
};

namespace Render
{

enum ImageFormat : uint32_t
{
    Image_None   = 0,
    Image_R8G8B8A8 = 1,
};

// Pointer that can be exchanged atomically.
template<class T>
class AtomicPtr
{
    T* pValue;

public:
    AtomicPtr() : pValue(0) { }
    explicit AtomicPtr(T* pvalue) : pValue(pvalue) { }

    T* Exchange_NoSync(T* pvalue)
    {
        union PtrBits { T* ptr; int64_t bits; } old, next;
        next.ptr = pvalue;
        old.bits = _InterlockedExchange64((int64_t*)&pValue, next.bits);
        return old.ptr;
    }
};

class Image;

// Scaleform::RefCountVImpl::Release of the texture it is given.
extern "C" void FUN_14210ec90(void* self);

// Hardware texture held by an image.
class Texture : public RefCountVImpl
{
public:
    virtual bool        Initialize() = 0;
    virtual bool        IsValid() const = 0;
    virtual Image*      GetImage() const = 0;
    virtual ImageFormat GetFormat() const = 0;
    virtual ImageFormat GetImageFormat() const;
    virtual void        GetTextureSize() const = 0;
    virtual void        GetUVGenMatrix() const;

    // Notifies the texture that its image is about to be unavailable.
    virtual void        ImageLost();
};

class ImageBase : public RefCountVImpl
{
public:
    virtual ~ImageBase() { }
};

// Reference-counted image; pTexture may be released from another thread.
class Image : public ImageBase
{
public:
    enum TextureLossReason
    {
        TLR_ManagerDestroyed,
        TLR_DeviceLost,
        TLR_SwappedOut
    };

protected:
    AtomicPtr<Texture> pTexture;
    void*              pUpdateSync;
    void*              pInverseMatrix;

    // Releases the texture atomically with proper notification.
    void releaseTexture()
    {
        Texture* ptexture = pTexture.Exchange_NoSync(0);
        if (ptexture)
        {
            ptexture->ImageLost();
            FUN_14210ec90(ptexture);
        }
    }

public:
    virtual void TextureLost(TextureLossReason reason) = 0;
};

class TextureImage : public Image
{
    ImageFormat Format;
    int         SizeWidth;
    int         SizeHeight;
    uint32_t    Use;

public:
    // TextureImage can't be restored by default.
    virtual void TextureLost(TextureLossReason reason);
};

// src: PC_PDB_2019 0x14213c960
void TextureImage::TextureLost(TextureLossReason reason)
{
    releaseTexture();
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14213c960

// @f4 0x14213c9a0
namespace f4m_14213c9a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};


void* FUN_14213c9a0(Object* apArg1)
{
    void* value = apArg1->m8;
    apArg1->m8->m48 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return value;
}
}   // namespace f4m_14213c9a0

// @f4 0x14213c9c0
namespace f4m_14213c9c0 {
class ScaleformImage
{
public:
    void* m_pVtable;       // 0x00
    void* m_pRenderer;     // 0x08
    void* m_pTexture;      // 0x10
    unsigned int m_width;  // 0x18
    unsigned int m_height; // 0x1c
    unsigned int m_format; // 0x20
    unsigned int m_flags;  // 0x24
};

struct ScaleformImageData
{
    void* m_pPixels;       // 0x00
    unsigned char m_flags; // 0x08
};

class ScaleformRawImage : public ScaleformImage
{
public:
    ScaleformImageData Data; // 0x28
};

// src: PC_PDB_2019 0x14213c9c0
bool FUN_14213c9c0(ScaleformRawImage* apImage)
{
    apImage->Data.m_flags &= ~0x10;
    return true;
}
}   // namespace f4m_14213c9c0

// @f4 0x14213c9d0
namespace f4m_14213c9d0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_14213c9d0()
{
    return false;
}
}   // namespace f4m_14213c9d0

// @f4 0x14213c9e0
namespace f4m_14213c9e0 {
struct Handler_14213c9e0;

struct Dispatcher_14213c9e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0(Handler_14213c9e0* handler, bool flag);
};

struct Inner_14213c9e0
{
    uint64_t unk00;
    uint64_t unk08;
    Dispatcher_14213c9e0* dispatcher;
};

struct Handler_14213c9e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Inner_14213c9e0* inner20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* active48;
};

bool FUN_14213c9e0(Handler_14213c9e0* handler)
{
    if (handler->active48 == 0)
        return false;

    Inner_14213c9e0* inner = handler->inner20;
    Dispatcher_14213c9e0* dispatcher;
    if (inner != 0)
        dispatcher = inner->dispatcher;
    else
        dispatcher = 0;

    dispatcher->unkb0(handler, true);
    return true;
}
}   // namespace f4m_14213c9e0

// @f4 0x14213ca20
namespace f4m_14213ca20 {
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
    virtual void vf14();
};


void FUN_14213ca20(Object* apArg1)
{
    apArg1->m10->vf14();
}
}   // namespace f4m_14213ca20
