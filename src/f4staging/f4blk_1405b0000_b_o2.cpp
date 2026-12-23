// src/f4staging/f4blk_1405b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1405bb060
namespace f4m_1405bb060 {
struct Actor_1405bb060
{
    char pad00[0x16e];
    uint8_t flags;                  // 0x16e
};

struct Globals_1405bb060
{
    char pad00[8];
    Actor_1405bb060* second;        // 0x08
    char pad10[0xd8 - 0x10];
    Actor_1405bb060* first;         // 0xd8
};

class Base_1405bb060
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual bool Check();           // 0x260
};

struct Flags_1405bb060
{
    bool IsSet() const { return (flags >> 3) & 1; }
    uint32_t flags;
};

Globals_1405bb060* FUN_14006b1f0();
float FUN_140054d70(void* part, Actor_1405bb060* actor);

class Sub_1405bb060
{
public:
    float FUN_1405bb060(Actor_1405bb060* actor);
    float FUN_1405a25d0(Actor_1405bb060* actor);

    char pad00[0x88];
    char* part88;                   // 0x88
    char pad90[0x108 - 0x90];
    int16_t value108;               // 0x108
    int16_t value10a;               // 0x10a
    char pad10c[4];
    char* part110;                  // 0x110
};

float Sub_1405bb060::FUN_1405bb060(Actor_1405bb060* actor)
{
    Base_1405bb060* base = (Base_1405bb060*)((char*)this - 0x130);
    if (base->Check() && (actor->flags & 1))
    {
        if (actor == FUN_14006b1f0()->first)
            return (float)value108;
        if (actor == FUN_14006b1f0()->second)
            return (float)value10a;
        return 0.0f;
    }
    float result = FUN_1405a25d0(actor);
    Flags_1405bb060* f = (Flags_1405bb060*)((char*)this - 0x120);
    if (f->IsSet())
    {
        if (part88)
            result += FUN_140054d70(part88 + 0xa8, actor);
        if (part110)
            result += FUN_140054d70(part110 + 0x58, actor);
    }
    return result;
}
}   // namespace f4m_1405bb060

// @f4 0x1405bb160
namespace f4m_1405bb160 {
struct Cls_1405bb160 {
    void* vtable;
};

extern "C" void FUN_1405bb160(Cls_1405bb160* self, uint8_t* arg)
{
    void** vt = *reinterpret_cast<void***>(self);
    typedef void (*Fn20)(Cls_1405bb160*);
    reinterpret_cast<Fn20>(vt[4])(self);
    if (*reinterpret_cast<uint32_t*>(arg + 0x170) != 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) - 0x130;
        void** vt2 = *reinterpret_cast<void***>(p);
        typedef void (*Fn68)(uint8_t*, int);
        reinterpret_cast<Fn68>(vt2[13])(p, 0x200);
    }
}
}   // namespace f4m_1405bb160

// @f4 0x1405bb1b0
namespace f4m_1405bb1b0 {
uint64_t FUN_140154510();
uint64_t FUN_1405b40b0();
uint64_t FUN_1405a2560();
uint64_t FUN_1401599b0(uint64_t);

extern uint64_t DAT_1459daee0;
extern uint64_t DAT_1459daee8;
extern uint64_t DAT_1459daef0;
extern uint64_t DAT_1459daef8;
extern uint64_t DAT_1459daf00;
extern uint64_t DAT_1459daf08;
extern uint64_t DAT_1459daf18;
extern uint64_t DAT_1459daf10;
extern uint64_t DAT_1459daf20;
extern uint64_t DAT_1437156b8;
extern uint64_t DAT_1437156a0;
extern uint64_t DAT_143715688;
extern uint64_t DAT_143715670;
extern uint64_t DAT_143715658;
extern uint64_t DAT_143715640;
extern uint64_t DAT_143715628;
extern uint64_t DAT_143715610;
extern uint64_t DAT_1437155f8;
extern uint64_t DAT_1437155e0;
extern uint64_t DAT_1437155c8;
extern uint64_t DAT_1437155b0;
extern uint64_t DAT_143715598;
extern uint64_t DAT_143715580;

uint64_t FUN_1405bb1b0(uint64_t arg1, uint64_t arg2)
{
    uint64_t result;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value71 = DAT_1459daee0;
    if (!(value41 != value71)) {
        const uint64_t callResult161 = FUN_1405a2560();
        const uint64_t value211 = DAT_143715598;
        const uint64_t value301 = DAT_143715580;
        result = (static_cast<uint32_t>(callResult161) == 0) ? value301 : value211;
    } else {
        const uint64_t value461 = DAT_1459daee8;
        if (!(value41 != value461)) {
            const uint64_t callResult551 = FUN_1405a2560();
            const uint64_t value601 = DAT_1437155c8;
            const uint64_t value691 = DAT_1437155b0;
            result = (static_cast<uint32_t>(callResult551) == 0) ? value691 : value601;
        } else {
            const uint64_t value851 = DAT_1459daef0;
            if (!(value41 != value851)) {
                const uint64_t callResult941 = FUN_1405a2560();
                const uint64_t value991 = DAT_1437155f8;
                const uint64_t value1081 = DAT_1437155e0;
                result = (static_cast<uint32_t>(callResult941) == 0) ? value1081 : value991;
            } else {
                const uint64_t value1241 = DAT_1459daef8;
                if (!(value41 != value1241)) {
                    const uint64_t callResult1331 = FUN_1405a2560();
                    const uint64_t value1381 = DAT_143715628;
                    const uint64_t value1471 = DAT_143715610;
                    result = (static_cast<uint32_t>(callResult1331) == 0) ? value1471 : value1381;
                } else {
                    const uint64_t value1631 = DAT_1459daf00;
                    if (!(value41 != value1631)) {
                        const uint64_t callResult1721 = FUN_1405a2560();
                        const uint64_t value1771 = DAT_143715658;
                        const uint64_t value1861 = DAT_143715640;
                        result = (static_cast<uint32_t>(callResult1721) == 0) ? value1861 : value1771;
                    } else {
                        const uint64_t value2021 = DAT_1459daf08;
                        if (!(value41 != value2021)) {
                            const uint64_t callResult2111 = FUN_1405a2560();
                            const uint64_t value2161 = DAT_143715688;
                            const uint64_t value2251 = DAT_143715670;
                            result = (static_cast<uint32_t>(callResult2111) == 0) ? value2251 : value2161;
                        } else {
                            const uint64_t value2411 = DAT_1459daf18;
                            if (!(value41 != value2411)) {
                                const uint64_t value2501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1b8);
                                const uint64_t callResult2571 = FUN_1401599b0(value2501);
                                result = callResult2571;
                            } else {
                                const uint64_t value2701 = DAT_1459daf10;
                                if (!(value41 != value2701)) {
                                    const uint64_t callResult2791 = FUN_1405a2560();
                                    const uint64_t value2841 = DAT_1437156b8;
                                    const uint64_t value2931 = DAT_1437156a0;
                                    result = (static_cast<uint32_t>(callResult2791) == 0) ? value2931 : value2841;
                                } else {
                                    const uint64_t value3091 = DAT_1459daf20;
                                    if (!(value41 != value3091)) {
                                        const uint64_t callResult3181 = FUN_1405b40b0();
                                        result = callResult3181;
                                    } else {
                                        const uint64_t callResult3311 = FUN_140154510();
                                        result = callResult3311;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405bb1b0
