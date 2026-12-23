// src/f4staging/f4blk_142260000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142268020
namespace f4m_142268020 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_142267f80(ArrData* self, void* heap, uint64_t newCap);

void target_142268020(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_142267f80(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_142267f80(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_142268020

// @f4 0x142268250
namespace f4m_142268250 {
namespace Scaleform {

class RefCountVImpl;

}

void FUN_14210ebf0(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::AddRef
void FUN_14210ec90(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::Release

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorLH
{
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heapAddr, size_t newSize) throw();

    T* Data;
    size_t Size;
    Policy policy;
};

template <class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (p)
            FUN_14210ebf0(p);
        if (pObject)
            FUN_14210ec90(pObject);
        pObject = p;
        return *this;
    }
    C* pObject;
};

namespace Render {

struct FillStyleType
{
    FillStyleType(const FillStyleType& src) throw() : Color(src.Color)
    {
        if (src.pFill.pObject)
            FUN_14210ebf0(src.pFill.pObject);
        pFill.pObject = src.pFill.pObject;
    }

    uint32_t Color;
    Ptr<RefCountVImpl> pFill;
};

}

namespace GFx {

struct PackedShape
{
    unsigned AddFillStyle(const Render::FillStyleType& style)
    {
        FillStyles.ResizeNoConstruct(&FillStyles, FillStyles.Size + 1);
        Render::FillStyleType* p = FillStyles.Data + FillStyles.Size - 1;
        if (p)
            new (p) Render::FillStyleType(style);
        return (unsigned)FillStyles.Size;
    }
    char pad00[0x30];
    ArrayDataBase<Render::FillStyleType, AllocatorLH<Render::FillStyleType, 2>, ArrayDefaultPolicy> FillStyles;    // 0x30
};

class DrawingContext
{
public:
    unsigned int SetNewFill();

    char pad00[0x38];
    PackedShape* Shapes;                // 0x38
    Render::FillStyleType mFillStyle;   // 0x40
    char pad50[0x7c - 0x50];
    uint32_t FillStyle0;                // 0x7c
    uint32_t FillStyle1;                // 0x80
};

// src: PC_PDB_2019 0x142268250
unsigned int DrawingContext::SetNewFill()
{
    mFillStyle.Color = 0;
    mFillStyle.pFill = 0;
    FillStyle0 = Shapes->AddFillStyle(mFillStyle);
    FillStyle1 = 0;
    return FillStyle0;
}

}}
}   // namespace f4m_142268250

// @f4 0x142268320
namespace f4m_142268320 {
struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x14];
    float m2c;
};

struct Object2
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    int m10;
};

struct StackObj20
{
    void* m0;
    float m8;
};

void FUN_14226a5d0(void*, int, int, int);
void FUN_14226a720(void*, int);
void FUN_14226a220(void*, int);

void FUN_142268320(Object* apArg1, Object2* apArg2, int apArg3, int apArg4, int apArg5, int apArg6, float apArg7, float apArg8)
{
    StackObj20 tmp;
    void* value = apArg1->m10;
    tmp.m8 = apArg1->m2c;
    float value2 = apArg1->m2c;
    tmp.m0 = value;
    FUN_14226a5d0(&tmp, apArg3, apArg3, apArg4);
    FUN_14226a720(&tmp, apArg4);
    FUN_14226a720(&tmp, apArg5);
    FUN_14226a720(&tmp, apArg6);
    int x = (int)(value2 * apArg7);
    apArg2->mc = x;
    apArg2->m4 = x;
    FUN_14226a220(&tmp, x);
    int y = (int)(value2 * apArg8);
    apArg2->m10 = y;
    apArg2->m8 = y;
    FUN_14226a220(&tmp, y);
}
}   // namespace f4m_142268320

// @f4 0x1422683d0
namespace f4m_1422683d0 {
// src: PC_PDB_2019 0x1422683d0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    struct ArrayDefaultPolicy;

    template <class, int, class> class ArrayDH;

