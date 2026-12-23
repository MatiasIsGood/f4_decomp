// src/f4staging/f4blk_141cc0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141cc3380
namespace f4m_141cc3380 {
int FUN_141cc3380(int64_t argument1)



{

  int64_t value1;

  int value2;

  int64_t *value3;

  uint64_t value4;

  

  value4 = (uint64_t)*(uint32_t *)(argument1 + 0x180);

  value2 = 0;

  if (*(uint32_t *)(argument1 + 0x180) != 0) {

    value3 = *(int64_t **)(argument1 + 0x170);

    do {

      value1 = *value3;

      if ((value1 != 0) && (*(char *)(value1 + 0x50) != '\0')) {

        value2 = value2 + *(int *)(value1 + 0x48);

      }

      value3 = value3 + 1;

      value4 = value4 - 1;

    } while (value4 != 0);

  }

  return value2;

}
}   // namespace f4m_141cc3380

// @f4 0x141cc33c0
namespace f4m_141cc33c0 {
// The engine's heap.  src: modding community (MemoryManager)
class ScrapHeap;
struct MemoryManager {
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t alignment);

struct GeometryBuilder {
    void FUN_141cc33c0(uint32_t capacity);

    uint8_t unk000[0x198];
    void* buffer;
    uint32_t used;
    uint32_t capacity;
};

// Starts a build: records the capacity and takes a 256 KB scratch buffer.
void GeometryBuilder::FUN_141cc33c0(uint32_t newCapacity) {
    capacity = newCapacity;
    used = 0;
    buffer = FUN_141b13f70(GetMemoryManager().GetThreadScrapHeap(), 0x40000, 8);
}
}   // namespace f4m_141cc33c0

// @f4 0x141cc3430
namespace f4m_141cc3430 {
// src: RTTI (.?AVBSMultiStreamInstanceTriShape@@); fields from this function
class BSMultiStreamInstanceTriShape {
public:
    virtual ~BSMultiStreamInstanceTriShape();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    uint16_t* instanceData;   // 198 (room for 0x20000 values)
    uint32_t instanceCount;   // 1A0
    uint32_t instanceStride;  // 1A4 (values per instance)
};

// src: RTTI (slot 67 of BSMultiStreamInstanceTriShape's vtable) and a reasoned name. Appends count instances to the
// instance buffer when they still fit in it.
void AddInstances(BSMultiStreamInstanceTriShape* shape, uint32_t count, const void* data)
{
    uint32_t used = shape->instanceCount * shape->instanceStride;
    uint32_t bytes = shape->instanceStride * count * 2;
    if ((size_t)bytes + (size_t)used * 2 < 0x40000) {
        memcpy_s(shape->instanceData + used, (int)(0x20000 - used) * 2, data, bytes);
        shape->instanceCount += count;
    }
}
}   // namespace f4m_141cc3430

// @f4 0x141cc3650
namespace f4m_141cc3650 {
struct Obj {
    char m_pad_0x0[0x198];
    void* m_value;
};

bool FUN_141cc3650(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_141cc3650
