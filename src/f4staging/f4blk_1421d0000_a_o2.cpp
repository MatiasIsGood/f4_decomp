// src/f4staging/f4blk_1421d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <stddef.h>

// @f4 0x1421da280
namespace f4m_1421da280 {
namespace Scaleform { namespace Render
{
    template<typename T>
    class Matrix2x4Data
    {
    public:
        T M[2][4];
    };

    template<typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        Matrix2x4& SetParlToParl(const T* srcParl, const T* dstParl);

        // The rectangle as a parallelogram: its corners (x1,y1), (x2,y1) and (x2,y2).
        // src: PC_PDB_2019 0x1421da280
        Matrix2x4& SetRectToParl(T x1, T y1, T x2, T y2, const T* parl)
        {
            T src[6] = { x1, y1, x2, y1, x2, y2 };
            return SetParlToParl(src, parl);
        }
    };

    template Matrix2x4<float>& Matrix2x4<float>::SetRectToParl(float x1, float y1, float x2, float y2, const float* parl);
} }
}   // namespace f4m_1421da280

// @f4 0x1421da320
namespace f4m_1421da320 {
// virtual void Scaleform::Render::MorphInterpolator::SkipPathData(Scaleform::Render::ShapePosInfo* pos1) const
// src: PC_PDB_2019 0x1421da320
namespace Scaleform { namespace Render {

struct ShapePosInfo;

class ShapeDataInterface
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void SkipPathData(ShapePosInfo* pos) const;
};

class MorphShapeData
{
public:
    char pad[0x48];
    ShapeDataInterface Shape1;
    char pad2[0xb0 - 0x50];
    ShapeDataInterface Shape2;
};

class MorphInterpolator : public ShapeDataInterface
{
public:
    char pad[8];
    ShapeDataInterface* pShape;
    MorphShapeData* pMorph;
    unsigned int pad2;
    ShapePosInfo* Pos2() const { return (ShapePosInfo*)((char*)this + 0x24); }
    virtual void SkipPathData(ShapePosInfo* pos1) const;
};

// src: PC_PDB_2019 0x1421da320
void MorphInterpolator::SkipPathData(ShapePosInfo* pos1) const
{
    if (pMorph == 0)
    {
        pShape->SkipPathData(pos1);
        return;
    }
    pMorph->Shape1.SkipPathData(pos1);
    pMorph->Shape2.SkipPathData(Pos2());
}

}}
}   // namespace f4m_1421da320

// @f4 0x1421da370
namespace f4m_1421da370 {
struct Object_1421da370 {
    char* data;                  
    uint64_t count;              
    uint64_t capacity;           
};

struct Owner_1421da370 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint32_t dirty;              
    uint32_t unk14;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    Object_1421da370* buffer;    
};
void FUN_1421d9890(void*,void*,uint64_t);

void FUN_1421da370(Owner_1421da370* owner)
{
    uint64_t newCount = owner->buffer->count + 1;
    Object_1421da370* buffer = owner->buffer;

    if (newCount < buffer->count) {
        if (newCount < buffer->capacity / 2)
            FUN_1421d9890((void*)buffer, (void*)buffer, newCount);
    } else if (newCount > buffer->capacity) {
        FUN_1421d9890((void*)buffer, (void*)buffer, newCount + newCount / 4);
    }

    char* data = buffer->data;
    buffer->count = newCount;
    data[newCount - 1] = 0;
    owner->dirty = 1;
}
}   // namespace f4m_1421da370

// @f4 0x1421da3f0
namespace f4m_1421da3f0 {
namespace Scaleform
{

struct ArrayDefaultPolicy
{
    size_t Capacity;
    size_t GetMinCapacity() const { return Capacity >> 1; }
    size_t GetCapacity() const { return Capacity; }
};

template <typename T, int SID>
struct AllocatorLH_POD
{
};

template <typename T, typename Allocator, typename SizePolicy>
class ArrayDataBase
{
public:
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, size_t newCapacity);

    T* ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < Policy.GetMinCapacity())
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        T* data = Data;
        Size = newSize;
        return data;
    }
};

template <typename T, unsigned int SID, typename SizePolicy>
class ArrayLH_POD
{
public:
    ArrayDataBase<T, AllocatorLH_POD<T, SID>, SizePolicy> Data;

