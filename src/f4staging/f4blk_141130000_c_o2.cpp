// src/f4staging/f4blk_141130000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14113c3f0
namespace f4m_14113c3f0 {
extern "C" void FUN_14108bbf0(void* self, void* value);
extern "C" void FUN_140d0a110(void* self, uint32_t size);

struct Writer_14113c3f0 {
    void* unk00;
    void* unk08;
    float unk10;
};

struct Buffer_14113c3f0 {
    uint64_t unk00;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_14113c3f0(Writer_14113c3f0* self, Buffer_14113c3f0* buffer)
{
    FUN_14108bbf0(buffer, self->unk00);
    FUN_14108bbf0(buffer, self->unk08);
    float value = self->unk10;
    uint32_t newSize = buffer->size + 4;
    if (newSize > buffer->capacity) {
        FUN_140d0a110(buffer, newSize);
    }
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(buffer->data) + buffer->size) = value;
    buffer->size = newSize;
}
}   // namespace f4m_14113c3f0

// @f4 0x14113c460
namespace f4m_14113c460 {
extern "C" void FUN_14113ac00(void* self);
extern "C" void FUN_140d06e20(void* dst, void* src, uint32_t size, uint32_t count);

extern "C" void FUN_14113c460(void* self, void* dst)
{
    FUN_14113ac00(self);
    FUN_140d06e20(dst, reinterpret_cast<uint8_t*>(self) + 0x10, 4, 4);
}
}   // namespace f4m_14113c460

// @f4 0x14113cb90
namespace f4m_14113cb90 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_140e8f060(NiObject* object, void* arg);

void FUN_14113cb90(NiObject* object, void* arg)
{
    FUN_140e8f060(object, arg);
    FUN_140e8f060(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace f4m_14113cb90

// @f4 0x14113cbd0
namespace f4m_14113cbd0 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_140e8f110(NiObject* object, void* arg);

void FUN_14113cbd0(NiObject* object, void* arg)
{
    FUN_140e8f110(object, arg);
    FUN_140e8f110(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace f4m_14113cbd0

// @f4 0x14113cc10
namespace f4m_14113cc10 {
float FUN_14108e920(uint64_t, uint32_t);

extern __declspec(thread) uint64_t DAT_146a8c8f0;

float FUN_14113cc10(uint64_t arg1)
{
    const uint64_t value331 = DAT_146a8c8f0;
    const uint64_t value371 = *reinterpret_cast<const uint64_t*>(value331 + 0x158);
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value371 + 0x68);
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value441 + 0x48);
    const float callResult541 = FUN_14108e920(value481, 0);
    *reinterpret_cast<float*>(arg1 + 0x18) = callResult541;
    return callResult541;
}
}   // namespace f4m_14113cc10

// @f4 0x14113cf50
namespace f4m_14113cf50 {
extern "C" void FUN_14114db20(void* self, void* arg);
extern "C" void FUN_140390f00(void* self, void* arg);
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Cls_14113cf50 {
    uint8_t unk00[0x18];
    float f18;
};

struct Buf_14113cf50 {
    uint8_t unk00[8];
    void* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_14113cf50(Cls_14113cf50* self, Buf_14113cf50* buf)
{
    FUN_14114db20(self, buf);
    FUN_140390f00(self, buf);
    float val = self->f18;
    uint32_t newSize = buf->size + 4;
    if (newSize > buf->capacity) {
        FUN_140d0a110(buf, newSize);
    }
    uint32_t idx = buf->size;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(buf->data) + idx) = val;
    buf->size = newSize;
}
}   // namespace f4m_14113cf50

// @f4 0x14113cfc0
namespace f4m_14113cfc0 {
extern "C" void FUN_14114cef0(void* self);
extern "C" void FUN_140390fa0(void* self, void* src);
extern "C" void FUN_140d06e20(void* self, void* dst, uint32_t count, uint32_t itemSize);

struct Cls_14113cfc0 {
    uint8_t unk00[0x18];
    uint32_t field18;
};

extern "C" void FUN_14113cfc0(Cls_14113cfc0* self, void* arg)
{
    FUN_14114cef0(self);
    void** vtable = *reinterpret_cast<void***>(arg);
    typedef uint8_t (*Fn)(void*);
    uint8_t result = reinterpret_cast<Fn>(vtable[1])(arg);
    if (result >= 8) {
        FUN_140390fa0(self, arg);
        FUN_140d06e20(arg, &self->field18, 4, 4);
    }
}
}   // namespace f4m_14113cfc0
