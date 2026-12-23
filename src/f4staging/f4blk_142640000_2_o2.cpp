// src/f4staging/f4blk_142640000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <cassert>

// @f4 0x1426426c0
namespace f4m_1426426c0 {
// Reasoned: formats into a 1024-byte buffer.
int FUN_1426426c0(char* buffer, size_t count, const char* format, va_list args)
{
    return _vsnprintf_s(buffer, 0x400, count, format, args);
}
}   // namespace f4m_1426426c0

// @f4 0x142642770
namespace f4m_142642770 {
extern const void* DAT_143057b50[];

namespace bnet
{
    // src: RTTI (the vtable stored is bnet::Job's)
    class Job
    {
    public:
        const void* const* vtable;
        long long next;
        long state;
        long result;

        Job* FUN_142642770();
    };

    // Sets the vtable and clears the shared fields with atomic stores.
    Job* Job::FUN_142642770()
    {
        vtable = DAT_143057b50;
        _InterlockedExchange64(&next, 0);
        _InterlockedExchange(&state, 0);
        _InterlockedExchange(&result, 0);
        return this;
    }
}
}   // namespace f4m_142642770

// @f4 0x142642790
namespace f4m_142642790 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143057b50[];
}

void FUN_142642790(void* self)
{
    *(void**)self = DAT_143057b50;
}
}   // namespace f4m_142642790

// @f4 0x1426427a0
namespace f4m_1426427a0 {
// src: reasoned - atomically stores a 64-bit value and returns the supplied value.
__int64 ExchangeAndReturnValue(volatile __int64* destination, __int64 value)
{
    _InterlockedExchange64(destination, value);
    return value;
}
}   // namespace f4m_1426427a0

// @f4 0x1426427b0
namespace f4m_1426427b0 {
extern const void* const DAT_143057b50[];
void FUN_140003110(void* storage);

// src: RTTI bnetJob; REASONED destroys the object and conditionally releases its storage.
void* DeletebnetJob(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143057b50;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_1426427b0

// @f4 0x1426427e0
namespace f4m_1426427e0 {
// Reasoned: runs the start (virtual 0x18) only the first time.
class FUN_1426427e0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();    virtual void Start(); // 0x18

    void FUN_1426427e0();

    uint32_t      unk08;
    uint32_t      unk0C;
    uint32_t      unk10;
    volatile long started; // 0x14
};

void FUN_1426427e0_Object::FUN_1426427e0()
{
    if (_InterlockedExchange(&started, 1) == 0)
        Start();
}
}   // namespace f4m_1426427e0

// @f4 0x142642800
namespace f4m_142642800 {
// Does nothing (an empty override or callback).
void FUN_142642800()
{
}
}   // namespace f4m_142642800

// @f4 0x142642810
namespace f4m_142642810 {
struct Tag {};

struct Object {
    uint8_t pad0[0x10];
    volatile long value1;
    volatile long value2;
};

bool FUN_142642810(Object* obj, Tag)
{
    if (_InterlockedOr(&obj->value1, 0) == 0 && _InterlockedOr(&obj->value2, 0) == 0) {
        return false;
    }
    return true;
}
}   // namespace f4m_142642810

// @f4 0x142642850
namespace f4m_142642850 {
// Does nothing (an empty override or callback).
void FUN_142642850()
{
}
}   // namespace f4m_142642850

// @f4 0x142642860
namespace f4m_142642860 {
// Reasoned: claims the slot (0x08) for the owner once and starts (virtual at 0x18) if not already started (0x14).
class FUN_142642860_Task
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Start(); // 0x18

    void FUN_142642860(void* owner);

    void* volatile owner;   // 0x08
    uint32_t       unk10;
    volatile long  started; // 0x14
};

void FUN_142642860_Task::FUN_142642860(void* newOwner)
{
    if (_InterlockedCompareExchangePointer(&owner, newOwner, NULL) == NULL && _InterlockedExchange(&started, 1) == 0)
        Start();
}
}   // namespace f4m_142642860

// @f4 0x142642880
namespace f4m_142642880 {
// Does nothing (an empty override or callback).
void FUN_142642880()
{
}
}   // namespace f4m_142642880

// @f4 0x142642890
namespace f4m_142642890 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4x();
    virtual unsigned char vf5();
    uint8_t pad8[0x8];
    long m10;
};