    namespace Render
    {
        struct ShapePosInfo
        {
            uint8_t unknown000[0x4];
            int StartX;
            int StartY;
            int LastX;
            int LastY;
        };

        enum ShapePathType
        {
        };

        struct PathDataPackerTypes
        {
        };

        template <class> class PathDataEncoder;
        template <class> class ShapeDataPackedEncoder;

        template <>
        class PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            // src: PC_PDB_2019 0x14226a5d0
            unsigned WriteUInt15(unsigned v);
            // src: PC_PDB_2019 0x14226a720
            unsigned WriteUInt30(unsigned v);
            // src: PC_PDB_2019 0x14226a220
            unsigned WriteSInt30(int v);

            ArrayDH<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        template <>
        class ShapeDataPackedEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >
        {
        public:
            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned leftStyle, unsigned rightStyle,
                           unsigned strokeStyle, float startX, float startY);

            PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > Encoder;
            float Multiplier;
        };

        void ShapeDataPackedEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::StartPath(
            ShapePosInfo* pos, ShapePathType type, unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle,
            float startX, float startY)
        {
            Encoder.WriteUInt15(type);
            Encoder.WriteUInt30(leftStyle);
            Encoder.WriteUInt30(rightStyle);
            Encoder.WriteUInt30(strokeStyle);
            pos->StartX = pos->LastX = int(startX * Multiplier);
            Encoder.WriteSInt30(pos->StartX);
            pos->StartY = pos->LastY = int(startY * Multiplier);
            Encoder.WriteSInt30(pos->StartY);
        }
    }
}
}   // namespace f4m_1422683d0

// @f4 0x142268460
namespace f4m_142268460 {
struct Element142268460_142268460
{
    uint32_t value;
    uint32_t unk04;
    void* unk08;
};

struct Container142268460_142268460
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Element142268460_142268460* elements;
};

void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

void FUN_142268460(Container142268460_142268460* container, uint32_t index, Element142268460_142268460* source)
{
    uint32_t value = source->value;
    size_t slot = (size_t)(index - 1) * 16;
    Element142268460_142268460* dest = (Element142268460_142268460*)((char*)container->elements + slot);
    dest->value = value;

    void* old = source->unk08;
    if (old != 0)
        FUN_14210ebf0(old);

    void* replaced = dest->unk08;
    if (replaced != 0)
        FUN_14210ec90(replaced);

    dest->unk08 = source->unk08;
}
}   // namespace f4m_142268460

// @f4 0x142268720
namespace f4m_142268720 {
struct Object_142268720
{
    uint8_t* data;              
    uint64_t count;             
    uint64_t capacity;          
    uint64_t unk18;             
};

struct Holder_142268720
{
    Object_142268720* buffer;   
};

void FUN_142267f80(Object_142268720* buffer, uint64_t tag, uint64_t newCapacity);

int FUN_142268720(Holder_142268720* holder)
{
    uint64_t newCount = holder->buffer->count;
    ++newCount;
    uint64_t tag = holder->buffer->unk18;
    Object_142268720* buffer = holder->buffer;

    if (newCount < buffer->count)
    {
        if (newCount < (buffer->capacity >> 1))
            FUN_142267f80(buffer, tag, newCount);
    }
    else
    {
        if (newCount > buffer->capacity)
            FUN_142267f80(buffer, tag, newCount + (newCount >> 2));
    }

    uint8_t* marker = buffer->data;
    buffer->count = newCount;
    int result = 1;
    --marker;
    marker += newCount;
    if (marker)
        *marker = 0xf;
    return result;
}
}   // namespace f4m_142268720

// @f4 0x142268790
namespace f4m_142268790 {
namespace Scaleform {
    struct ArrayDefaultPolicy {
        size_t Capacity;
    };

    template <typename T, int SID>
    struct AllocatorDH {};

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataBase {
        T* Data;
        size_t Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
            size_t oldSize = Size;
            if (newSize < oldSize) {
                if (newSize < Policy.Capacity / 2) {
                    Reserve(pheapAddr, newSize);
                }
            } else if (newSize > Policy.Capacity) {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }
    };

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
        const void* pHeap;

