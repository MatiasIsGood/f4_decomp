// src/f4staging/f4blk_140e70000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140e74710
namespace f4m_140e74710 {
extern "C" void FUN_1401e4420(void* self, void* out);
extern "C" void FUN_140e86810(void* self, uint8_t flag);

struct RefCounted_140e74710 {
    void* vtable;
    volatile long refCount;
};

extern "C" void FUN_140e74710(void* self, uint8_t* obj)
{
    void** vtbl = *reinterpret_cast<void***>(obj + 0x48);
    void* result;
    uint8_t flag;
    flag = 0;
    result = nullptr;
    typedef bool (*Fn)(void*, void**);
    bool ok = reinterpret_cast<Fn>(vtbl[4])(obj + 0x48, &result);
    if (ok) {
        FUN_1401e4420(result, &flag);
    }
    void* ptr = result;
    if (ptr != nullptr) {
        RefCounted_140e74710* rc = reinterpret_cast<RefCounted_140e74710*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** v = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }
    FUN_140e86810(obj, flag);
}
}   // namespace f4m_140e74710

// @f4 0x140e74920
namespace f4m_140e74920 {
struct FUN_140e74920_Data
{
    uint8_t  unk000[0x496];
    uint16_t value; // 0x496
};

// Reasoned: updates the 16-bit value of the optional data at 0x8.
struct FUN_140e74920_Owner
{
    void FUN_140e74920(uint16_t v);

    uint8_t        unk00[0x8];
    FUN_140e74920_Data* data; // 0x8
};

void FUN_140e74920_Owner::FUN_140e74920(uint16_t v)
{
    if (data)
        data->value |= v;
}
}   // namespace f4m_140e74920

// @f4 0x140e74940
namespace f4m_140e74940 {
void FUN_140e74940(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 == 0)) {
        *reinterpret_cast<uint16_t*>(value1 + 0x496) = (*reinterpret_cast<const uint16_t*>(value1 + 0x496) & (~static_cast<uint16_t>(arg2)));
    }
}
}   // namespace f4m_140e74940

// @f4 0x140e74960
namespace f4m_140e74960 {
struct FUN_140e74960_State
{
    uint8_t  unk000[0x496];
    uint16_t flags; // 0x496
};

// Reasoned: clears the state's flags (0x08 -> 0x496), if there is a state.
struct FUN_140e74960_Owner
{
    void FUN_140e74960();

    uint64_t             unk00;
    FUN_140e74960_State* state; // 0x08
};

void FUN_140e74960_Owner::FUN_140e74960()
{
    if (state)
        state->flags = 0;
}
}   // namespace f4m_140e74960

// @f4 0x140e74980
namespace f4m_140e74980 {
struct FUN_140e74980_State
{
    uint8_t  unk000[0x496];
    uint16_t flags; // 0x496
};

// Reasoned: whether the state (0x08) has any of the mask's flags.
struct FUN_140e74980_Owner
{
    bool FUN_140e74980(uint32_t mask) const;

    uint64_t             unk00;
    FUN_140e74980_State* state; // 0x08
};

bool FUN_140e74980_Owner::FUN_140e74980(uint32_t mask) const
{
    if (state && (mask & state->flags))
        return true;
    return false;
}
}   // namespace f4m_140e74980

// @f4 0x140e749a0
namespace f4m_140e749a0 {
struct ContainerStruct
{
    uint8_t unk00[8];
    void* unk08;
};

struct DataStruct
{
    uint8_t unk00[0x496];
    uint16_t unk496;
};

extern "C" uint16_t FUN_140e749a0(ContainerStruct* self)
{
    void* data_ptr = self->unk08;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk496;
    }

    return 0;
}
}   // namespace f4m_140e749a0