void FUN_142642890(Object* apArg1)
{
    if (apArg1->vf5() == 0)
    {
        long oldVal = _InterlockedOr(&apArg1->m10, 0);
        if (oldVal == 0)
        {
            apArg1->vf1();
            _InterlockedExchange(&apArg1->m10, 1);
        }
        apArg1->vf2();
    }
    apArg1->vf5();
}
}   // namespace f4m_142642890

// @f4 0x1426428f0
namespace f4m_1426428f0 {
class DispatchInterface1426428f0_1d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};

uint8_t FUN_1426428f0(uint64_t arg1, uint64_t arg2)
{
    uint64_t atomicValue1 = static_cast<uint64_t>(0);
    const bool atomicSuccess2 = reinterpret_cast<std::atomic<uint64_t>*>(arg1 + 0x8)->compare_exchange_strong(atomicValue1, arg2);
    if (!(!atomicSuccess2)) {
        const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arg1 + 0x14)->exchange(1));
        if (!(atomicValue3 != 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
            reinterpret_cast<DispatchInterface1426428f0_1d*>(arg1)->Invoke();
            return 1;
        }
        return 1;
    }
    return 0;
}
}   // namespace f4m_1426428f0

// @f4 0x142642920
namespace f4m_142642920 {
extern const std::memory_order DAT_143057980[6][6];

static inline std::memory_order UpperBound(std::memory_order o1, std::memory_order o2)
{
    if ((o1 < 0) || (o1 >= 6) || (o2 < 0) || (o2 >= 6))
        return std::memory_order_seq_cst;
    return DAT_143057980[o1][o2];
}

int FUN_142642920(volatile unsigned long long* _Tgt, unsigned long long* _Exp,
    unsigned long long _Value, std::memory_order _Order1, std::memory_order _Order2)
{
    switch (UpperBound(_Order1, _Order2))
    {
    case std::memory_order_relaxed:
        return std::_Compare_exchange_relaxed_8(_Tgt, _Exp, _Value);
    case std::memory_order_consume:
    case std::memory_order_acquire:
        return std::_Compare_exchange_acquire_8(_Tgt, _Exp, _Value);
    case std::memory_order_release:
        return std::_Compare_exchange_release_8(_Tgt, _Exp, _Value);
    case std::memory_order_acq_rel:
    case std::memory_order_seq_cst:
        return std::_Compare_exchange_seq_cst_8(_Tgt, _Exp, _Value);
    default:
        return 0;
    }
}
}   // namespace f4m_142642920

// @f4 0x142642ad0
namespace f4m_142642ad0 {
extern const wchar_t DAT_143057a10[];

extern const std::memory_order DAT_143057980[6][6];

bool FUN_142642ad0(std::atomic_llong* target, long long* expected, long long desired,
                   std::memory_order successOrder, std::memory_order failureOrder)
{
    if (failureOrder == std::memory_order_release)
        _wassert(L"_Order2 != memory_order_release", DAT_143057a10, 785);
    if (failureOrder == std::memory_order_acq_rel)
        _wassert(L"_Order2 != memory_order_acq_rel", DAT_143057a10, 786);
    if (failureOrder > successOrder)
        _wassert(L"_Order2 <= _Order1", DAT_143057a10, 787);

    unsigned long long observed = *expected;
    std::memory_order order;
    if (successOrder < 0 || successOrder > std::memory_order_seq_cst ||
        failureOrder < 0 || failureOrder > std::memory_order_seq_cst)
        order = std::memory_order_seq_cst;
    else
        order = DAT_143057980[successOrder][failureOrder];

    unsigned long long* storage = reinterpret_cast<unsigned long long*>(&target->_My_val);
    int exchanged;
    switch (order) {
    case std::memory_order_relaxed:
        exchanged = std::_Compare_exchange_relaxed_8(storage, &observed, desired);
        break;
    case std::memory_order_consume:
    case std::memory_order_acquire:
        exchanged = std::_Compare_exchange_acquire_8(storage, &observed, desired);
        break;
    case std::memory_order_release:
        exchanged = std::_Compare_exchange_release_8(storage, &observed, desired);
        break;
    case std::memory_order_acq_rel:
    case std::memory_order_seq_cst:
        exchanged = std::_Compare_exchange_seq_cst_8(storage, &observed, desired);
        break;
    default:
        exchanged = 0;
    }

    *expected = static_cast<long long>(observed);
    return exchanged ? true : false;
}
}   // namespace f4m_142642ad0