    void PushBack(const T& val)
    {
        size_t newSize = Data.Size + 1;
        T* elements = Data.ResizeNoConstruct(this, newSize);
        elements[newSize - 1] = val;
    }
};

namespace Render
{

struct FillStyleType;
struct StrokeStyleType;

template <typename ContainerType>
class PathDataEncoder
{
public:
    ContainerType* Data;

    PathDataEncoder(ContainerType* data) : Data(data) {}

    void WriteUInt8(unsigned char v) { Data->PushBack(v); }
    unsigned int WriteUInt30(unsigned int v);
};

class ShapeDataInterface
{
public:
    void* vftable;
    size_t refCount;
};

template <typename ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
    enum DataStatus
    {
        Status_Clean = 0,
        Status_Layer = 1,
        Status_Path = 2
    };

    DataStatus Status;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Fills;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Strokes;
    ContainerType* Data;
    unsigned int StartingPos;
    float StartX;
    float StartY;
    float LastX;
    float LastY;

    void StartLayer();
    void StartPath(unsigned int leftStyle, unsigned int rightStyle, unsigned int strokeStyle);
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421da3f0
void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::StartPath(
    unsigned int leftStyle, unsigned int rightStyle, unsigned int strokeStyle)
{
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>* data = Data;
    PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > encoder(data);
    if (Status == Status_Clean)
        StartLayer();

    data->PushBack(1);
    encoder.WriteUInt30(leftStyle);
    encoder.WriteUInt30(rightStyle);
    encoder.WriteUInt30(strokeStyle);
    Status = Status_Path;
}
}   // namespace f4m_1421da3f0

// @f4 0x1421da550
namespace f4m_1421da550 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_14236cb20(void*);

void FUN_1421da550(Object* apArg1)
{
    FUN_14236cb20(apArg1->m8);
}
}   // namespace f4m_1421da550

// @f4 0x1421da560
namespace f4m_1421da560 {
void FUN_1421da560(int64_t argument1,float *argument2,float *argument3)
{
  float value1;
  float value2;
  float *value3;

  value3 = *(float **)(argument1 + 8);
  value1 = *argument2;
  value2 = *argument3;
  *argument2 = value2 * value3[1] + value1 * *value3 + value3[3];
  *argument3 = value2 * value3[5] + value1 * value3[4] + value3[7];
  return;
}
}   // namespace f4m_1421da560

// @f4 0x1421da5b0
namespace f4m_1421da5b0 {
// A view over a byte table: the table pointer sits at offset 0.
class ByteTable {
public:
    unsigned char FUN_1421da5b0(size_t index);

    unsigned char* entries;
};

// Returns the byte at the given index in the table.
unsigned char ByteTable::FUN_1421da5b0(size_t index)
{
    return entries[index];
}
}   // namespace f4m_1421da5b0

// @f4 0x1421da5c0
namespace f4m_1421da5c0 {
namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 capacity;  // +0
};

template<class T, class P>
struct ArrayDataBase {
    T* data;                 // +0
    unsigned __int64 size;   // +8
    P policy;                // +0x10
};

template<class T, int N, class P>
struct ArrayLH_POD {
    ArrayDataBase<T, P> Data;  // +0
};

namespace Render {

template<class T>
struct PathDataEncoder {
    T* Data;  // +0
    void WriteChar(char v);
};

}  // namespace Render
}  // namespace Scaleform

extern "C" void FUN_1421d9890(void* dataArray, void* owner, unsigned __int64 newCapacity);

// src: PC_PDB_2019 0x1421da5c0
void Scaleform::Render::PathDataEncoder<
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>
>::WriteChar(char v) {
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* data = Data;
    unsigned __int64 newSize = data->Data.size + 1;
    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (newSize < data->Data.size) {
        if (newSize < (data->Data.policy.capacity >> 1))
            FUN_1421d9890(&data->Data, data, newSize);
    } else {
        if (newSize > data->Data.policy.capacity)
            FUN_1421d9890(&data->Data, data, newSize + (newSize >> 2));
    }

    unsigned char* buffer = data->Data.data;
    data->Data.size = newSize;
    buffer[newSize - 1] = (unsigned char)v;
}
}   // namespace f4m_1421da5c0

// @f4 0x1421da630
namespace f4m_1421da630 {
// src: PC_PDB_2019 0x1421da630 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* owner, unsigned __int64 capacity);

