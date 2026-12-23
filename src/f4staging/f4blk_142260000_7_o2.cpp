// src/f4staging/f4blk_142260000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142267000
namespace f4m_142267000 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawingContext.cpp, DrawingContext::NewPath
// src: PC_PDB_2019 0x142267000

namespace Scaleform { namespace GFx {

enum
{
    State_NewShapeFlag = 0x01,
    State_NeedEndPath  = 0x08,
    State_Dirty        = 0x80
};

enum ShapePathType
{
    Shape_NewLayer = 2,
    Shape_NewPath  = 1
};

struct ShapePosInfo
{
    unsigned char Bytes[56];
};

struct PackedShape
{
    void FUN_142268320(ShapePosInfo* pos, ShapePathType pathType, unsigned fillStyle0,
                       unsigned fillStyle1, unsigned strokeStyle, float x, float y);
};

class DrawingContext
{
public:
    unsigned char  Head[56];
    PackedShape*   Shapes;
    unsigned char  Mid[56];
    unsigned       StrokeStyle;
    unsigned       FillStyle0;
    unsigned       FillStyle1;
    ShapePosInfo   PosInfo;
    float          Ex;
    float          Ey;
    float          StX;
    float          StY;
    unsigned char  States;

    bool FUN_1422658b0(bool newShapeFlag);
    void NewPath(float x, float y);
};

void DrawingContext::NewPath(float x, float y)
{
    FUN_1422658b0((States & State_NewShapeFlag) != 0);
    if (States & State_NewShapeFlag)
        Shapes->FUN_142268320(&PosInfo, Shape_NewLayer, FillStyle0, FillStyle1, StrokeStyle, x, y);
    else
        Shapes->FUN_142268320(&PosInfo, Shape_NewPath, FillStyle0, FillStyle1, StrokeStyle, x, y);
    States &= ~State_NewShapeFlag;
    States |= State_NeedEndPath;
    Ex = x;
    Ey = y;
    States |= State_Dirty;
}

} }
}   // namespace f4m_142267000

// @f4 0x1422670a0
namespace f4m_1422670a0 {
struct Inner_1422670a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual int unk18();
};

struct Outer_1422670a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Inner_1422670a0* inner;   
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    int unk78;                
};

bool FUN_1422670a0(Outer_1422670a0* outer)
{
    if (outer->inner->unk18() && outer->unk78 != 0)
        return false;
    return true;
}
}   // namespace f4m_1422670a0

