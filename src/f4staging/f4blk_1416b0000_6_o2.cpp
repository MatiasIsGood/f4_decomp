// src/f4staging/f4blk_1416b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1416b6800
namespace f4m_1416b6800 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

struct Target
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
    uint16_t unknown030;
};

struct Source
{
    uint8_t unknown000[0xa8];
    Target* unknown0a8;
};

uint16_t FUN_1416bc0b0(void* object, Source* source, void* context, void* data, uint64_t first, uint64_t second, uint64_t third, Object* entry);

void FUN_1416b6800(void* object, Source* source, void* context, void* data, uint64_t first, uint64_t second, uint64_t third, Object* entry)
{
    uint16_t result = FUN_1416bc0b0(object, source, context, data, first, second, third, entry);
    Target* target = source->unknown0a8;
    uint64_t value = entry->unknown008;
    target->unknown030 = static_cast<uint16_t>(result - static_cast<uint16_t>(value));
    target->unknown028 = value;
}
}   // namespace f4m_1416b6800

// @f4 0x1416b6870
namespace f4m_1416b6870 {
extern void FUN_1416b6800(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1416b6870(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint64_t argument7,uint64_t argument8)
{
  uint8_t buffer48 [64];

  buffer48[0] = 0;
  FUN_1416b6800((uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(buffer48), (uint64_t)(argument5), (uint64_t)(argument6), (uint64_t)(argument7), (uint64_t)(argument8));
  return;
}
}   // namespace f4m_1416b6870

// @f4 0x1416b68e0
namespace f4m_1416b68e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hknpStreamContactJacobian;
struct hknpManifoldCollisionCache;
class hknpCsUint8Reader;
class hknpCsContactJacWriter;

namespace hkBlockStreamBase
{
    struct Block;
}

struct JacobianData
{
    uint8_t unknown000[2];
    uint8_t unknown002;
    uint8_t unknown003;
    uint8_t unknown004;
};

hknpStreamContactJacobian* FUN_1416b6920(void const*, hknpManifoldCollisionCache*, int, unsigned char, unsigned char, hknpCsUint8Reader*, hknpCsContactJacWriter*, hkBlockStreamBase::Block**);

hknpStreamContactJacobian* FUN_1416b68e0(
    void const* source,
    hknpManifoldCollisionCache* cache,
    hknpCsUint8Reader* reader,
    hknpCsContactJacWriter* writer,
    hkBlockStreamBase::Block** block)
{
    return FUN_1416b6920(
        source, cache,
        static_cast<JacobianData const*>(source)->unknown002,
        static_cast<JacobianData const*>(source)->unknown003,
        static_cast<JacobianData const*>(source)->unknown004,
        reader, writer, block);
}
}   // namespace f4m_1416b68e0