        void PushBack(const T& val) {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            ::new (this->Data + this->Size - 1) T(val);
        }
    };

    template <typename T, int SID, typename SizePolicy>
    class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> {};

    namespace Render {
        template <typename Container>
        class PathDataEncoder {
        public:
            Container* Data;
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteSInt30(int v);
            unsigned int WriteUInt30(unsigned int v);
        };
    }
}

// src: PC_PDB_2019 0x142268790
template <>
unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::WriteHLine(int x) {
    if (x >= -2048 && x <= 2047) {
        Data->PushBack(static_cast<uint8_t>(x << 4));
        Data->PushBack(static_cast<uint8_t>(x >> 4));
        return 2;
    }
    Data->PushBack(static_cast<uint8_t>((x << 4) | 1));
    Data->PushBack(static_cast<uint8_t>(x >> 4));
    Data->PushBack(static_cast<uint8_t>(x >> 12));
    Data->PushBack(static_cast<uint8_t>(x >> 20));
    return 3;
}
}   // namespace f4m_142268790

// @f4 0x1422689e0
namespace f4m_1422689e0 {
// src: PC_PDB_2019 0x1422689e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseDH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray)
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* place, const T& source) { ::new (place) T(source); }

        // destroys count elements, the last one first
        static void DestructArray(T* first, unsigned __int64 count)
        {
            T* last = first + (count - 1);
            for (unsigned __int64 done = 0; done < count; ++done)
            {
                last->~T();
                --last;
            }
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorDH : AllocatorBaseDH<Id>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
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

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }

        const MemoryHeap* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteLine)
        template <>
        class PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteLine(int x, int y);

            ArrayDH<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };


        // Appends one straight edge: a 4-bit edge code, then the two coordinates as signed values of the smallest
        // width that holds both (6, 10, 14 or 30 bits each), packed from the low bits up. Returns the number of
        // bytes written.
        unsigned int PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::WriteLine(int x, int y)
        {
            // src: PDB 1.10.155 (enumerators): masks of 2 and 6 bits
            enum
            {
                m2 = 3,
                m6 = 0x3F
            };

            // 6 bits each: edge code 4, two bytes
            if (x >= -32 && x <= 31 && y >= -32 && y <= 31)
            {
                Data->PushBack((unsigned char)((x << 4) | 4));
                Data->PushBack((unsigned char)(((x >> 4) & m2) | (y << 2)));
                return 2;
            }
            // 10 bits each: edge code 5, three bytes
            if (x >= -512 && x <= 511 && y >= -512 && y <= 511)
            {
                Data->PushBack((unsigned char)((x << 4) | 5));
                Data->PushBack((unsigned char)(((x >> 4) & m6) | (y << 6)));
                Data->PushBack((unsigned char)(y >> 2));
                return 3;
            }
            // 14 bits each: edge code 6, four bytes
            if (x >= -8192 && x <= 8191 && y >= -8192 && y <= 8191)
            {
                Data->PushBack((unsigned char)((x << 4) | 6));
                Data->PushBack((unsigned char)(x >> 4));
                Data->PushBack((unsigned char)(((x >> 12) & m2) | (y << 2)));
                Data->PushBack((unsigned char)(y >> 6));
                return 4;
            }

            // 30 bits each: edge code 7, eight bytes
            Data->PushBack((unsigned char)((x << 4) | 7));
            Data->PushBack((unsigned char)(x >> 4));
            Data->PushBack((unsigned char)(x >> 12));
            Data->PushBack((unsigned char)(x >> 20));
            Data->PushBack((unsigned char)(((x >> 28) & m2) | (y << 2)));
            Data->PushBack((unsigned char)(y >> 6));
            Data->PushBack((unsigned char)(y >> 14));
            Data->PushBack((unsigned char)(y >> 22));
            return 8;
        }
    }
}
}   // namespace f4m_1422689e0