// @f4 0x1422670d0
namespace f4m_1422670d0 {
extern void FUN_1421d55a0(uint64_t, uint64_t);
extern void FUN_1421d9ea0(uint64_t, uint64_t, uint64_t);

void FUN_1422670d0(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_1421d9ea0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + (argument1[1] * 5 + -5) * 8;
  if (value1 != 0) {
    FUN_1421d55a0((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1422670d0

// @f4 0x142267130
namespace f4m_142267130 {
extern void FUN_1421d55a0(uint64_t, uint64_t);
extern void FUN_1421d9ea0(uint64_t, uint64_t, uint64_t);

void FUN_142267130(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_1421d9ea0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + (argument1[1] * 5 + -5) * 8;
  if (value1 != 0) {
    FUN_1421d55a0((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_142267130

// @f4 0x142267180
namespace f4m_142267180 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    template<class T, int SID>
    struct AllocatorDH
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
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x142267180
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<unsigned char, AllocatorDH<unsigned char, 2>, ArrayDefaultPolicy>::PushBack(const unsigned char& val);
}
}   // namespace f4m_142267180

// @f4 0x1422671f0
namespace f4m_1422671f0 {
struct Source_1422671f0 {
    uint8_t unk00[0x10];     
    uint64_t unk10;          
    uint8_t unk18[0x14];     
    float scale;             
};

struct Target_1422671f0 {
    uint8_t unk00[0x0c];     
    int32_t x;               
    int32_t y;               
};

struct Local_1422671f0 {
    uint64_t unk00;          
    float scale;             
};

void FUN_142269070(Local_1422671f0* arg, int left, int top, int right, int bottom);

void FUN_1422671f0(Source_1422671f0* source, Target_1422671f0* target,
                   float leftX, float topY, float rightX, float bottomY)
{
    float scale = source->scale;
    Local_1422671f0 local;
    local.scale = scale;
    local.unk00 = source->unk10;

    int rightDelta = (int)(scale * rightX) - target->x;
    int bottomDelta = (int)(scale * bottomY) - target->y;
    int leftDelta = (int)(scale * leftX) - target->x;
    int topDelta = (int)(scale * topY) - target->y;

    FUN_142269070(&local, leftDelta, topDelta, rightDelta, bottomDelta);

    target->x += rightDelta;
    target->y += bottomDelta;
}
}   // namespace f4m_1422671f0

// @f4 0x142267280
namespace f4m_142267280 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID, class SizePolicy>
class ArrayDH
{
public:
    T* Data;
    uint64_t Size;
    uint64_t Capacity;
};

namespace Render {

struct ShapePosInfo
{
    unsigned int Pos;           // 0x00
    int StartX;                 // 0x04
    int StartY;                 // 0x08
    int LastX;                  // 0x0c
    int LastY;                  // 0x10
    unsigned int FillBase;
    unsigned int StrokeBase;
    unsigned int NumFillBits;
    unsigned int NumStrokeBits;
    unsigned int Fill0;
    unsigned int Fill1;
    unsigned int Stroke;
    float Sfactor;              // 0x30
    bool Initialized;           // 0x34
};

template <class ContainerType>
class PathDataEncoder
{
public:
    unsigned int WriteQuad(int dcx, int dcy, int dax, int day);
    ContainerType* pData;
};

template <class ContainerType>
class ShapeDataPackedEncoder
{
public:
    void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay);
    PathDataEncoder<ContainerType> Encoder;
    float Multiplier;
};

// src: PC_PDB_2019 0x142267280
template <>
void ShapeDataPackedEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
{
    int iax = (int)(ax * Multiplier);
    int iay = (int)(ay * Multiplier);
    iax -= pos->LastX;
    iay -= pos->LastY;
    int icx = (int)(cx * Multiplier) - pos->LastX;
    int icy = (int)(cy * Multiplier) - pos->LastY;
    Encoder.WriteQuad(icx, icy, iax, iay);
    pos->LastX += iax;
    pos->LastY += iay;
}

}
}
}   // namespace f4m_142267280

// @f4 0x142267930
namespace f4m_142267930 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_142267940(void*);

void FUN_142267930(Object* apArg1)
{
    FUN_142267940(&apArg1->m18);
}
}   // namespace f4m_142267930

// @f4 0x142267940
namespace f4m_142267940 {
namespace Scaleform {
struct ArrayDefaultPolicy;
template <class T, int Stat, class Policy> class ArrayDH;

namespace Render {
enum PathEdgeType { Edge_EndPath, Edge_LineTo, Edge_QuadTo, Edge_CubicTo };

struct ShapePosInfo {
    unsigned int Pos;
    int StartX;
    int StartY;
    int LastX;
    int LastY;
    unsigned int FillBase;
    unsigned int StrokeBase;
    unsigned int NumFillBits;
    unsigned int NumStrokeBits;
    unsigned int Fill0;
    unsigned int Fill1;
    unsigned int Stroke;
    float Sfactor;
    bool Initialized;
};

template <class Container> class PathDataDecoder {
public:
    unsigned int ReadEdge(unsigned int pos, int* edge) const;

private:
    const Container* Data;
};

template <class Container> class ShapeDataPackedDecoder {
public:
    PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const;

private:
    enum PackedEdgeType { Edge_HLine, Edge_VLine, Edge_Line, Edge_Quad };

    PathDataDecoder<Container> Decoder;
    float Scale;
};

// src: PC_PDB_2019 0x142267940
template <>
PathEdgeType ShapeDataPackedDecoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::ReadEdge(
    ShapePosInfo* pos, float* coordinates) const {
    int edge[5];
    pos->Pos += Decoder.ReadEdge(pos->Pos, edge);
    switch (edge[0]) {
    case Edge_HLine:
        pos->LastX += edge[1];
        break;
    case Edge_VLine:
        pos->LastY += edge[1];
        break;
    case Edge_Line:
        pos->LastX += edge[1];
        pos->LastY += edge[2];
        break;
    case Edge_Quad: {
        edge[1] += pos->LastX;
        edge[3] += pos->LastX;
        edge[2] += pos->LastY;
        edge[4] += pos->LastY;
        coordinates[0] = float(edge[1]) * Scale;
        coordinates[1] = float(edge[2]) * Scale;
        coordinates[2] = float(edge[3]) * Scale;
        coordinates[3] = float(edge[4]) * Scale;
        pos->LastX = edge[3];
        pos->LastY = edge[4];
        return Edge_QuadTo;
    }
    default:
        return Edge_EndPath;
    }
    coordinates[0] = float(pos->LastX) * Scale;
    coordinates[1] = float(pos->LastY) * Scale;
    return Edge_LineTo;
}
}
}
}   // namespace f4m_142267940

// @f4 0x142267a80
namespace f4m_142267a80 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_142267a90(void*);

void FUN_142267a80(Object* apArg1)
{
    FUN_142267a90(&apArg1->m18);
}
}   // namespace f4m_142267a80

// @f4 0x142267a90
namespace f4m_142267a90 {
// src: PC_PDB_2019 0x142267a90
// Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayDH<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadPathInfo(ShapePosInfo*, float*, unsigned*)
// const, from Scaleform/GFx/GFx_DrawingContext.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the shape arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Array of plain data with a heap-allocated buffer.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_EndShape = 0,
    Shape_NewPath  = 1,
    Shape_NewLayer = 2
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

    unsigned ReadUInt15(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        if (!(t & 1))
        {
            *v = t >> 1;
            return 1;
        }
        *v = (t >> 1) | (pData->ValueAt(pos+1) << 7);
        return 2;
    }

    unsigned ReadUInt30(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        switch(t & 3)
        {
        case 0:
            *v = t >> 2;
            return 1;

        case 1:
            t  = t >> 2;
            *v = t | (pData->ValueAt(pos+1) << 6);
            return 2;

        case 2:
            t  = t >> 2;
            t  = t | (pData->ValueAt(pos+1) << 6);
            *v = t | (pData->ValueAt(pos+2) << 14);
            return 3;
        }
        t  = t >> 2;
        t  = t | (pData->ValueAt(pos+1) << 6);
        t  = t | (pData->ValueAt(pos+2) << 14);
        *v = t | (pData->ValueAt(pos+3) << 22);
        return 4;
    }

    unsigned ReadSInt30(unsigned pos, int* v) const;

private:
    const ContainerType* pData;
};

// Packed shape data: a byte container plus the multiplier that turns the
// stored integer coordinates into floats.
template<class ContainerType>
class ShapeDataPackedDecoder
{
    enum DataTags
    {
        Tag_EndShape = 0,
        Tag_NewPath  = 1,
        Tag_NewLayer = 2
    };

public:
    ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord,
                               unsigned* styles) const;

private:
    PathDataDecoder<ContainerType> Decoder;
    float                          OneOverMultiplier;
};

//------------------------------------------------------------------------
template<class ContainerType>
ShapePathType ShapeDataPackedDecoder<ContainerType>::ReadPathInfo(
    ShapePosInfo* pos, float* coord, unsigned* styles) const
{
    unsigned tag;
    pos->Pos += Decoder.ReadUInt15(pos->Pos, &tag);
    if (tag != Tag_EndShape)
    {
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[0]);
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[1]);
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[2]);
        pos->Pos += Decoder.ReadSInt30(pos->Pos, &pos->StartX);
        pos->Pos += Decoder.ReadSInt30(pos->Pos, &pos->StartY);

