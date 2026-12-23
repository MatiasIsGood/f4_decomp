// src/f4staging/f4blk_140210000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x1402190a0
namespace f4m_1402190a0 {
struct Target;
void FUN_14020e870(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1402190a0(Target** slot)
{
    FUN_14020e870(*slot);
    return 1;
}
}   // namespace f4m_1402190a0

// @f4 0x1402190d0
namespace f4m_1402190d0 {
extern "C" void FUN_141d810c0(void* self, void* out);

struct Bounds_1402190d0 {
    __m128 min;
    __m128 max;
};

extern "C" int32_t FUN_1402190d0(void** self, void* arg)
{
    Bounds_1402190d0 bounds;
    FUN_141d810c0(arg, &bounds);
    Bounds_1402190d0* target = reinterpret_cast<Bounds_1402190d0*>(*self);
    target->min = _mm_min_ps(target->min, bounds.min);
    target->max = _mm_max_ps(target->max, bounds.max);
    return 0;
}
}   // namespace f4m_1402190d0

// @f4 0x140219a50
namespace f4m_140219a50 {
uint64_t FUN_14008e780(uint64_t, uint32_t);
uint64_t FUN_14008e4e0(uint64_t, uint64_t, uint32_t);
class DispatchInterface140219a50_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

void FUN_140219a50(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint32_t value161 = *reinterpret_cast<const uint32_t*>(value131 + 0x14);
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
        if (!(value191 != value161)) {
            const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131 + 0x100);
            const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value241);
            const uint32_t value381 = *reinterpret_cast<const uint32_t*>(value351 + 0x14);
            const uint64_t callResult411 = FUN_14008e780(value281, value381);
            if (!(static_cast<uint8_t>(callResult411) != 0)) {
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value501);
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value541 + 0x100);
                FUN_14008e4e0(value631, value601, 0);
                const uint64_t value751 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value751);
                reinterpret_cast<DispatchInterface140219a50_56*>(value751)->Invoke(0x200);
            }
        }
    }
}
}   // namespace f4m_140219a50

// @f4 0x140219ae0
namespace f4m_140219ae0 {
struct Holder
{
    void* first;
    float* second;
};

void FUN_14020f8a0(void* object, void* source, float value);

int FUN_140219ae0(Holder* object, void* source)
{
    float* value = object->second;
    FUN_14020f8a0(source, object->first, *value);
    return 1;
}
}   // namespace f4m_140219ae0

// @f4 0x140219b10
namespace f4m_140219b10 {
// An axis-aligned box.
struct Box_140219b10
{
    __m128 min;
    __m128 max;
};

extern Box_140219b10 DAT_1458dfe00; // the accumulated bounds

void FUN_141d810c0(void* object, Box_140219b10* box);

struct Visitor_140219b10
{
    int FUN_140219b10(void* object);
};

// Grows the global bounds by the object's box.
int Visitor_140219b10::FUN_140219b10(void* object)
{
    Box_140219b10 box;
    FUN_141d810c0(object, &box);
    DAT_1458dfe00.min = _mm_min_ps(DAT_1458dfe00.min, box.min);
    DAT_1458dfe00.max = _mm_max_ps(DAT_1458dfe00.max, box.max);
    return 0;
}
}   // namespace f4m_140219b10

// @f4 0x140219b60
namespace f4m_140219b60 {
// The global lower and upper bounds.  src: reasoned name
extern "C" __m128 DAT_1458dfe00;
extern "C" __m128 DAT_1458dfe10;

// The callee that fills the bounds record.  src: traced callee
extern "C" bool FUN_141d810c0(void* self, void* pOut);

// Expands the global bounds with the object's bounds.  src: reasoned name
uint32_t FUN_140219b60(void* self)
{
    __m128 local[2];
    FUN_141d810c0(self, local);

    __m128 lo = DAT_1458dfe00;
    __m128 hi = DAT_1458dfe10;
    lo = _mm_min_ps(lo, local[0]);
    hi = _mm_max_ps(hi, local[1]);
    DAT_1458dfe00 = lo;
    DAT_1458dfe10 = hi;
    return 0;
}
}   // namespace f4m_140219b60

// @f4 0x140219bc0
namespace f4m_140219bc0 {
struct EventSource;
struct EventTarget
{
    const void* dispatch;
    EventSource* source;
    uint32_t flags;

    bool NeedsReset() const { return (flags >> 11) & 1; }
};

void FUN_14040da90(EventTarget* target, bool enabled);

uint32_t FUN_140219bc0(void*, EventTarget* target)
{
    if (target->NeedsReset())
        FUN_14040da90(target, false);
    return 1;
}
}   // namespace f4m_140219bc0

// @f4 0x140219bf0
namespace f4m_140219bf0 {
uint64_t FUN_14040da90(uint64_t, uint32_t);

uint32_t FUN_140219bf0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 11)) & 1) == 0) {
        return 1;
    }
    FUN_14040da90(arg1, 0);
    return 1;
}
}   // namespace f4m_140219bf0

// @f4 0x140219c40
namespace f4m_140219c40 {
uint64_t FUN_14024b470(uint64_t);

uint32_t FUN_140219c40(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 11)) & 1) == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = FUN_14024b470(value2);
    if (callResult1 == 0) {
        return 1;
    }
    *reinterpret_cast<uint64_t*>(callResult1) = arg2;
    return 1;
}
}   // namespace f4m_140219c40

// @f4 0x140219c80
namespace f4m_140219c80 {
struct FUN_140219c80_Ref
{
    bool IsFlagged() const { return flag ? true : false; }
    uint8_t  unk00[0x10];
    uint32_t unkLow : 11;
    uint32_t flag   : 1;
    uint32_t unkHigh : 20;
};

void FUN_14040da90(FUN_140219c80_Ref* ref, void* arg);

// Reasoned: functor; processes flagged references (bit 11 at 0x10); continues.
struct FUN_140219c80_Functor
{
    int32_t FUN_140219c80(FUN_140219c80_Ref* ref);
};

int32_t FUN_140219c80_Functor::FUN_140219c80(FUN_140219c80_Ref* ref)
{
    if (ref->IsFlagged())
        FUN_14040da90(ref, NULL);
    return 1;
}
}   // namespace f4m_140219c80

// @f4 0x140219cb0
namespace f4m_140219cb0 {
uint64_t FUN_14040da90(uint64_t, uint32_t);

uint32_t FUN_140219cb0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 11)) & 1) == 0) {
        return 1;
    }
    FUN_14040da90(arg1, 0);
    return 1;
}
}   // namespace f4m_140219cb0

// @f4 0x140219cf0
namespace f4m_140219cf0 {
extern unsigned char DAT_1458df5f2;

void FUN_140219cf0()
{
    DAT_1458df5f2 = 1;
}
}   // namespace f4m_140219cf0
