// src/f4staging/f4blk_1422a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422ad520
namespace f4m_1422ad520 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_1422ad520(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_1422ad520

// @f4 0x1422ad570
namespace f4m_1422ad570 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_1422ad570(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_1422ad570

// @f4 0x1422ad5c0
namespace f4m_1422ad5c0 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_1422ad5c0(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_1422ad5c0

// @f4 0x1422ad610
namespace f4m_1422ad610 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_1422ad610(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_1422ad610

// @f4 0x1422ad6a0
namespace f4m_1422ad6a0 {
namespace Scaleform {

template <class T> class Ptr
{
public:
    operator T*() const { return pObject; }
    T* pObject;
};

struct ArrayDefaultPolicy;
template <class T, int N> struct AllocatorDH;
template <class T, class A, class P> struct ArrayDataDH
{
    T* Data;                            // 0x00
    uint64_t Size;                      // 0x08
};

template <class D> class ArrayBase : public D
{
public:
    void RemoveMultipleAt(uint64_t pos, uint64_t count);
};

namespace GFx {

struct ASStringNode;

namespace AS3 { namespace Instances { namespace fl_vec {

class Vector_String
{
public:
    void PushBack(ASStringNode* value);
};

}}}}

typedef Ptr<GFx::ASStringNode> StringPtr_1422ad6a0;
typedef ArrayBase<ArrayDataDH<StringPtr_1422ad6a0, AllocatorDH<StringPtr_1422ad6a0, 2>, ArrayDefaultPolicy> > ValueArray_1422ad6a0;

}

struct VectorBase_1422ad6a0
{
    void FUN_1422ad6a0(uint64_t pos, uint64_t count, Scaleform::GFx::AS3::Instances::fl_vec::Vector_String& deleted);

    char pad00[0x18];
    Scaleform::ValueArray_1422ad6a0 ValueA;     // 0x18
};

// src: PC_PDB_2019 0x1422ad6a0
void VectorBase_1422ad6a0::FUN_1422ad6a0(uint64_t pos, uint64_t count, Scaleform::GFx::AS3::Instances::fl_vec::Vector_String& deleted)
{
    for (uint64_t i = 0; i < count; ++i)
    {
        if (pos + i >= ValueA.Size)
            break;
        deleted.PushBack(ValueA.Data[pos + i]);
    }
    ValueA.RemoveMultipleAt(pos, count);
}
}   // namespace f4m_1422ad6a0

// @f4 0x1422ad720
namespace f4m_1422ad720 {
struct MemHeapObj_SF;

struct MemHeap_SF {
    uint64_t vtbl_fn[12];
    void (*Free)(MemHeapObj_SF* self, void* ptr);
};

struct MemHeapObj_SF {
    MemHeap_SF* vtable;
};

extern "C" MemHeapObj_SF* DAT_146577eb0;
extern "C" void* FUN_142936d6e(void* dst, const void* src, size_t n);
extern "C" void FUN_142253fe0(void* vec, double val);

struct VectorBase_DM {
    uint64_t vtable;
    bool Fixed;
    void* pVM;
    double* Data;
    size_t Size;
    size_t Capacity;
};

extern "C" void FUN_1422ad720(VectorBase_DM* self, size_t pos, size_t count, void* outVec)
{
    for (size_t i = 0; i < count; ++i) {
        if (pos + i >= self->Size) {
            break;
        }
        FUN_142253fe0(outVec, self->Data[pos + i]);
    }
    if (self->Size == count) {
        if (self->Size != 0) {
            if ((self->Capacity & ~static_cast<size_t>(1)) > 0) {
                if (self->Data) {
                    DAT_146577eb0->vtable->Free(DAT_146577eb0, self->Data);
                    self->Data = nullptr;
                }
                self->Capacity = 0;
            }
        }
        self->Size = 0;
    } else {
        FUN_142936d6e(self->Data + pos, self->Data + pos + count, (self->Size - pos - count) * sizeof(double));
        self->Size -= count;
    }
}
}   // namespace f4m_1422ad720