        pos->LastX = pos->StartX;
        pos->LastY = pos->StartY;
        coord[0] = pos->StartX * OneOverMultiplier;
        coord[1] = pos->StartY * OneOverMultiplier;
    }
    return (ShapePathType)tag;
}

template class ShapeDataPackedDecoder<
    ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace f4m_142267a90

// @f4 0x142267d50
namespace f4m_142267d50 {
extern "C" const unsigned char DAT_142edf4a0[16];

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    const T& operator[](size_t index) const { return Data[index]; }
    T* Data;
    size_t Size;
};

namespace Render {
class PathDataPackerTypes {};

template <class ContainerType>
class PathDataDecoder : public PathDataPackerTypes {
public:
    unsigned ReadRawEdge(unsigned pos, unsigned char* data) const;
    const ContainerType* Data;
};

// src: PC_PDB_2019 0x142267d50
template <>
unsigned PathDataDecoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::ReadRawEdge(unsigned pos, unsigned char* data) const
{
    unsigned i;
    data[0] = (*Data)[pos++];
    unsigned nb = DAT_142edf4a0[data[0] & 0xF];
    ++data;
    for (i = 0; i < nb; ++i) {
        *data++ = (*Data)[pos++];
    }
    return nb + 1;
}
}
}
}   // namespace f4m_142267d50

// @f4 0x142267dc0
namespace f4m_142267dc0 {
namespace Scaleform
{
    struct ArrayDefaultPolicy {};

    template <class T, int SID, class Policy>
    class ArrayDH
    {
    public:
        const T& operator[](unsigned int i) const { return Data[i]; }
        T* Data;
    };

    namespace Render
    {
        struct PathDataPackerTypes {};

        template <class ArrayType>
        class PathDataDecoder : public PathDataPackerTypes
        {
        public:
            unsigned int ReadSInt30(unsigned int pos, int* v) const;
            const ArrayType* Data;
        };

