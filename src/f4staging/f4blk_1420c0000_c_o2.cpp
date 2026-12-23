// src/f4staging/f4blk_1420c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420cc090
namespace f4m_1420cc090 {
// src: PC_PDB_2019 0x1420cc090
// Scaleform ArrayDataBase<Value, AllocatorLH>::ResizeNoConstruct: shrinking destroys the dropped elements
// and gives memory back once under half the capacity; growing past the capacity reserves 25% extra; then the size
// is set.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};
}
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <class T, int SID>
struct AllocatorLH : ConstructorMov<T>
{
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GetCapacity() const { return Capacity; }

    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

typedef GFx::AS3::Value StrokeStyle;

template <>
void ArrayDataBase<StrokeStyle, AllocatorLH<StrokeStyle, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorLH<StrokeStyle, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1420cc090

// @f4 0x1420cc130
namespace f4m_1420cc130 {
namespace Scaleform {

template <class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace GFx { namespace AS3 {
class Value { public: char data[0x20]; };
} }

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, uint64_t count);
};

template <class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x1420cc130
template <>
void ArrayDataBase<GFx::AS3::Value, AllocatorLH<GFx::AS3::Value, 331>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = Size;
    if (newSize < oldSize)
    {
        ConstructorMov<GFx::AS3::Value>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace f4m_1420cc130

// @f4 0x1420cc1d0
namespace f4m_1420cc1d0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }
    UPInt Capacity;
};
template <class T>
class ConstructorCPP {
public:
    static void DestructArray(T* p, UPInt count);
};
template <class T, int SID>
struct AllocatorGH_CPP : public ConstructorCPP<T> {};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
namespace GFx { class Value {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
}; }
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1420cc1d0
template <>
void ArrayDataBase<GFx::Value, AllocatorGH_CPP<GFx::Value, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        AllocatorGH_CPP<GFx::Value, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}   // namespace f4m_1420cc1d0

// @f4 0x1420cc270
namespace f4m_1420cc270 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1420c9540(ArrData* self, void* heap, uint64_t newCap);

void target_1420cc270(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1420c9540(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1420c9540(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1420cc270

// @f4 0x1420cc2d0
namespace f4m_1420cc2d0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1420c95f0(ArrData* self, void* heap, uint64_t newCap);

void target_1420cc2d0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1420c95f0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1420c95f0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1420cc2d0

// @f4 0x1420cc330
namespace f4m_1420cc330 {
struct Object_1420c9e70;

struct Object_1420cc330
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    int32_t refCount;            
};

struct ValueArray_1420cc330
{
    Object_1420cc330** data;     
    uint64_t count;              
    uint64_t unk10;              
    Object_1420cc330* object;    
};

struct Container_1420cc330
{
    uint64_t unk00;              
    uint64_t unk08;              
    ValueArray_1420cc330 array;  
};
void FUN_1420cbd80(Object_1420c9e70*,Object_1420c9e70*,uint64_t);

void FUN_1420cc330(Container_1420cc330* container, uint32_t requestedCount)
{
    ValueArray_1420cc330* array = &container->array;
    uint64_t size = array->count;
    if (requestedCount < 1)
        requestedCount = 1;
    uint64_t count = requestedCount;
    FUN_1420cbd80((Object_1420c9e70*)array, (Object_1420c9e70*)array, requestedCount);
    if (count > size)
    {
        Object_1420cc330** dest = array->data + size;
        count -= size;
        if (count != 0)
        {
            do
            {
                if (dest != 0)
                {
                    Object_1420cc330* object = array->object;
                    *dest = object;
                    ++object->refCount;
                }
                ++dest;
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace f4m_1420cc330

// @f4 0x1420cc770
namespace f4m_1420cc770 {
void FUN_14207a0f0(uint64_t, int64_t, uint64_t, uint64_t);
int64_t FUN_1420a02b0(int64_t *a1,uint64_t *a2,uint64_t a3);
int64_t FUN_1420a3420(void *a1);
uint64_t FUN_142192110(int64_t a1,uint64_t * __restrict a2,int64_t a3);

int64_t FUN_1420cc770(int64_t a1,uint64_t a2,uint64_t a3,int64_t a4)
{
  int64_t *pl1;
  int64_t l2;
  int64_t h20;
  void *domainPtr = *(void **)((char *)a4 + 0x28);

  if ((((domainPtr != 0) && (pl1 = (int64_t *)FUN_1420a3420(domainPtr), pl1 != (int64_t *)0x0)) || (pl1 = (int64_t *)FUN_1420a02b0((int64_t *)(a4 + 0x30),(uint64_t *)(a2),a3), pl1 != (int64_t *)0x0 )) && (*pl1)) {
    return *pl1;
  }
  l2 = FUN_142192110(*(uint64_t *)(0x290 + a1),(uint64_t *)(a2),a3);
  if (!l2) {
    return l2;
  }
  h20 = l2;
  FUN_14207a0f0(*(int64_t *)(0x198 + a1) + 0x30,a2,a3,(uint64_t)(&h20));
  return l2;
}
}   // namespace f4m_1420cc770

// @f4 0x1420ccf40
namespace f4m_1420ccf40 {
// Empty stub: returns immediately without touching any state.
void FUN_1420ccf40() {
}
}   // namespace f4m_1420ccf40
