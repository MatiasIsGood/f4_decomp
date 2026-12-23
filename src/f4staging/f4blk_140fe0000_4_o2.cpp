// src/f4staging/f4blk_140fe0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140fe4080
namespace f4m_140fe4080 {
// State carried by an entry in the pending queue; the flag byte records which
// reasons keep the entry from being consumed.
struct PendingEntry {
    uint64_t i_000; uint64_t i_008; uint64_t i_010; uint64_t i_018;
    uint64_t i_020; uint64_t i_028; uint64_t i_030; uint64_t i_038;
    uint64_t i_040; uint64_t i_048; uint64_t i_050; uint64_t i_058;
    uint64_t i_060; uint64_t i_068; uint64_t i_070; uint64_t i_078;
    uint64_t i_080; uint64_t i_088; uint64_t i_090; uint64_t i_098;
    uint64_t i_0a0; uint64_t i_0a8; uint64_t i_0b0; uint64_t i_0b8;
    uint64_t i_0c0; uint64_t i_0c8; uint64_t i_0d0; uint64_t i_0d8;
    uint64_t i_0e0; uint64_t i_0e8; uint64_t i_0f0; uint64_t i_0f8;
    uint64_t i_100; uint64_t i_108; uint64_t i_110; uint64_t i_118;
    uint8_t i_120;
    uint8_t i_121;
    uint8_t flags;
};

// Owner of the pending queue.  The queue is a run of entry pointers with a
// separate count; the trailing flag is set once an entry has been consumed.
struct QueueOwner {
    PendingEntry** begin() const { return count == 0 ? nullptr : entries; }
    PendingEntry** end() const { return count == 0 ? nullptr : entries + count; }
    bool isConsumed() const { return consumed; }
    uint64_t q_000; uint64_t q_008; uint64_t q_010; uint64_t q_018; uint64_t q_020;
    PendingEntry** entries;
    uint64_t q_030;
    uint32_t count;
    uint32_t r_03c;
    uint64_t r_040; uint64_t r_048; uint64_t r_050; uint64_t r_058;
    uint64_t r_060; uint64_t r_068; uint64_t r_070; uint64_t r_078;
    uint64_t r_080; uint64_t r_088; uint64_t r_090; uint64_t r_098;
    uint64_t r_0a0; uint64_t r_0a8; uint64_t r_0b0; uint64_t r_0b8;
    uint32_t r_0c0;
    uint32_t r_0c4;
    uint8_t r_0c8;
    bool consumed;
};

bool FUN_140fe0300(PendingEntry* entry);

// Tries to consume the next pending entry, updating the owner's consumed flag.
bool FUN_140fe4080(QueueOwner* owner)
{
    bool wasConsumed = owner->isConsumed();
    if (!owner->consumed) {
        PendingEntry** begin = owner->begin();
        PendingEntry** end = owner->end();
        for (PendingEntry** it = begin; it != end; ++it) {
            PendingEntry* entry = *it;
            const bool taken = FUN_140fe0300(entry);
            owner->consumed = taken;
            if (taken)
                break;
            const unsigned char reasons = (*it)->flags;
            if ((reasons & 2) != 0)
                break;
            if ((reasons & 4) != 0)
                break;
        }
    }
    return !wasConsumed && owner->consumed != 0;
}
}   // namespace f4m_140fe4080

// @f4 0x140fe4d90
namespace f4m_140fe4d90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x78];
    Object3* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void* vf58(void*, unsigned char);
};


extern Object4* DAT_146721b70;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0efd0(void*, int, int, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141ba87c0(void*);
Object2* FUN_14280f280(void*, void*, unsigned char);

void FUN_140fe4d90(Object* apArg1)
{
    if (apArg1->m78 == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* result2 = FUN_141b0efd0(DAT_1438cc980, 0x190, 0x10, 1);
        void* value5;
        if (result2 != 0)
        {
            void* result3 = FUN_141ba87c0(result2);
            value5 = result3;
        }
        else
        {
            value5 = 0;
        }
        Object2* result4 = (Object2*)(FUN_14280f280(DAT_146721b70, value5, 1));
        if ((void*)apArg1->m78 != (void*)result4)
        {
            Object3* value8 = apArg1->m78;
            if (result4 != 0)
            {
                void* value7 = apArg1->m78;
                _InterlockedIncrement((long*)&result4->m8);
                value8 = (Object3*)value7;
            }
            apArg1->m78 = (Object3*)result4;
            if (value8 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value8->m8);
                if (count0 == 0)
                {
                    value8->vf1();
                }
            }
        }
        DAT_146721b70->vf58(value5, 1);
    }
}
}   // namespace f4m_140fe4d90

// @f4 0x140fe4e60
namespace f4m_140fe4e60 {
uint64_t FUN_14280fd90(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback140fe4e60_3a)(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140fe4e60_5f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_146721b70;

void FUN_140fe4e60(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x78);
    if (!(value61 == 0)) {
        const uint64_t value181 = *reinterpret_cast<const uint64_t*>(value61 + 0xb8);
        const uint64_t value251 = DAT_146721b70;
        FUN_14280fd90(value251, value181);
        const uint64_t value371 = DAT_146721b70;
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x78);
        const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value371);
        const uint64_t value511 = *reinterpret_cast<const uint64_t*>(value441 + 0xb8);
        (*reinterpret_cast<const MemberCallback140fe4e60_3a*>(value481 + 0x1e8))(value371, value511);
        const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x78);
        if (!(value641 == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x78) = 0;
            const uint32_t atomicValue811 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value641)->value));
            if (!(atomicValue811 != 0)) {
                const uint64_t value871 = *reinterpret_cast<const uint64_t*>(value641);
                reinterpret_cast<DispatchInterface140fe4e60_5f*>(value641)->Invoke();
            }
        }
    }
}
}   // namespace f4m_140fe4e60
