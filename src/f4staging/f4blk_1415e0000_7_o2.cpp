// src/f4staging/f4blk_1415e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1415e75a0
namespace f4m_1415e75a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void FUN_1415e75a0(Object* apArg1)
{
    apArg1->m8->m0->vf3();
}
}   // namespace f4m_1415e75a0

// @f4 0x1415e75b0
namespace f4m_1415e75b0 {
struct Target_1415e75b0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void Call(); // slot 3
};

struct Object_1415e75b0
{
    void FUN_1415e75b0();

    Target_1415e75b0* target; // 0x00
};

// Forwards to the target.
void Object_1415e75b0::FUN_1415e75b0()
{
    target->Call();
}
}   // namespace f4m_1415e75b0

// @f4 0x1415e75c0
namespace f4m_1415e75c0 {
class DispatchInterface1415e75c0_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};
class DispatchInterface1415e75c0_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t, uint64_t) = 0;
};
class DispatchInterface1415e75c0_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};
class DispatchInterface1415e75c0_78 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};

uint64_t FUN_1415e75c0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint32_t value3;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    reinterpret_cast<DispatchInterface1415e75c0_1f*>(value2)->Invoke(arg2, reinterpret_cast<uintptr_t>(&localState1), arg4);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint32_t value6 = localState1.value1;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value5 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(value6))) * 4));
    const uint32_t value8 = localState1.value2;
    localState1.value1 = value7;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(value5 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(value8))) * 4));
    const uint32_t value11 = localState1.value3;
    localState1.value2 = value10;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(value5 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(value11))) * 4));
    localState1.value3 = value13;
    reinterpret_cast<DispatchInterface1415e75c0_56*>(arg1)->Invoke(value7, arg3, value5);
    const uint32_t value18 = localState1.value2;
    reinterpret_cast<DispatchInterface1415e75c0_67*>(arg1)->Invoke(value18, arg3 + 0x10);
    const uint32_t value21 = localState1.value3;
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface1415e75c0_78*>(arg1)->Invoke(value21, arg3 + 0x20);
    return callResult4;
}
}   // namespace f4m_1415e75c0

// @f4 0x1415e7650
namespace f4m_1415e7650 {
int FUN_1416dc770(void* object, long long key);

struct Object_1415e7650 {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether FUN_1416dc770's value stays within the limit to *result and returns result. Name unknown.
bool* FUN_1415e7650(Object_1415e7650* object, bool* result, long long key)
{
    *result = FUN_1416dc770(object, key) <= object->limit;
    return result;
}
}   // namespace f4m_1415e7650

// @f4 0x1415e7680
namespace f4m_1415e7680 {
int FUN_1416dc770(void* object, long long key);

struct Object_1415e7680 {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether FUN_1416dc770's value for the widened index stays within the limit to *result. Name unknown.
bool* FUN_1415e7680(Object_1415e7680* object, bool* result, int index)
{
    *result = FUN_1416dc770(object, index) <= object->limit;
    return result;
}
}   // namespace f4m_1415e7680