        // grows by a quarter, gives memory back once under half full
        void ResizeNoConstruct(const void* owner, unsigned __int64 newCount)
        {
            const unsigned __int64 current = Size;
            if (newCount < current)
            {
                if (newCount < (Policy.GetCapacity() >> 1))
                {
                    Reserve(owner, newCount);
                }
            }
            else if (newCount > Policy.GetCapacity())
            {
                Reserve(owner, newCount + (newCount >> 2));
            }
            Size = newCount;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, ValueType, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        typedef T ValueType;

        void PushBack(const T& item)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, item);
        }
    };

    // src: PDB 1.10.155 (member, PushBack)
    template <class Storage>
    class ArrayBase
    {
    public:
        typedef typename Storage::ValueType ValueType;

        void PushBack(const ValueType& item) { Data.PushBack(item); }

        Storage Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteFloat)
        template <>
        class PathDataEncoder<ArrayLH_POD<unsigned char, 2> > : public PathDataPackerTypes
        {
        public:
            void WriteFloat(float v);

            ArrayLH_POD<unsigned char, 2>* Data;
        };

        void PathDataEncoder<ArrayLH_POD<unsigned char, 2> >::WriteFloat(float v)
        {
            // the float goes out as its four raw bytes, in memory order
            const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&v);
            Data->PushBack(bytes[0]);
            Data->PushBack(bytes[1]);
            Data->PushBack(bytes[2]);
            Data->PushBack(bytes[3]);
        }
    }
}
}   // namespace f4m_1421da630

// @f4 0x1421da790
namespace f4m_1421da790 {
namespace Scaleform {
struct ArrayDefaultPolicy {
  size_t Capacity;
};
template <int Stat> struct AllocatorBaseLH {};
template <class T> struct ConstructorPOD {
  static void Construct(void *dst, const T &val) {
    *static_cast<T *>(dst) = val;
  }
};
template <class T, int Stat>
struct AllocatorLH_POD : AllocatorBaseLH<Stat>, ConstructorPOD<T> {};
template <class T, class Allocator, class SizePolicy> struct ArrayDataBase {
public:
  T *Data;
  size_t Size;
  SizePolicy Policy;
  size_t GetSize() const { return Size; }
  void Reserve(const void *, size_t);
  void ResizeNoConstruct(const void *heap, size_t newSize) {
    if (newSize < Size) {
      if (newSize < (Policy.Capacity >> 1))
        Reserve(heap, newSize);
    } else if (newSize > Policy.Capacity) {
      Reserve(heap, newSize + (newSize >> 2));
    }
    Size = newSize;
  }
};
template <class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
  typedef T ValueType;
  void PushBack(const T &val) {
    this->ResizeNoConstruct(this, this->GetSize() + 1);
    T *const &data = this->Data;
    Allocator::Construct(&data[this->GetSize() - 1], val);
  }
};
template <class D> class ArrayBase {
  D Data;

public:
  void PushBack(const typename D::ValueType &val) { Data.PushBack(val); }
};
template <class T, int Stat, class Policy>
class ArrayLH_POD
    : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Stat>, Policy>> {};
namespace Render {
template <class Container> class PathDataEncoder {
  Container *Data;

public:
  unsigned WriteUInt30(unsigned);
};
typedef ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> PathBytes;
template <>
// src: PC_PDB_2019 0x1421da790
unsigned PathDataEncoder<PathBytes>::WriteUInt30(unsigned v) {
  if (v <= 0x3fu) {
    Data->PushBack(static_cast<unsigned char>(v << 2));
    return 1;
  }
  if (v <= 0x3fffu) {
    Data->PushBack(static_cast<unsigned char>((v << 2) | 1));
    Data->PushBack(static_cast<unsigned char>(v >> 6));
    return 2;
  }
  if (v <= 0x3fffffu) {
    Data->PushBack(static_cast<unsigned char>((v << 2) | 2));
    Data->PushBack(static_cast<unsigned char>(v >> 6));
    Data->PushBack(static_cast<unsigned char>(v >> 14));
    return 3;
  }
  Data->PushBack(static_cast<unsigned char>((v << 2) | 3));
  Data->PushBack(static_cast<unsigned char>(v >> 6));
  Data->PushBack(static_cast<unsigned char>(v >> 14));
  Data->PushBack(static_cast<unsigned char>(v >> 22));
  return 4;
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421da790
