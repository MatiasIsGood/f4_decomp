// src/f4staging/f4blk_1414d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1414de050
namespace f4m_1414de050 {
extern void FUN_1414df400(uint64_t, uint64_t, uint32_t, uint64_t);

void FUN_1414de050(int64_t argument1,uint32_t argument2)
{
  int value1;
  int64_t value2;
  uint32_t buffer8 [2];

  value1 = 0;
  buffer8[0] = 0;
  if (0 < *(int *)(argument1 + 0x58)) {
    value2 = 0;
    do {
      FUN_1414df400((uint64_t)((int64_t)*(int *)(*(int64_t *)(argument1 + 0x50) + 8 + value2) * 0x60 +
                    *(int64_t *)(argument1 + 0x40) + 0x14), (uint64_t)(*(int64_t *)(argument1 + 0x40) + 0x14 +
                    (int64_t)*(int *)(*(int64_t *)(argument1 + 0x50) + 0xc + value2) * 0x60), (uint32_t)(argument2), (uint64_t)(buffer8));
      value1 = value1 + 1;
      value2 = value2 + 0x18;
    } while (value1 < *(int *)(argument1 + 0x58));
  }
  return;
}
}   // namespace f4m_1414de050

// @f4 0x1414de140
namespace f4m_1414de140 {
extern unsigned char DAT_14382a4d0[];

struct hkContainerHeapAllocator;

struct hknpMotionId
{
    unsigned int m_value;
};

struct hknpMotionCinfo
{
    __m128 m_data[7];
};

template <class T, class Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpPhysicsSystemData
{
public:
    hknpMotionId addMotion(const hknpMotionCinfo& newMotion);

private:
    unsigned char pad00[0x30];
    hkArray<hknpMotionCinfo, hkContainerHeapAllocator> m_motionCinfos;
    unsigned char pad40[0x40];
};

extern "C" void FUN_1414d7200(void* allocator, void* array, int elementSize);

// src: PC_PDB_2019 0x1414de140
hknpMotionId hknpPhysicsSystemData::addMotion(const hknpMotionCinfo& newMotion)
{
    hknpMotionId id;
    id.m_value = (unsigned int)m_motionCinfos.m_size;

    hkArray<hknpMotionCinfo, hkContainerHeapAllocator>* motions = &m_motionCinfos;

    if (motions->m_size == (motions->m_capacityAndFlags & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, motions, 0x70);
    }

    hknpMotionCinfo* slot = &motions->m_data[motions->m_size];
    if (slot != 0)
    {
        *slot = newMotion;
    }
    ++motions->m_size;

    return id;
}
}   // namespace f4m_1414de140

// @f4 0x1414de1e0
namespace f4m_1414de1e0 {
class hknpPhysicsSystemData
{
public:
    virtual void checkConsistency() const;
};

// src: PC_PDB_2019 0x1414de1e0
void hknpPhysicsSystemData::checkConsistency() const
{
}
}   // namespace f4m_1414de1e0
