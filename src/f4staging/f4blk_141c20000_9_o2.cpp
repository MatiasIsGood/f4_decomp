// src/f4staging/f4blk_141c20000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c29680
namespace f4m_141c29680 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c27bf0();

void FUN_141c29680(void)
{
    FUN_141c27bf0();
    return;
}
}   // namespace f4m_141c29680

// @f4 0x141c29690
namespace f4m_141c29690 {
extern float DAT_142e1ce4c;
extern uint8_t DAT_142e1ec08[];
extern float DAT_14384a538;
extern float DAT_14384a53c;
extern float DAT_14384a540;
extern uint32_t DAT_145c0a848;
extern uint32_t DAT_145c0a84c;
extern uint32_t DAT_145c0a850;
extern uint32_t DAT_145c0a854;
extern void FUN_141c2aaa0(void);

uint64_t * FUN_141c29690(uint64_t *argument1)
{
  FUN_141c2aaa0();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e1ec08);
  *(float *)(argument1 + 9) = DAT_14384a538;
  *(float *)((int64_t)argument1 + 0x4c) = DAT_14384a53c;
  *(float *)(argument1 + 10) = DAT_14384a540;
  *(uint32_t *)((int64_t)argument1 + 0x54) = DAT_145c0a848;
  *(uint32_t *)(argument1 + 0xb) = DAT_145c0a84c;
  *(uint32_t *)((int64_t)argument1 + 0x5c) = DAT_145c0a850;
  *(uint32_t *)(argument1 + 0xc) = DAT_145c0a854;
  *(float *)((int64_t)argument1 + 100) = DAT_142e1ce4c;
  argument1[0xd] = 0;
  *(uint8_t *)(argument1 + 0xe) = 0;
  return argument1;
}
}   // namespace f4m_141c29690

// @f4 0x141c29720
namespace f4m_141c29720 {
struct Object;
struct Entry;

struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
    uint32_t unknown014;
    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint32_t unknown024;
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
    uint32_t unknown034;
    uint32_t unknown038;
    uint32_t unknown03c;
    uint32_t unknown040;
    uint8_t unknown044[0xc];
    uint32_t unknown050;
    float unknown054;
    float unknown058;
    float unknown05c;
    uint32_t unknown060;
    float unknown064;
    float unknown068;
    float unknown06c;
    uint32_t unknown070;
    float unknown074;
    float unknown078;
    float unknown07c;
};

struct Entry
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
    uint32_t unknown014;
    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint32_t unknown024;
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
    uint32_t unknown034;
    uint32_t unknown038;
    uint32_t unknown03c;
    uint32_t unknown040;
    uint8_t unknown044[0xc];
    uint32_t unknown050;
    float unknown054;
    float unknown058;
    float unknown05c;
    uint32_t unknown060;
    float unknown064;
    float unknown068;
    float unknown06c;
    uint32_t unknown070;
    float unknown074;
    float unknown078;
    float unknown07c;
};

Object* FUN_141c29720(Object* object, Entry* entry)
{
    float amount;
    float scale;
    float factor;

    object->unknown000 = entry->unknown000;
    object->unknown004 = entry->unknown004;
    object->unknown008 = entry->unknown008;
    object->unknown00c = entry->unknown00c;
    object->unknown010 = entry->unknown010;
    object->unknown014 = entry->unknown014;
    object->unknown018 = entry->unknown018;
    object->unknown01c = entry->unknown01c;
    object->unknown020 = entry->unknown020;
    object->unknown024 = entry->unknown024;
    object->unknown028 = entry->unknown028;
    object->unknown02c = entry->unknown02c;
    object->unknown030 = entry->unknown030;
    object->unknown034 = entry->unknown034;
    object->unknown038 = entry->unknown038;
    object->unknown03c = entry->unknown03c;
    object->unknown040 = entry->unknown040;
    amount = entry->unknown05c;
    scale = entry->unknown058;
    factor = entry->unknown054;
    object->unknown050 = entry->unknown050;
    object->unknown054 = factor;
    object->unknown058 = scale;
    object->unknown05c = amount;
    amount = entry->unknown064;
    scale = entry->unknown068;
    factor = entry->unknown06c;
    object->unknown060 = entry->unknown060;
    object->unknown064 = amount;
    object->unknown068 = scale;
    object->unknown06c = factor;
    amount = entry->unknown074;
    scale = entry->unknown078;
    factor = entry->unknown07c;
    object->unknown070 = entry->unknown070;
    object->unknown074 = amount;
    object->unknown078 = scale;
    object->unknown07c = factor;
    return object;
}
}   // namespace f4m_141c29720

// @f4 0x141c29800
namespace f4m_141c29800 {
struct Vector4_141c29800 {
    float x;
    float y;
    float z;
    float w;
};

void FUN_141ba8a70(Vector4_141c29800* destination, float x, float y, float z, float w);

Vector4_141c29800* FUN_141c29800(const Vector4_141c29800* source, Vector4_141c29800* destination, float scale)
{
    FUN_141ba8a70(destination, source->x * scale, source->y * scale, source->z * scale, source->w * scale);
    return destination;
}
}   // namespace f4m_141c29800

