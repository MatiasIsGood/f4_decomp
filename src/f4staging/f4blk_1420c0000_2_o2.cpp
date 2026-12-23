// src/f4staging/f4blk_1420c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420c2030
namespace f4m_1420c2030 {
extern void FUN_142063420(uint64_t, uint64_t);
extern void FUN_1420cb170(uint64_t, uint64_t, uint64_t);

void FUN_1420c2030(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  FUN_1420cb170((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + -0x38 + argument1[1] * 0x38);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 0x18);
      *value1 = *value1 + 1;
    }
    *value2 = *argument2;
    value2[1] = argument2[1];
    FUN_142063420((uint64_t)(value2 + 2), (uint64_t)(argument2 + 2));
  }
  return;
}
}   // namespace f4m_1420c2030

// @f4 0x1420c20a0
namespace f4m_1420c20a0 {
extern void FUN_1420cb4b0(uint64_t, uint64_t, uint64_t);

void FUN_1420c20a0(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cb4b0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c20a0

// @f4 0x1420c2100
namespace f4m_1420c2100 {
extern void FUN_1420cb580(uint64_t, uint64_t, uint64_t);

void FUN_1420c2100(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cb580((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(int *)(value2 + 0x18) = *(int *)(value2 + 0x18) + 1;
    }
  }
  return;
}
}   // namespace f4m_1420c2100

// @f4 0x1420c2150
namespace f4m_1420c2150 {
extern void FUN_1420cb640(uint64_t, uint64_t, uint64_t);

void FUN_1420c2150(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cb640((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c2150

// @f4 0x1420c21b0
namespace f4m_1420c21b0 {
extern void FUN_1420cb7e0(uint64_t, uint64_t, uint64_t);

void FUN_1420c21b0(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cb7e0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c21b0

// @f4 0x1420c2210
namespace f4m_1420c2210 {
extern void FUN_1420cb8b0(uint64_t, uint64_t, uint64_t);

void FUN_1420c2210(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cb8b0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c2210

// @f4 0x1420c2270
namespace f4m_1420c2270 {
extern void FUN_1420cb980(uint64_t, uint64_t, uint64_t);

void FUN_1420c2270(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cb980((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c2270

// @f4 0x1420c22d0
namespace f4m_1420c22d0 {
extern void FUN_1420cba50(uint64_t, uint64_t, uint64_t);

void FUN_1420c22d0(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cba50((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c22d0

// @f4 0x1420c2330
namespace f4m_1420c2330 {
extern void FUN_1420cbb20(uint64_t, uint64_t, uint64_t);

void FUN_1420c2330(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cbb20((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c2330

// @f4 0x1420c2390
namespace f4m_1420c2390 {
extern void FUN_1420cbbf0(uint64_t, uint64_t, uint64_t);

void FUN_1420c2390(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cbbf0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c2390

// @f4 0x1420c23f0
namespace f4m_1420c23f0 {
extern void FUN_1420cbcc0(uint64_t, uint64_t, uint64_t);

void FUN_1420c23f0(int64_t *argument1,uint64_t *argument2)
{
  uint64_t *value1;
  int *value2;

  FUN_1420cbcc0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (uint64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (uint64_t *)0x0) {
    value2 = (int *)*argument2;
    if (value2 != (int *)0x0) {
      *value2 = *value2 + 1;
    }
    *value1 = *argument2;
  }
  return;
}
}   // namespace f4m_1420c23f0

// @f4 0x1420c2440
namespace f4m_1420c2440 {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SID> struct AllocatorLH_POD {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    uint64_t Size;          // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, uint64_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
    {
        uint64_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val);
};

namespace GFx { namespace AS3 { namespace Abc {

class MethodBodyInfo
{
public:
    class ExceptionInfo
    {
    public:
        unsigned long from;
        unsigned long to;
        unsigned long target;
        unsigned long exc_type_ind;
        unsigned long var_name_ind;
    };
};

}}}

// src: PC_PDB_2019 0x1420c2440
template <class T, class Allocator, class SizePolicy>
void ArrayData<T, Allocator, SizePolicy>::PushBack(const T& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    this->Data[this->Size - 1] = val;
}

typedef GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo ExceptionInfo_t;
template void ArrayData<ExceptionInfo_t, AllocatorLH_POD<ExceptionInfo_t, 338>, ArrayDefaultPolicy>::PushBack(const ExceptionInfo_t&);

}
}   // namespace f4m_1420c2440

// @f4 0x1420c24d0
namespace f4m_1420c24d0 {
extern void FUN_1420615e0(uint64_t, uint64_t);
extern void FUN_1420cbe90(uint64_t, uint64_t, uint64_t);

void FUN_1420c24d0(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_1420cbe90((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x30 + argument1[1] * 0x30;
  if (value1 != 0) {
    FUN_1420615e0((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1420c24d0

// @f4 0x1420c2520
namespace f4m_1420c2520 {
extern void FUN_142086300(uint64_t, uint64_t);
extern void FUN_1420cbff0(uint64_t, uint64_t, uint64_t);

void FUN_1420c2520(int64_t *argument1,uint64_t argument2)
{
  FUN_1420cbff0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  FUN_142086300((uint64_t)(*argument1 + -0x20 + argument1[1] * 0x20), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1420c2520

// @f4 0x1420c2570
namespace f4m_1420c2570 {
extern void FUN_142086300(uint64_t, uint64_t);
extern void FUN_1420cc090(uint64_t, uint64_t, uint64_t);

void FUN_1420c2570(int64_t *argument1,uint64_t argument2)
{
  FUN_1420cc090((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  FUN_142086300((uint64_t)(*argument1 + -0x20 + argument1[1] * 0x20), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1420c2570

// @f4 0x1420c25c0
namespace f4m_1420c25c0 {
extern void FUN_142086300(uint64_t, uint64_t);
extern void FUN_1420cc130(uint64_t, uint64_t, uint64_t);

void FUN_1420c25c0(int64_t *argument1,uint64_t argument2)
{
  FUN_1420cc130((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  FUN_142086300((uint64_t)(*argument1 + -0x20 + argument1[1] * 0x20), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1420c25c0

// @f4 0x1420c2610
namespace f4m_1420c2610 {
extern void FUN_140a220e0(uint64_t, uint64_t);
extern void FUN_1420cc1d0(uint64_t, uint64_t, uint64_t);

void FUN_1420c2610(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_1420cc1d0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x20 + argument1[1] * 0x20;
  if (value1 != 0) {
    FUN_140a220e0((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1420c2610

// @f4 0x1420c26d0
namespace f4m_1420c26d0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace TR { class State; } } }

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

        // src: PC_PDB_2019 0x1420c26d0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<GFx::AS3::TR::State*, AllocatorDH<GFx::AS3::TR::State*, 328>, ArrayDefaultPolicy>::PushBack(GFx::AS3::TR::State* const& val);
}
}   // namespace f4m_1420c26d0

// @f4 0x1420c2750
namespace f4m_1420c2750 {
struct Recalculate {
    void* block;
    void* state;
};

struct RecalculateArray {
    Recalculate* data;
    size_t size;
    size_t capacity;
    void* heap;

    void FUN_1420c85f0(const void* heapAddress, size_t newCapacity);

    void resizeNoConstruct(const void* heapAddress, size_t newSize) {
        if (newSize < size) {
            if (newSize < (capacity >> 1))
                FUN_1420c85f0(heapAddress, newSize);
        } else if (newSize > capacity) {
            FUN_1420c85f0(heapAddress, newSize + (newSize >> 2));
        }
        size = newSize;
    }

    void FUN_1420c2750(const Recalculate& value);
};

void RecalculateArray::FUN_1420c2750(const Recalculate& value) {
    resizeNoConstruct(heap, size + 1);
    data[size - 1] = value;
}
}   // namespace f4m_1420c2750

// @f4 0x1420c27d0
namespace f4m_1420c27d0 {
extern void FUN_1420cb350(uint64_t, uint64_t, uint64_t);

void FUN_1420c27d0(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  FUN_1420cb350((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 8);
      *value1 = *value1 + 1;
    }
    *value2 = *argument2;
  }
  return;
}
}   // namespace f4m_1420c27d0

// @f4 0x1420c2820
namespace f4m_1420c2820 {
extern void FUN_142086300(uint64_t, uint64_t);
extern void FUN_1420cbf50(uint64_t, uint64_t, uint64_t);

void FUN_1420c2820(int64_t *argument1,uint64_t argument2)
{
  FUN_1420cbf50((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  FUN_142086300((uint64_t)(*argument1 + -0x20 + argument1[1] * 0x20), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1420c2820

// @f4 0x1420c28e0
namespace f4m_1420c28e0 {
struct Slot_1420c28e0 {
    uint8_t data[0x88];
};

struct Block_1420c28e0 {
    Slot_1420c28e0 slots[64];
};

struct Object_1420c28e0 {
    uint64_t unk00;
    uint64_t count;
    uint64_t blockCapacity;
    uint64_t unk18;
    Block_1420c28e0** blocks;
};

extern "C" void FUN_1420dc170(Object_1420c28e0* buffer, uint64_t blockIndex);
extern "C" void FUN_14205f360(Slot_1420c28e0* slot, const void* value);

void FUN_1420c28e0(Object_1420c28e0* buffer, const void* value)
{
    uint64_t blockIndex = buffer->count >> 6;
    if (blockIndex >= buffer->blockCapacity)
        FUN_1420dc170(buffer, blockIndex);

    Slot_1420c28e0* slot = &buffer->blocks[blockIndex]->slots[buffer->count & 0x3f];
    if (slot != 0)
        FUN_14205f360(slot, value);

    buffer->count++;
}
}   // namespace f4m_1420c28e0

// @f4 0x1420c2aa0
namespace f4m_1420c2aa0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
public:
    struct VU
    {
        uint64_t a;
        uint64_t b;
    };

    uint32_t Flags;
    void* Bonus;
    VU value;

    Value() : Flags(0), Bonus(0) {}
    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {}
};

}
}

template <class T, int SID>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    size_t Size;
    size_t PolicyCapacity;

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef T ValueType;
};

template <class T>
class ArrayBase
{
public:
    typedef typename T::ValueType ValueType;
    ValueType& PushDefault();

private:
    T Data;
};

// src: PC_PDB_2019 0x1420c2aa0
template <>
GFx::AS3::Value& ArrayBase<ArrayData<GFx::AS3::Value, AllocatorLH<GFx::AS3::Value, 331>, ArrayDefaultPolicy> >::PushDefault()
{
    Data.ResizeNoConstruct(this, Data.Size + 1);
    GFx::AS3::Value* elem = Data.Data + Data.Size - 1;
    GFx::AS3::Value defaultValue;
    new (elem) GFx::AS3::Value(defaultValue);
    return Data.Data[Data.Size - 1];
}

}
}   // namespace f4m_1420c2aa0

// @f4 0x1420c2b00
namespace f4m_1420c2b00 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (class names)
struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH_POD {
};

template <class T, int SID>
struct AllocatorLH_POD {
};

// src: Scaleform SDK (class shape)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

// The dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }

    const void* pHeap;  // 18
};

// The local-heap array allocates from the heap that holds it.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataLH : public ArrayDataBase<T, Allocator, SizePolicy> {
    UPInt GetSize() const { return this->Size; }

    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

namespace GFx {
namespace AS3 {

    namespace Abc {
        namespace Code {
            enum OpCode {};
        }
    }

    // Reasoned: the code being written, as a local-heap array of words.
    struct CodeBuffer {
        char pad00[8];
        ArrayDataLH<UPInt, AllocatorLH_POD<UPInt, 338>, ArrayDefaultPolicy> Code;  // 08
    };

    // src: PC_PDB_2019 (class and member names).  Reasoned layout.
    class Tracer {
    private:
        void PushNewOpCode(Abc::Code::OpCode op);
        void CalcOpStackSize(Abc::Code::OpCode op, UPInt arg1, UPInt arg2);

        char pad00[0x28];
        CodeBuffer* pCode;                                                                   // 28
        char pad30[0x88 - 0x30];
        ArrayDataDH<UPInt, AllocatorDH_POD<UPInt, 328>, ArrayDefaultPolicy> OrigOpcodePos;  // 88
    };

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420c2b00
void Tracer::PushNewOpCode(Abc::Code::OpCode op)
{
    CalcOpStackSize(op, 0, 0);
    OrigOpcodePos.PushBack(pCode->Code.GetSize());
    pCode->Code.PushBack(op);
}
}   // namespace f4m_1420c2b00

// @f4 0x1420c2bf0
namespace f4m_1420c2bf0 {
// src: PC_PDB_2019 0x1420c2bf0 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, template arguments, base classes)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH_POD
    {
    };

    template <class T, int Id>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* heapAddr, unsigned __int64 newCapacity);

        void ResizeNoConstruct(const void* heapAddr, unsigned __int64 newSize)
        {
            if (newSize < Size)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(heapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(heapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            this->Data[this->Size - 1] = value;
        }
    };

    // src: PDB 1.10.155 (base, member, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            this->Data[this->Size - 1] = value;
        }

        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (member, GetSize, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, Id>, Sizing> >
    {
    };

    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enum type)
                class Code
                {
                public:
                    enum OpCode
                    {
                    };
                };
            }

            // src: PDB 1.10.155 (members up to OpCode)
            struct MethodInfo
            {
                unsigned __int64 MaxOpStackSize;
                ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy> OpCode;
            };

            // src: PDB 1.10.155 (members up to NewOpcodePos, CalcOpStackSize, PushNewOpCode)
            class Tracer
            {
            private:
                void CalcOpStackSize(Abc::Code::OpCode code, unsigned __int64 first, unsigned __int64 second);
                void PushNewOpCode(Abc::Code::OpCode code, unsigned __int64 first, unsigned __int64 second);

                uint8_t unknown000[0x28];
                MethodInfo& MI;
                uint8_t unknown030[0x58];
                ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> NewOpcodePos;
            };

            void Tracer::PushNewOpCode(Abc::Code::OpCode code, unsigned __int64 first, unsigned __int64 second)
            {
                // the stack depth first, then the new position and the three words
                CalcOpStackSize(code, first, second);

                NewOpcodePos.PushBack(MI.OpCode.GetSize());
                MI.OpCode.PushBack(code);
                MI.OpCode.PushBack(first);
                MI.OpCode.PushBack(second);
            }
        }
    }
}
}   // namespace f4m_1420c2bf0

// @f4 0x1420c2d80
namespace f4m_1420c2d80 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (class names)
struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH_POD {
};

template <class T, int SID>
struct AllocatorLH_POD {
};

// src: Scaleform SDK (class shape)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

// The dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }

    const void* pHeap;  // 18
};

// The local-heap array allocates from the heap that holds it.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataLH : public ArrayDataBase<T, Allocator, SizePolicy> {
    UPInt GetSize() const { return this->Size; }

    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

namespace GFx {
namespace AS3 {

    namespace Abc {
        namespace Code {
            enum OpCode {};
        }
    }

    // Reasoned: the code being written, as a local-heap array of words.
    struct CodeBuffer {
        char pad00[8];
        ArrayDataLH<UPInt, AllocatorLH_POD<UPInt, 338>, ArrayDefaultPolicy> Code;  // 08
    };

    // src: PC_PDB_2019 (class and member names).  Reasoned layout.
    class Tracer {
    private:
        void PushNewOpCode(Abc::Code::OpCode opcode, UPInt arg1);
        void CalcOpStackSize(Abc::Code::OpCode op, UPInt arg1, UPInt arg2);

        char pad00[0x28];
        CodeBuffer* pCode;                                                                   // 28
        char pad30[0x88 - 0x30];
        ArrayDataDH<UPInt, AllocatorDH_POD<UPInt, 328>, ArrayDefaultPolicy> OrigOpcodePos;  // 88
    };

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420c2d80
void Tracer::PushNewOpCode(Abc::Code::OpCode opcode, Scaleform::UPInt arg1)
{
    CalcOpStackSize(opcode, arg1, 0);
    OrigOpcodePos.PushBack(pCode->Code.GetSize());
    pCode->Code.PushBack(opcode);
    pCode->Code.PushBack(arg1);
}
}   // namespace f4m_1420c2d80

// @f4 0x1420c2ec0
namespace f4m_1420c2ec0 {
// src: PC_PDB_2019 0x1420c2ec0

namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

template<class T, int SID>
struct AllocatorLH_POD {
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) {
        unsigned __int64 oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.Capacity >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.Capacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    ValueType* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const ValueType& val) {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

class MemoryHeap;

namespace GFx {
namespace AS3 {

class FlashUI {
    void* pad[2];
};

class CallFrame;

struct MethodInfo {
    void* pMethodInfo;
    ArrayData<unsigned __int64, AllocatorLH_POD<unsigned __int64, 338>, ArrayDefaultPolicy> OpCode;
};

class Tracer : public FlashUI {
private:
    void PushNewOpCodeArg0(unsigned __int64 arg);

public:
    bool Done;
    MemoryHeap* Heap;
    const CallFrame& CF;
    MethodInfo& MI;
};

void Tracer::PushNewOpCodeArg0(unsigned __int64 arg)
{
    MI.OpCode.PushBack(arg);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420c2ec0

// @f4 0x1420c2f30
namespace f4m_1420c2f30 {
// src: PC_PDB_2019 0x1420c2f30

namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

template<class T, int SID>
struct AllocatorLH_POD {
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) {
        unsigned __int64 oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.Capacity >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.Capacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    ValueType* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const ValueType& val) {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

class MemoryHeap;

namespace GFx {
namespace AS3 {

class FlashUI {
    void* pad[2];
};

class CallFrame;

struct MethodInfo {
    void* pMethodInfo;
    ArrayData<unsigned __int64, AllocatorLH_POD<unsigned __int64, 338>, ArrayDefaultPolicy> OpCode;
};

class Tracer : public FlashUI {
private:
    void PushNewOpCodeArgNumber0(double arg);

public:
    bool Done;
    MemoryHeap* Heap;
    const CallFrame& CF;
    MethodInfo& MI;
};

void Tracer::PushNewOpCodeArgNumber0(double arg)
{
    union {
        double d;
        unsigned __int64 u;
    } u;
    u.d = arg;
    MI.OpCode.PushBack(u.u);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420c2f30

// @f4 0x1420c2fa0
namespace f4m_1420c2fa0 {
// src: PC_PDB_2019 0x1420c2fa0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, template arguments, base classes)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <class Item, int Id>
    struct AllocatorDH_POD
    {
    };

    template <class Item, int Id>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class Item, class Heap, class Growth>
    struct ArrayDataBase
    {
        void Reserve(const void* heapAddr, unsigned __int64 newCapacity);

        void ResizeNoConstruct(const void* heapAddr, unsigned __int64 newSize)
        {
            if (newSize < Size)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(heapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(heapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        Item* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class Item, class Heap, class Growth>
    struct ArrayData : public ArrayDataBase<Item, Heap, Growth>
    {
        void PushBack(const Item& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            this->Data[this->Size - 1] = value;
        }
    };

    // src: PDB 1.10.155 (base, member, PushBack)
    template <class Item, class Heap, class Growth>
    struct ArrayDataDH : public ArrayDataBase<Item, Heap, Growth>
    {
        void PushBack(const Item& value)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            this->Data[this->Size - 1] = value;
        }

        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, PushBack)
    template <class Item, class Heap, class Growth>
    class ArrayBase<ArrayData<Item, Heap, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void PushBack(const Item& value) { Data.PushBack(value); }

        ArrayData<Item, Heap, Growth> Data;
    };

    // src: PDB 1.10.155 (member, GetSize, PushBack)
    template <class Item, class Heap, class Growth>
    class ArrayBase<ArrayDataDH<Item, Heap, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void PushBack(const Item& value) { Data.PushBack(value); }

        ArrayDataDH<Item, Heap, Growth> Data;
    };

    template <class Item, int Id, class Growth>
    class ArrayDH_POD : public ArrayBase<ArrayDataDH<Item, AllocatorDH_POD<Item, Id>, Growth> >
    {
    };

    template <class Item, int Id, class Growth>
    class ArrayLH_POD : public ArrayBase<ArrayData<Item, AllocatorLH_POD<Item, Id>, Growth> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enum type)
                class Code
                {
                public:
                    enum OpCode
                    {
                    };
                };
            }

            // src: PDB 1.10.155 (members up to OpCode)
            struct MethodInfo
            {
                unsigned __int64 MaxOpStackSize;
                ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy> OpCode;
            };

            // src: PDB 1.10.155 (members up to NewOpcodePos, CalcOpStackSize, PushNewOpCodeNumber)
            class Tracer
            {
            private:
                void CalcOpStackSize(Abc::Code::OpCode code, unsigned __int64 first, unsigned __int64 second);
                void PushNewOpCodeNumber(Abc::Code::OpCode opcode, double arg1);

                uint8_t unknown000[0x28];
                MethodInfo& MI;
                uint8_t unknown030[0x58];
                ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> NewOpcodePos;
            };

            void Tracer::PushNewOpCodeNumber(Abc::Code::OpCode opcode, double arg1)
            {
                // the stack depth needs no argument here
                CalcOpStackSize(opcode, 0, 0);

                NewOpcodePos.PushBack(MI.OpCode.GetSize());
                MI.OpCode.PushBack(opcode);

                // a code word is as wide as a double: store the number's bits as one word
                union
                {
                    unsigned __int64 bits;
                    double number;
                    uint8_t unknown000[0x8];
                } u;

                u.number = arg1;
                MI.OpCode.PushBack(u.bits);
            }
        }
    }
}
}   // namespace f4m_1420c2fa0