        // src: PC_PDB_2019 0x142267dc0
        template <class ArrayType>
        unsigned int PathDataDecoder<ArrayType>::ReadSInt30(unsigned int pos, int* v) const
        {
            const unsigned char* d = &(*Data)[0];
            int b = (signed char)d[pos];
            switch (b & 3)
            {
            case 0:
                *v = (b >> 2);
                return 1;
            case 1:
                *v = ((signed char)d[pos + 1] << 6) | ((b >> 2) & 0x3f);
                return 2;
            case 2:
                *v = ((((signed char)d[pos + 2] << 8) | d[pos + 1]) << 6) | ((b >> 2) & 0x3f);
                return 3;
            default:
                *v = (((((signed char)d[pos + 3] << 8) | d[pos + 2]) << 8 | d[pos + 1]) << 6) | ((b >> 2) & 0x3f);
                return 4;
            }
        }
    }
}

template unsigned int Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::ReadSInt30(unsigned int, int*) const;
}   // namespace f4m_142267dc0

// @f4 0x142267e70
namespace f4m_142267e70 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef size_t UPInt;

    class MemoryHeap;
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        const T& operator[](UPInt index) const { return Data.Data[index]; }

        struct
        {
            T* Data;
            UPInt Size;
            SizePolicy Policy;
            MemoryHeap* pHeap;
        } Data;
    };

    namespace Render
    {
        class PathDataPackerTypes
        {
        };

        template<class ContainerType>
        class PathDataDecoder : public PathDataPackerTypes
        {
        public:
            unsigned ReadUInt15(unsigned pos, unsigned* v) const;

            const ContainerType* Data;
        };
    }
}

// Decodes an unsigned value stored in 1-2 bytes: bit 0 of the first byte says whether a second byte follows.
// src: PC_PDB_2019 0x142267e70
template<class ContainerType>
unsigned Scaleform::Render::PathDataDecoder<ContainerType>::ReadUInt15(unsigned pos, unsigned* v) const
{
    const ContainerType& data = *Data;
    unsigned t = data[pos];
    if ((t & 1) == 0)
    {
        *v = t >> 1;
        return 1;
    }
    *v = (t >> 1) | (data[pos + 1] << 7);
    return 2;
}

template unsigned Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::ReadUInt15(unsigned pos, unsigned* v) const;
}   // namespace f4m_142267e70

// @f4 0x142267eb0
namespace f4m_142267eb0 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef size_t UPInt;

    class MemoryHeap;
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        const T& operator[](UPInt index) const { return Data.Data[index]; }

        struct
        {
            T* Data;
            UPInt Size;
            SizePolicy Policy;
            MemoryHeap* pHeap;
        } Data;
    };

    namespace Render
    {
        class PathDataPackerTypes
        {
        };

        template<class ContainerType>
        class PathDataDecoder : public PathDataPackerTypes
        {
        public:
            unsigned ReadUInt30(unsigned pos, unsigned* v) const;

            const ContainerType* Data;
        };
    }
}

// Decodes an unsigned value stored in 1-4 bytes: the low two bits of the first byte give the extra byte count.
// src: PC_PDB_2019 0x142267eb0
template<class ContainerType>
unsigned Scaleform::Render::PathDataDecoder<ContainerType>::ReadUInt30(unsigned pos, unsigned* v) const
{
    const ContainerType& data = *Data;
    unsigned t = data[pos];
    switch (t & 3)
    {
    case 0:
        *v = t >> 2;
        return 1;
    case 1:
        *v = (t >> 2) | (data[pos + 1] << 6);
        return 2;
    case 2:
        *v = (t >> 2) | (data[pos + 1] << 6) | (data[pos + 2] << 14);
        return 3;
    }
    *v = (t >> 2) | (data[pos + 1] << 6) | (data[pos + 2] << 14) | (data[pos + 3] << 22);
    return 4;
}

template unsigned Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::ReadUInt30(unsigned pos, unsigned* v) const;
}   // namespace f4m_142267eb0

// @f4 0x142267f50
namespace f4m_142267f50 {
void FUN_142267f50(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 0x18) = argument1[1];
  *(int64_t *)(argument1[1] + 0x10) = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace f4m_142267f50

// @f4 0x142267f80
namespace f4m_142267f80 {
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
struct AllocatorDH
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
// src: PC_PDB_2019 0x142267f80
template <>
void ArrayDataBase<unsigned char, AllocatorDH<unsigned char, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<unsigned char, 2> Allocator;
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
            Data = (unsigned char*)Allocator::Realloc(Data, sizeof(unsigned char) * newCapacity);
        } else {
            Data = (unsigned char*)Allocator::Alloc(pheapAddr, sizeof(unsigned char) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142267f80