// @f4 0x141c29840
namespace f4m_141c29840 {
// The stream reader the two loaders read from.  src: reasoned name
struct Reader;

// The record whose three parts this function fills from the reader.
// src: reasoned name
struct LoadTarget {
    unsigned char pad00[4];
    unsigned char first[0x20];       // 0x04
    unsigned char second[0x20];      // 0x24
    unsigned char pad44[0x0c];       // 0x44
    unsigned char third[0x30];       // 0x50
};

// Reads the first part from the reader.  src: reasoned name
extern "C" void FUN_141c1c000(void* apDest, Reader* apReader);

// Reads the third part from the reader.  src: reasoned name
extern "C" void FUN_141b92b00(void* apDest, Reader* apReader);

// Fills the three parts of the record.  src: reasoned name
void FUN_141c29840(LoadTarget* self, Reader* reader)
{
    FUN_141c1c000(self->first, reader);
    FUN_141c1c000(self->second, reader);
    FUN_141b92b00(self->third, reader);
}
}   // namespace f4m_141c29840

// @f4 0x141c29880
namespace f4m_141c29880 {
extern "C" void FUN_141c1c050(void* object, void* argument);
extern "C" void FUN_141b92bf0(void* object, void* argument);

// The object holding the three sub-objects.  src: reasoned name
struct Container
{
    uint8_t m_auData[0x60];
};

// src: reasoned name — initialises the three sub-objects.
void FUN_141c29880(Container* self, void* argument)
{
    FUN_141c1c050((uint8_t*)self + 4, argument);
    FUN_141c1c050((uint8_t*)self + 0x24, argument);
    FUN_141b92bf0((uint8_t*)self + 0x50, argument);
}
}   // namespace f4m_141c29880

// @f4 0x141c29d10
namespace f4m_141c29d10 {
void FUN_141c2bce0();

void FUN_141c29d10(void)
{
    FUN_141c2bce0();
    return;
}
}   // namespace f4m_141c29d10

// @f4 0x141c29d20
namespace f4m_141c29d20 {
class NiStream;

// src: modding community (Gamebryo NiObject: RegisterStreamables is vtable slot 29)
class NiInterpolator {
public:
    virtual ~NiInterpolator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual bool RegisterStreamables(NiStream& stream);
};

// src: modding community (Gamebryo NiBlendInterpolator::InterpArrayItem: 32 bytes, the interpolator first)
struct InterpArrayItem {
    NiInterpolator* interpolator;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
};

// src: RTTI (.?AVNiBlendInterpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiBlendInterpolator {
public:
    virtual ~NiBlendInterpolator();

    void* unk08;
    void* unk10;
    uint8_t flags;              // 18 (bit 0: manager controlled)
    uint8_t arraySize;          // 19
    uint8_t unk1A[6];
    InterpArrayItem* items;     // 20
};

bool FUN_141c2bcf0(NiBlendInterpolator* interpolator, NiStream& stream);  // NiInterpolator::RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by NiBlendInterpolator) and RTTI.
// Registers the base, then (unless a manager controls the blend) each blended interpolator.
bool RegisterStreamables(NiBlendInterpolator* interpolator, NiStream& stream)
{
    if (!FUN_141c2bcf0(interpolator, stream)) {
        return false;
    }
    if (!(interpolator->flags & 1)) {
        for (uint8_t i = 0; i < interpolator->arraySize; ++i) {
            InterpArrayItem& item = interpolator->items[i];
            if (item.interpolator) {
                item.interpolator->RegisterStreamables(stream);
            }
        }
    }
    return true;
}
}   // namespace f4m_141c29d20

// @f4 0x141c29da0
namespace f4m_141c29da0 {
void FUN_141c2afc0(uint64_t, uint64_t);
void FUN_141c2bd00(void);

void FUN_141c29da0(int64_t arg1,int64_t *arg2)
{
  int64_t *value1;
  int64_t value2;
  uint8_t value3;
  
  FUN_141c2bd00();
  value1 = (int64_t *)arg2[0x74];
  value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(arg1 + 0x18), (uint64_t)(1));
  value1[1] = value1[1] + value2;
  value1 = (int64_t *)arg2[0x74];
  value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(arg1 + 0x19), (uint64_t)(1));
  value1[1] = value1[1] + value2;
  value1 = (int64_t *)arg2[0x74];
  value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(arg1 + 0x30), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  if ((*(uint8_t *)(arg1 + 0x18) & 1) == 0) {
    value1 = (int64_t *)arg2[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(arg1 + 0x1a), (uint64_t)(1));
    value1[1] = value1[1] + value2;
    value1 = (int64_t *)arg2[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(arg1 + 0x1b), (uint64_t)(1));
    value1[1] = value1[1] + value2;
    value1 = (int64_t *)arg2[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(arg1 + 0x1c), (uint64_t)(1));
    value1[1] = value1[1] + value2;
    value1 = (int64_t *)arg2[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(arg1 + 0x1d), (uint64_t)(1));
    value1[1] = value1[1] + value2;
    value1 = (int64_t *)arg2[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(arg1 + 0x34), (uint64_t)(4));
    value1[1] = value1[1] + value2;
    value1 = (int64_t *)arg2[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(arg1 + 0x38), (uint64_t)(4));
    value1[1] = value1[1] + value2;
    value1 = (int64_t *)arg2[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(arg1 + 0x3c), (uint64_t)(4));
    value1[1] = value1[1] + value2;
    value1 = (int64_t *)arg2[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(arg1 + 0x40), (uint64_t)(4));
    value1[1] = value1[1] + value2;
    for (value3 = 0; value3 < *(uint8_t *)(arg1 + 0x19); ++value3) {
      FUN_141c2afc0((uint64_t)((uint64_t)value3 * 0x20 + *(int64_t *)(arg1 + 0x20)), (uint64_t)(arg2));
    }
    (*(void (**)(uint64_t,uint64_t))(*arg2 + 0x58))((uint64_t)(arg2), (uint64_t)(*(uint64_t *)(arg1 + 0x28)));
  }
  return;
}
}   // namespace f4m_141c29da0