// @f4 0x142642c30
namespace f4m_142642c30 {
void FUN_142642ad0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void FUN_142642c30(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_142642ad0(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg3);
}
}   // namespace f4m_142642c30

// @f4 0x142642c50
namespace f4m_142642c50 {
uint64_t FUN_142642c50(unsigned error) {
    uint64_t result = uint64_t(1) << 48;
    switch (error) {
    case 0: result = 0; break;
    case 18: result = (uint64_t(26) << 48) | 3; break;
    case 8: result = (uint64_t(26) << 48) | 0; break;
    case 6: result = (uint64_t(26) << 48) | 2; break;
    case 50: result = (uint64_t(26) << 48) | 5; break;
    case 259: result = (uint64_t(26) << 48) | 4; break;
    case 122: result = (uint64_t(26) << 48) | 1; break;
    case 87: result = (uint64_t(26) << 48) | 6; break;
    case 12001: result = (uint64_t(27) << 48) | 0; break;
    case 12005: result = (uint64_t(3) << 48) | 0; break;
    case 12006: result = (uint64_t(3) << 48) | 1; break;
    case 12029: result = (uint64_t(3) << 48) | 5; break;
    case 12002: result = (uint64_t(3) << 48) | 6; break;
    case 12007: result = (uint64_t(3) << 48) | 7; break;
    case 12017: result = (uint64_t(3) << 48) | 8; break;
    case 12004: result = (uint64_t(27) << 48) | 1; break;
    case 12009: result = (uint64_t(27) << 48) | 2; break;
    case 12011: result = (uint64_t(27) << 48) | 3; break;
    case 12012: result = (uint64_t(27) << 48) | 4; break;
    case 12015: result = (uint64_t(27) << 48) | 5; break;
    case 12018: result = (uint64_t(27) << 48) | 6; break;
    case 12019: result = (uint64_t(27) << 48) | 7; break;
    case 12030: result = (uint64_t(27) << 48) | 8; break;
    case 12032: result = (uint64_t(27) << 48) | 9; break;
    case 12044: result = (uint64_t(27) << 48) | 10; break;
    case 12100: result = (uint64_t(27) << 48) | 11; break;
    case 12101: result = (uint64_t(27) << 48) | 12; break;
    case 12102: result = (uint64_t(27) << 48) | 13; break;
    case 12103: result = (uint64_t(27) << 48) | 14; break;
    case 12150: result = (uint64_t(27) << 48) | 15; break;
    case 12152: result = (uint64_t(27) << 48) | 16; break;
    case 12153: result = (uint64_t(27) << 48) | 17; break;
    case 12154: result = (uint64_t(27) << 48) | 18; break;
    case 12155: result = (uint64_t(27) << 48) | 19; break;
    case 12156: result = (uint64_t(27) << 48) | 20; break;
    case 12178: result = (uint64_t(27) << 48) | 21; break;
    case 12166: result = (uint64_t(27) << 48) | 22; break;
    case 12167: result = (uint64_t(27) << 48) | 23; break;
    case 12176: result = (uint64_t(27) << 48) | 24; break;
    case 12177: result = (uint64_t(27) << 48) | 25; break;
    case 12172: result = (uint64_t(27) << 48) | 26; break;
    case 12175: result = (uint64_t(27) << 48) | 27; break;
    case 12037: result = (uint64_t(27) << 48) | 28; break;
    case 12038: result = (uint64_t(27) << 48) | 29; break;
    case 12045: result = (uint64_t(27) << 48) | 30; break;
    case 12057: result = (uint64_t(27) << 48) | 31; break;
    case 12157: result = (uint64_t(27) << 48) | 32; break;
    case 12169: result = (uint64_t(27) << 48) | 33; break;
    case 12170: result = (uint64_t(27) << 48) | 34; break;
    case 12179: result = (uint64_t(27) << 48) | 35; break;
    case 12180: result = (uint64_t(27) << 48) | 36; break;
    case 12181: result = (uint64_t(27) << 48) | 37; break;
    case 12182: result = (uint64_t(27) << 48) | 38; break;
    case 12183: result = (uint64_t(27) << 48) | 39; break;
    case 12184: result = (uint64_t(27) << 48) | 40; break;
    case 12185: result = (uint64_t(27) << 48) | 41; break;
    case 12186: result = (uint64_t(27) << 48) | 42; break;
    }
    return result;
}
}   // namespace f4m_142642c50
