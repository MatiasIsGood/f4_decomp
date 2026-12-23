// src/f4staging/f4blk_141b20000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141b26490
namespace f4m_141b26490 {
extern unsigned char DAT_1438462e8;
void FUN_141b26490(unsigned char value)
{
    DAT_1438462e8 = value;
}
}   // namespace f4m_141b26490

// @f4 0x141b268c0
namespace f4m_141b268c0 {
// The vibration record XInput takes: two 16-bit motor speeds.
// src: reasoned name (XINPUT_VIBRATION layout at the call site)
struct XInputVibration {
    unsigned short left;   // 0x00
    unsigned short right;  // 0x02
};

extern "C" unsigned long FUN_141b2f5da(unsigned long userIndex, XInputVibration* vibration);

// Stops the first controller's vibration by sending it an empty record.
// src: reasoned name (XInputSetState wrapper; see the other callers of the
// import thunk, which fill the same two 16-bit fields)
void XInput_StopVibration()
{
    XInputVibration vibration = {};
    FUN_141b2f5da(0, &vibration);
}
}   // namespace f4m_141b268c0

// @f4 0x141b268f0
namespace f4m_141b268f0 {
// The object reached through the lookup.
struct Object
{
    void** vtable;            // 0x00
};

extern "C" uint32_t DAT_1438462e0;
extern "C" uint32_t DAT_1438462e4;
extern "C" void* DAT_145a5f668;
extern "C" Object* FUN_141b2bfd0(void* global);

// Scales the two inputs and forwards them to the looked-up object.
extern "C" void FUN_141b268f0(float x, float y)
{
    uint16_t a = (uint16_t)((float)DAT_1438462e0 * x);
    uint16_t b = (uint16_t)((float)DAT_1438462e4 * y);

    Object* object = FUN_141b2bfd0(DAT_145a5f668);
    if (object != 0)
        ((void (*)(Object*, float, float))object->vtable[6])(object, (float)a, (float)b);
}
}   // namespace f4m_141b268f0

// @f4 0x141b26c50
namespace f4m_141b26c50 {
struct Pair_141b26c50
{
    float value;    // 0x00
    float time;     // 0x04
};

struct PairArray_141b26c50
{
    Pair_141b26c50* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10

    Pair_141b26c50* begin() { return base.size == 0 ? 0 : data; }
    Pair_141b26c50* end() { return base.size == 0 ? 0 : data + base.size; }

    Pair_141b26c50* Erase(Pair_141b26c50* it)
    {
        uint32_t size = base.size;
        uint32_t index = (uint32_t)(it - data);
        uint32_t count = 1;
        uint32_t remaining = size - index - 1;
        if (remaining < count)
            count = remaining;
        base.MoveItems(data, index, size - count, count, sizeof(Pair_141b26c50));
        --base.size;
        if (base.size == 0)
            return 0;
        return data + index;
    }
};

// Tracks the maximum value and ages every entry, dropping the ones that run out.
void FUN_141b26c50(const float* decay, float* maxValue, PairArray_141b26c50* array)
{
    Pair_141b26c50* it = array->base.size == 0 ? 0 : array->data;
    while (it != (array->base.size == 0 ? 0 : array->data + array->base.size))
    {
        float v = it->value;
        *maxValue = *maxValue > v ? *maxValue : v;
        if (it->time > *decay)
        {
            it->time -= *decay;
            ++it;
        }
        else
        {
            it = array->Erase(it);
        }
    }
}
}   // namespace f4m_141b26c50

// @f4 0x141b26e00
namespace f4m_141b26e00 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b26e00: construct the array allocator and base, then return it.
void* FUN_141b26e00(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b26e00

// @f4 0x141b26e20
namespace f4m_141b26e20 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b26e20: construct the array allocator and base, then return it.
void* FUN_141b26e20(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b26e20

// @f4 0x141b26e40
namespace f4m_141b26e40 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b26e40: construct the array allocator and base, then return it.
void* FUN_141b26e40(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b26e40

// @f4 0x141b26f40
namespace f4m_141b26f40 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b26f40();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_141b26f40()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b26f40

// @f4 0x141b26f80
namespace f4m_141b26f80 {
struct Anonymous_namespace_Discrete;  // `anonymous_namespace'::Discrete
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::Discrete, BSTArrayHeapAllocator>
struct Anonymous_namespace_DiscreteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b26f80();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_DiscreteArray::FUN_141b26f80()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b26f80

// @f4 0x141b26fc0
namespace f4m_141b26fc0 {
struct Anonymous_namespace_Pattern;  // `anonymous_namespace'::Pattern
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b26fc0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_PatternArray::FUN_141b26fc0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b26fc0
