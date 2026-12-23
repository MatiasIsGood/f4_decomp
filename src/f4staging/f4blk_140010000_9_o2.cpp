// src/f4staging/f4blk_140010000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140019680
namespace f4m_140019680 {
struct Payload {
    uint32_t header;
    uint32_t value;
    float x;
    float y;
    float z;
};

struct WriteBuffer {
    void* header;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" {
void FUN_140e8f180(const Payload* self, WriteBuffer* buffer);
void FUN_140d0a110(WriteBuffer* buffer, uint32_t requiredSize);
}

void FUN_ADDRESS(const Payload* self, WriteBuffer* buffer)
{
    FUN_140e8f180(self, buffer);

    uint32_t end = buffer->size;
    const uint32_t value = self->value;
    end += 4;
    if (end > buffer->capacity)
        FUN_140d0a110(buffer, end);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->size) = value;
    buffer->size = end;

    end += 4;
    const float x = self->x;
    if (end > buffer->capacity)
        FUN_140d0a110(buffer, end);
    *reinterpret_cast<float*>(buffer->data + buffer->size) = x;
    buffer->size = end;

    end += 4;
    const float y = self->y;
    if (end > buffer->capacity)
        FUN_140d0a110(buffer, end);
    *reinterpret_cast<float*>(buffer->data + buffer->size) = y;
    buffer->size = end;

    end += 4;
    const float z = self->z;
    if (end > buffer->capacity)
        FUN_140d0a110(buffer, end);
    *reinterpret_cast<float*>(buffer->data + buffer->size) = z;
    buffer->size = end;
}
}   // namespace f4m_140019680

// @f4 0x140019760
namespace f4m_140019760 {
void FUN_140e8f200(void*, void*);
void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

void FUN_140019760(int* self, void* arg2)
{
    FUN_140e8f200(self, arg2);
    FUN_140d06e20(arg2, self + 1, 4, 4);
    FUN_140d06e20(arg2, self + 2, 4, 4);
    FUN_140d06e20(arg2, self + 3, 4, 4);
    FUN_140d06e20(arg2, self + 4, 4, 4);
}
}   // namespace f4m_140019760

// @f4 0x140019a00
namespace f4m_140019a00 {
void FUN_140e8f200(void*, void*);
uint32_t FUN_140d06dc0(void*);
void FUN_1400265b0(void*, uint32_t);
void FUN_14001de60(void*, void*);

struct S {
    char pad[8];
    int* arr;
};

void FUN_140019a00(S* self, void* arg2)
{
    FUN_140e8f200(self, arg2);
    uint32_t n = FUN_140d06dc0(arg2);
    FUN_1400265b0(&self->arr, n);
    for (uint32_t i = 0; i < n; i++)
        FUN_14001de60(arg2, &self->arr[i]);
}
}   // namespace f4m_140019a00
