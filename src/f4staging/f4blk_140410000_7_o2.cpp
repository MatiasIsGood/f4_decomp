// src/f4staging/f4blk_140410000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x140417320
namespace f4m_140417320 {
struct Form140417320 {
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01B[0x1dd];
    Form140417320* linkedForm;
};

struct ExtraData140417320 {
    uint8_t unk00[0x60];
    Form140417320* form;
};

struct InventoryItem140417320 {
    Form140417320* form;
    void* stacks;
};

struct InventoryList140417320 {
    uint8_t unk00[0x58];
    InventoryItem140417320* items;
    uint8_t unk60[0x8];
    uint32_t itemCount;
};

struct Reference140417320 {
    uint8_t unk000[0xf8];
    InventoryList140417320* inventory;
};

struct FormList140417320;

struct Context140417320 {
    FormList140417320* list;
    Reference140417320* reference;
};

bool FUN_14014f2a0(Form140417320* form);
uint32_t FUN_1401abc40(InventoryList140417320* inventory, Form140417320* form);
void FUN_1403fbb00(Reference140417320* reference, Form140417320* form, void** extra, uint32_t count,
                   void* arg5, void* arg6, void* arg7);
InventoryItem140417320* FUN_1403fdf70(Reference140417320* reference, Form140417320* form);
ExtraData140417320* FUN_1401a61f0(InventoryItem140417320* item, uint32_t index);
void FUN_140417000(FormList140417320* list, Form140417320* form);

// Adds a form to the list; for other kinds the reference gets one first, and type 0x2B adds its linked form.
uint32_t FUN_140417320(Context140417320* context, Form140417320* form)
{
    if (form && FUN_14014f2a0(form)) {
        if (form->formType == 0x38) {
            FUN_140417000(context->list, form);
        } else {
            Reference140417320* reference = context->reference;
            InventoryItem140417320* item = nullptr;
            if (reference->inventory) {
                uint32_t index = FUN_1401abc40(reference->inventory, form);
                InventoryList140417320* inventory = reference->inventory;
                if (index < inventory->itemCount)
                    item = &inventory->items[index];
            }
            if (!item) {
                void* extra = nullptr;
                FUN_1403fbb00(context->reference, form, &extra, 1, nullptr, nullptr, nullptr);
                item = FUN_1403fdf70(context->reference, form);
            }
            if (form->formType == 0x2b) {
                ExtraData140417320* extra;
                if (item && (extra = FUN_1401a61f0(item, 0)) != nullptr)
                    FUN_140417000(context->list, extra->form);
                else
                    FUN_140417000(context->list, form->linkedForm);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140417320

// @f4 0x140417420
namespace f4m_140417420 {
uint64_t FUN_1401a74f0(uint64_t, uint8_t);

uint32_t FUN_140417420(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = FUN_1401a74f0(arg2, 1);
    *reinterpret_cast<uint32_t*>(value1) = (*reinterpret_cast<const uint32_t*>(value1) + static_cast<uint32_t>(callResult1));
    return 1;
}
}   // namespace f4m_140417420

// @f4 0x140417470
namespace f4m_140417470 {
extern "C" void* FUN_1401414d0(void* self);
extern "C" void FUN_140421500(void* self, void* a);

struct Cls_140417470 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Ctx_140417470 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

extern "C" int FUN_140417470(Cls_140417470* self, void** arg)
{
    void* rcx = *arg;
    uint32_t flag = 0;
    void* r = FUN_1401414d0(rcx);
    Ctx_140417470 ctx;
    ctx.unk00 = arg;
    ctx.unk08 = *reinterpret_cast<void**>(self);
    ctx.unk10 = &r;
    ctx.unk18 = reinterpret_cast<void*>(self->unk08);
    ctx.unk20 = reinterpret_cast<void*>(self->unk10);
    ctx.unk28 = reinterpret_cast<void*>(self->unk18);
    ctx.unk30 = &flag;
    FUN_140421500(arg, &ctx);
    return 1;
}
}   // namespace f4m_140417470

// @f4 0x140417540
namespace f4m_140417540 {
// src: PC_PDB_2019 0x140417540 (declaration types; members are read and written at byte offsets)

bool FUN_1400989a0(uint8_t*);
int32_t FUN_1401a8830(uint8_t*, uint8_t*);
uint32_t FUN_14004e010(uint8_t*, uint8_t*);
uint8_t* FUN_14008a430(uint8_t*);
void FUN_14041c120(uint64_t, uint8_t*);
void FUN_141b114b0(uint8_t*);

uint32_t FUN_140417540(uint64_t a0, uint8_t* a1)
{
    uint64_t l28[4];
    uint8_t h8;
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* v7;
    uint8_t* v8;
    uint8_t* v9;
    uint8_t* v10;
    uint8_t* v11;
    uint8_t* v12;
    uint8_t* v13;
    uint8_t* v14;
    uint8_t* v15;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t r5;
    uint64_t t6;
    bool r7;
    uint64_t t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t t11;
    uint64_t t12;
    uint64_t r13;
    uint64_t t14;
    uint64_t t15;
    uint64_t t16;
    int32_t r17;
    uint64_t t18;
    uint64_t t19;
    uint64_t t20;
    uint64_t t21;
    uint64_t t22;
    uint64_t t23;
    uint64_t t24;
    int32_t r25;
    uint64_t t26;
    uint64_t t27;
    uint64_t t28;
    uint64_t t29;
    uint64_t t30;
    uint64_t t31;
    uint64_t t32;
    int32_t r33;
    uint64_t t34;
    uint64_t t35;
    uint64_t t36;
    uint64_t t37;
    t0 = *(uint64_t*)(a1 + 0x18);
    r1 = FUN_14008a430((uint8_t*)t0);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
    r5 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0xe8))(t3, r1);
    if (((uint8_t)r5 != (uint8_t)0x0)) {
        t6 = *(uint64_t*)(a1 + 0x18);
        r7 = FUN_1400989a0((uint8_t*)t6);
        if (((uint8_t)r7 == (uint8_t)0x0)) {
            t8 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8);
            t9 = *(uint64_t*)((uint8_t*)(uint8_t*)t8);
            if ((t9 != (uint64_t)0)) {
                t10 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x10);
                t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t10);
                if ((t11 != (uint64_t)0)) {
                    t12 = *(uint64_t*)((uint8_t*)(uint8_t*)t11 + 0x8);
                    r13 = ((uint64_t (*)(uint64_t, uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t12 + 0x8))((t11 + (uint64_t)8), t9, r1);
                    if (((uint8_t)r13 == (uint8_t)0x0)) {
                        t14 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                        t15 = *(uint64_t*)(a1 + 0x18);
                        t16 = *(uint64_t*)((uint8_t*)(uint8_t*)t14);
                        r17 = FUN_1401a8830((uint8_t*)t16, (uint8_t*)t15);
                        if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) != (uint64_t)0)) {
                            if (((int32_t)r17 <= (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                                if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) == *(uint64_t*)((uint8_t*)(uint8_t*)a0))) {
                                    if (((uint32_t)r17 == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                                        t18 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                                        *(uint64_t*)((uint8_t*)l28) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                                        *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
                                        h8 = (uint8_t)0x1;
                                        *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)a1;
                                        FUN_14041c120(t18, ((uint8_t*)l28));
                                        if ((h8 != (uint8_t)0x0)) {
                                            FUN_14004e010((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                                        }
                                    }
                                }
                                v0 = a1;
                            } else {
                                t19 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t19 + 0x8) != (uint64_t)0)) {
                                    FUN_141b114b0((uint8_t*)t19);
                                    *(uint32_t*)((uint8_t*)(uint8_t*)t19 + 0x18) = 0;
                                }
                                *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                                FUN_14004e010((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                                *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r17;
                                v0 = (uint8_t*)t19;
                            }
                            v1 = v0;
                        } else {
                            t20 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                            t21 = *(uint64_t*)((uint8_t*)(uint8_t*)t20 + 0x8);
                            if ((t21 != (uint64_t)0)) {
                                FUN_141b114b0((uint8_t*)t20);
                                *(uint32_t*)((uint8_t*)(uint8_t*)t20 + 0x18) = 0;
                            }
                            *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                            FUN_14004e010((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                            *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r17;
                            v1 = (uint8_t*)t20;
                        }
                        v2 = (uint8_t*)r17;
                        v3 = v1;
                    } else {
                        v2 = r1;
                        v3 = a1;
                    }
                    v6 = v2;
                    v7 = v3;
                } else {
                    t22 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                    t23 = *(uint64_t*)(a1 + 0x18);
                    t24 = *(uint64_t*)((uint8_t*)(uint8_t*)t22);
                    r25 = FUN_1401a8830((uint8_t*)t24, (uint8_t*)t23);
                    if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) != (uint64_t)0)) {
                        if (((int32_t)r25 <= (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                            if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) == *(uint64_t*)((uint8_t*)(uint8_t*)a0))) {
                                if (((uint32_t)r25 == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                                    t26 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                                    *(uint64_t*)((uint8_t*)l28) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                                    *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
                                    h8 = (uint8_t)0x1;
                                    *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)a1;
                                    FUN_14041c120(t26, ((uint8_t*)l28));
                                    if ((h8 != (uint8_t)0x0)) {
                                        FUN_14004e010((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                                    }
                                }
                            }
                            v4 = a1;
                        } else {
                            t27 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                            if ((*(uint64_t*)((uint8_t*)(uint8_t*)t27 + 0x8) != (uint64_t)0)) {
                                FUN_141b114b0((uint8_t*)t27);
                                *(uint32_t*)((uint8_t*)(uint8_t*)t27 + 0x18) = 0;
                            }
                            *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                            FUN_14004e010((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                            *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r25;
                            v4 = (uint8_t*)t27;
                        }
                        v5 = v4;
                    } else {
                        t28 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                        t29 = *(uint64_t*)((uint8_t*)(uint8_t*)t28 + 0x8);
                        if ((t29 != (uint64_t)0)) {
                            FUN_141b114b0((uint8_t*)t28);
                            *(uint32_t*)((uint8_t*)(uint8_t*)t28 + 0x18) = 0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                        FUN_14004e010((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                        *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r25;
                        v5 = (uint8_t*)t28;
                    }
                    v6 = (uint8_t*)r25;
                    v7 = v5;
                }
                v10 = v6;
                v11 = v7;
            } else {
                t30 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                t31 = *(uint64_t*)(a1 + 0x18);
                t32 = *(uint64_t*)((uint8_t*)(uint8_t*)t30);
                r33 = FUN_1401a8830((uint8_t*)t32, (uint8_t*)t31);
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) != (uint64_t)0)) {
                    if (((int32_t)r33 <= (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                        if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) == *(uint64_t*)((uint8_t*)(uint8_t*)a0))) {
                            if (((uint32_t)r33 == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                                t34 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                                *(uint64_t*)((uint8_t*)l28) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                                *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
                                h8 = (uint8_t)0x1;
                                *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)a1;
                                FUN_14041c120(t34, ((uint8_t*)l28));
                                if ((h8 != (uint8_t)0x0)) {
                                    FUN_14004e010((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                                }
                            }
                        }
                        v8 = a1;
                    } else {
                        t35 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t35 + 0x8) != (uint64_t)0)) {
                            FUN_141b114b0((uint8_t*)t35);
                            *(uint32_t*)((uint8_t*)(uint8_t*)t35 + 0x18) = 0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                        FUN_14004e010((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                        *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r33;
                        v8 = (uint8_t*)t35;
                    }
                    v9 = v8;
                } else {
                    t36 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                    t37 = *(uint64_t*)((uint8_t*)(uint8_t*)t36 + 0x8);
                    if ((t37 != (uint64_t)0)) {
                        FUN_141b114b0((uint8_t*)t36);
                        *(uint32_t*)((uint8_t*)(uint8_t*)t36 + 0x18) = 0;
                    }
                    *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                    FUN_14004e010((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r33;
                    v9 = (uint8_t*)t36;
                }
                v10 = (uint8_t*)r33;
                v11 = v9;
            }
            v12 = v10;
            v13 = v11;
        } else {
            v12 = r1;
            v13 = a1;
        }
        v14 = v12;
        v15 = v13;
    } else {
        v14 = r1;
        v15 = a1;
    }
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30)) = (*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30)) + 1);
    return 1;
}
}   // namespace f4m_140417540

// @f4 0x1404176b0
namespace f4m_1404176b0 {
struct Object;

struct Flag
{
    uint8_t value;
};

struct Capture
{
    void* m0;
    Flag* volatile m8;
    int64_t m10;
    uint8_t pad8[0x8];

    uint32_t FUN_1404176b0(uint32_t stackIndex);
};

Object* FUN_1401a7c70(void*, uint32_t) throw();
uint64_t FUN_1400828d0(int64_t firstArg, int64_t secondArg) throw();

uint32_t Capture::FUN_1404176b0(uint32_t stackIndex)
{
    char compareResult;
    Object* stack;
    uint32_t result;
    uint64_t listBase;
    int64_t firstArg;
    int64_t secondArg;

    stack = FUN_1401a7c70(m0, stackIndex);
    if (0 == stack)
        goto noStack;

    listBase = m10;
    secondArg = (int64_t)*(uint64_t*)((uint8_t*)stack + 0x18);
    auto t1 = *(uint64_t*)(listBase + 0x18);
    firstArg = (int64_t)t1;
    compareResult = (uint8_t)FUN_1400828d0(firstArg, secondArg);
    if (compareResult == '\0')
    {
        result = 1u;
        goto storeResult;
    }

noStack:
    result = 0;

storeResult:
    m8->value = (uint8_t)result;
    return (&m8->value)[0] != 0;
}
}   // namespace f4m_1404176b0

// @f4 0x140417710
namespace f4m_140417710 {
extern "C" void FUN_141b9cd00(void* self);

extern "C" int FUN_140417710(void* self, void* obj)
{
    void* r = (*(void*(**)(void*))(*(uintptr_t*)obj + 0x40))(obj);
    if (r != nullptr) {
        void* r2 = (*(void*(**)(void*))(*(uintptr_t*)r + 0x1d8))(r);
        if (r2 != nullptr) {
            FUN_141b9cd00(r2);
        }
    }
    return 1;
}
}   // namespace f4m_140417710

// @f4 0x140417750
namespace f4m_140417750 {
struct ObjectResource;
struct ResourceOwner;
struct ResourceOwnerTable {
  const void *unknown[8];
  ObjectResource *(*GetObject)(ResourceOwner *owner);
};
struct ResourceOwner {
  const ResourceOwnerTable *vtable;
};
struct ObjectResourceTable {
  const void *unknown[59];
  void *(*GetResource)(ObjectResource *object);
};
struct ObjectResource {
  const ObjectResourceTable *vtable;
};
extern void FUN_141b9cd00(void *resource);
// src: reasoned release of a resource obtained through two optional interfaces.
uint32_t ReleaseOptionalObjectResource(ResourceOwner *owner) {
  ObjectResource *object = owner->vtable->GetObject(owner);
  if (object) {
    void *resource = object->vtable->GetResource(object);
    if (resource)
      FUN_141b9cd00(resource);
  }
  return 1;
}
}   // namespace f4m_140417750

// @f4 0x1404177c0
namespace f4m_1404177c0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual __int64 s145();
};

struct vc1 {
    virtual void s0(int);
};

struct BGSEquipIndex {
    volatile int iIndex;
};

struct Lambda {
    volatile __int64 m0;
    volatile __int64 m8;
};

extern unsigned char DAT_1458e2998[];
__int64 FUN_14013f6b0(__int64, unsigned int) throw();
void FUN_1401c0d00(__int64, __int64, int);
__int64 FUN_1405643b0(__int64, int);
__int64 FUN_140e2bf70(__int64, __int64, __int64);
void FUN_140e2c3e0(__int64, __int64, __int64, __int64);

int FUN_1404177c0(Lambda* a0, unsigned int a1)
{
    struct { __int64 q[2]; } lframe;
    Lambda* v1006;
    __int64 v1007;
    BGSEquipIndex v_lh0;
    __int64 v1008;
    __int64 v1013;
    __int64 v1022;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1031;
    __int64 v1040;
    unsigned int v1041;
    __int64 v1042;
    __int64 v1047;
    unsigned int v1056;
    unsigned int v1057;
    __int64 v1058;
    __int64 v1060;
    unsigned int v1059;
    __int64 v1061;
    __int64 v1062;
    unsigned int v1063;
    __declspec(align(16)) int v_lh2;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    __int64 v1067;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    __int64 v1004;
    __int64 v1087;
    __int64 v1088;
    __int64 v1093;
    __int64 v1102;
    __int64 v1103;
    unsigned char v1104;
    __int64 v1105;
    unsigned int v1107;
    __int64 v1121;
    __int64 v1122;
    __int64 v1123;
    __int64 v1124;
    unsigned char t24;
    __int64 t27;
    int t29;
    v1006 = a0;
    v1007 = 0;
    v_lh0.iIndex = 0;
    v1008 = a0->m0;
    v1013 = FUN_14013f6b0(v1008, a1);
    v1022 = v1006->m8;
    v1023 = *(int*)DAT_1458e2998;
    v1024 = *(__int64*)v1022;
    v1025 = v1013;
    if (v1013 != 0) {
        v1031 = ((vc0*)v1024)->s145();
        v1040 = v1031;
        if (v1031 != 0) {
            v1041 = 0;
            v1042 = v1025;
            v1047 = FUN_1405643b0(v1042, v1041);
            v1056 = *(int*)((char*)v1040 + 1512);
            v1057 = (unsigned int)-1;
            v1058 = v1047;
            v1059 = (unsigned int)v1007;
            if (v1056 != 0) {
                v1060 = (unsigned int)v1007;
                L1404179d0:;
                if (v1057 == (unsigned int)-1) {
                    v1061 = *(__int64*)((char*)v1040 + 1496);
                    if (*(__int64*)((char*)v1060 + v1061) == v1058) {
                        v1057 = v1059;
                    }
                    v1059 = v1059 + 1;
                    v1060 = v1060 + 16;
                    if (v1059 < v1056) goto L1404179d0;
                }
            }
            v_lh0.iIndex = (int)v1057;
            v1062 = (__int64)&v_lh0;
        } else {
            v1063 = *(int*)DAT_1458e2998;
            v_lh2 = (int)v1063;
            v1062 = (__int64)&v_lh2;
        }
        v1023 = *(int*)v1062;
    }
    v1064 = v1006->m8;
    v1065 = v1006->m0;
    v1066 = *(__int64*)((char*)v1064 + 8);
    v1067 = *(__int64*)v1066;
    FUN_1401c0d00(v1067, *(__int64*)v1065, (int)v1023);
    v1081 = v1006->m8;
    v1082 = v1007;
    (&*(unsigned char*)((char*)v1081 + 33))[0] = 1;
    v1083 = v1006->m8;
    v1084 = *(__int64*)v1083;
    v1085 = (*(unsigned char*)((char*)v1084 + 26) == 65) ? v1084 : v1082;
    if (v1085 != 0) {
        v1086 = *(__int64*)((char*)v1085 + 768);
        if (v1086 != 0) {
            v1004 = v1006->m0;
            v1087 = (__int64)&lframe;
            v1088 = v1025;
            v1007 = 1;
            v1093 = FUN_140e2bf70(v1086, v1087, v1088);
            v1102 = *(__int64*)v1093;
            if (*(__int64*)v1004 == v1102) {
                v1103 = *(__int64*)((char*)v1093 + 8);
                if (*(__int64*)((char*)v1004 + 8) == v1103) goto L140417a76;
            }
            v1104 = (unsigned char)v1007;
            goto L140417a79;
        }
    }
    L140417a76:;
    v1104 = 0;
    L140417a79:;
    t24 = (unsigned char)v1007 & 1;
    if (t24 != 0) {
        v1105 = *(__int64*)((char*)&lframe + 8);
        if (v1105 != 0) {
            t27 = (__int64)&*(int*)((char*)v1105 + 8);
            t29 = (int)_InterlockedDecrement((long*)t27);
            if (t29 == 0) {
                v1107 = 1;
                ((vc1*)v1105)->s0(v1107);
            }
        }
    }
    if (v1104 != 0) {
        v1121 = v1006->m0;
        v1122 = *(__int64*)((char*)v1085 + 768);
        v1123 = v1025;
        v1124 = v1085;
        FUN_140e2c3e0(v1122, v1124, v1121, v1123);
    }
    return 1;
}
}   // namespace f4m_1404177c0

// @f4 0x140417960
namespace f4m_140417960 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual __int64 s145();
};

struct vc1 {
    virtual void s0(int);
};

struct BGSEquipIndex {
    volatile int iIndex;
};

struct Lambda {
    volatile __int64 m0;
    volatile __int64 m8;
};

extern unsigned char DAT_1458e2998[];
__int64 FUN_14013f6b0(__int64, unsigned int) throw();
void FUN_1401bfee0(__int64, __int64, int);
__int64 FUN_1405643b0(__int64, int);
__int64 FUN_140e2bf70(__int64, __int64, __int64);
void FUN_140e2c3e0(__int64, __int64, __int64, __int64);

int FUN_140417960(Lambda* a0, unsigned int a1)
{
    struct { __int64 q[2]; } lframe;
    Lambda* v1006;
    __int64 v1007;
    BGSEquipIndex v_lh0;
    __int64 v1008;
    __int64 v1013;
    __int64 v1022;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1031;
    __int64 v1040;
    unsigned int v1041;
    __int64 v1042;
    __int64 v1047;
    unsigned int v1056;
    unsigned int v1057;
    __int64 v1058;
    __int64 v1060;
    unsigned int v1059;
    __int64 v1061;
    __int64 v1062;
    unsigned int v1063;
    __declspec(align(16)) int v_lh2;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    __int64 v1067;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    __int64 v1004;
    __int64 v1087;
    __int64 v1088;
    __int64 v1093;
    __int64 v1102;
    __int64 v1103;
    unsigned char v1104;
    __int64 v1105;
    unsigned int v1107;
    __int64 v1121;
    __int64 v1122;
    __int64 v1123;
    __int64 v1124;
    unsigned char t24;
    __int64 t27;
    int t29;
    v1006 = a0;
    v1007 = 0;
    v_lh0.iIndex = 0;
    v1008 = a0->m0;
    v1013 = FUN_14013f6b0(v1008, a1);
    v1022 = v1006->m8;
    v1023 = *(int*)DAT_1458e2998;
    v1024 = *(__int64*)v1022;
    v1025 = v1013;
    if (v1013 != 0) {
        v1031 = ((vc0*)v1024)->s145();
        v1040 = v1031;
        if (v1031 != 0) {
            v1041 = 0;
            v1042 = v1025;
            v1047 = FUN_1405643b0(v1042, v1041);
            v1056 = *(int*)((char*)v1040 + 1512);
            v1057 = (unsigned int)-1;
            v1058 = v1047;
            v1059 = (unsigned int)v1007;
            if (v1056 != 0) {
                v1060 = (unsigned int)v1007;
                L1404179d0:;
                if (v1057 == (unsigned int)-1) {
                    v1061 = *(__int64*)((char*)v1040 + 1496);
                    if (*(__int64*)((char*)v1060 + v1061) == v1058) {
                        v1057 = v1059;
                    }
                    v1059 = v1059 + 1;
                    v1060 = v1060 + 16;
                    if (v1059 < v1056) goto L1404179d0;
                }
            }
            v_lh0.iIndex = (int)v1057;
            v1062 = (__int64)&v_lh0;
        } else {
            v1063 = *(int*)DAT_1458e2998;
            v_lh2 = (int)v1063;
            v1062 = (__int64)&v_lh2;
        }
        v1023 = *(int*)v1062;
    }
    v1064 = v1006->m8;
    v1065 = v1006->m0;
    v1066 = *(__int64*)((char*)v1064 + 8);
    v1067 = *(__int64*)v1066;
    FUN_1401bfee0(v1067, v1065, (int)v1023);
    v1081 = v1006->m8;
    v1082 = v1007;
    (&*(unsigned char*)((char*)v1081 + 33))[0] = 1;
    v1083 = v1006->m8;
    v1084 = *(__int64*)v1083;
    v1085 = (*(unsigned char*)((char*)v1084 + 26) == 65) ? v1084 : v1082;
    if (v1085 != 0) {
        v1086 = *(__int64*)((char*)v1085 + 768);
        if (v1086 != 0) {
            v1004 = v1006->m0;
            v1087 = (__int64)&lframe;
            v1088 = v1025;
            v1007 = 1;
            v1093 = FUN_140e2bf70(v1086, v1087, v1088);
            v1102 = *(__int64*)v1093;
            if (*(__int64*)v1004 == v1102) {
                v1103 = *(__int64*)((char*)v1093 + 8);
                if (*(__int64*)((char*)v1004 + 8) == v1103) goto L140417a76;
            }
            v1104 = (unsigned char)v1007;
            goto L140417a79;
        }
    }
    L140417a76:;
    v1104 = 0;
    L140417a79:;
    t24 = (unsigned char)v1007 & 1;
    if (t24 != 0) {
        v1105 = *(__int64*)((char*)&lframe + 8);
        if (v1105 != 0) {
            t27 = (__int64)&*(int*)((char*)v1105 + 8);
            t29 = (int)_InterlockedDecrement((long*)t27);
            if (t29 == 0) {
                v1107 = 1;
                ((vc1*)v1105)->s0(v1107);
            }
        }
    }
    if (v1104 != 0) {
        v1121 = v1006->m0;
        v1122 = *(__int64*)((char*)v1085 + 768);
        v1123 = v1025;
        v1124 = v1085;
        FUN_140e2c3e0(v1122, v1124, v1121, v1123);
    }
    return 1;
}
}   // namespace f4m_140417960

// @f4 0x140417af0
namespace f4m_140417af0 {
extern unsigned char DAT_142c49db8[];
void FUN_1401a5f50(__int64);
unsigned char FUN_1401a6d20(__int64, int);
int FUN_141b10d80(__int64, __int64, int, int);

int FUN_140417af0(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr;
    __int64 value;
    unsigned int value2;
    __int64 value3;
    __int64 value4;
    __int64 ptr2;
    if (FUN_1401a6d20(obj2, 142) != 0) {
        ptr = *(__int64*)obj;
        value = (__int64)&locals;
        value2 = *(int*)((char*)ptr + 0x10);
        value3 = ptr + 24;
        value4 = *(__int64*)obj2;
        locals.first = (__int64)DAT_142c49db8;
        locals.second = ptr;
        ptr2 = *(__int64*)((char*)ptr + 8) + ((__int64)(unsigned int)FUN_141b10d80(value3, value, value2, 8) << 3);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = value4;
        }
    }
    FUN_1401a5f50(obj2);
    return 1;
}
}   // namespace f4m_140417af0

// @f4 0x140417b90
namespace f4m_140417b90 {
struct QueryContext;
struct QueryEntry;
struct QueryOutput;
struct QueryFilter {};
struct QueryTarget;

struct QueryDispatch
{
    void (*otherOperations[109])();
    void (*visit)(QueryTarget* target, const QueryFilter& filter, QueryOutput& output);
};

struct QueryTarget
{
    const QueryDispatch* dispatch;
};

struct QueryOwner
{
    QueryTarget* target;
};

struct InlineStorage
{
    uint32_t capacity : 31;
    uint32_t usingInlineStorage : 1;

    InlineStorage() : capacity(0), usingInlineStorage(1) {}
    union
    {
        QueryEntry* heapEntries;
        uint64_t inlineEntries[2];
    };
};

struct QueryOutput
{
    InlineStorage storage;
    uint32_t count;
    QueryContext* context;
    size_t contextCount;
    __m128i selection;
    QueryEntry* current;
};

void FUN_141b10d00(uint32_t* count);
void FUN_141b11be0(InlineStorage* storage);
void FUN_141b10fc0(uint32_t* count);

int FUN_140417b90(QueryOwner* owner, QueryContext* context)
{
    QueryOutput output;
    FUN_141b10d00(&output.count);
    output.context = context;
    output.contextCount = 1;
    output.selection = _mm_setzero_si128();
    output.current = 0;

    QueryFilter filter;
    QueryTarget* target = owner->target;
    target->dispatch->visit(target, filter, output);
    if (output.storage.usingInlineStorage || output.storage.heapEntries)
    {
        FUN_141b11be0(&output.storage);
        output.count = 0;
    }
    FUN_141b10fc0(&output.count);
    return 1;
}
}   // namespace f4m_140417b90

// @f4 0x140417c60
namespace f4m_140417c60 {
extern "C" bool FUN_1401a5940(void* self, void* other);

struct FUN_140417c60_Struct {
    void** unk00;
    uint8_t* unk08;
};

extern "C" bool FUN_140417c60(FUN_140417c60_Struct* self, void* other)
{
    void* inner = *self->unk00;
    if (inner != other && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(other) + 0x20) != 0) {
        if (FUN_1401a5940(inner, other)) {
            *self->unk08 = 0;
        }
    }
    return *self->unk08 != 0;
}
}   // namespace f4m_140417c60

// @f4 0x140417cd0
namespace f4m_140417cd0 {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Type2_8
{
	unsigned int u0;
};

unsigned char FUN_1401a5900(unsigned __int64, unsigned __int64);

unsigned int FUN_140417cd0(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = FUN_1401a5900(auiArg1, apThis->p0->u0);
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	return 0;
	}
	++apThis->p8->u0;
	return 1;
}
}   // namespace f4m_140417cd0

// @f4 0x140417d20
namespace f4m_140417d20 {
void* FUN_14008a430(void* key);

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t flags;                         
    uint32_t unk04;                         
    void** items;                           
    uint8_t unk10[N - 8];                   
    BSTArrayBase array;                     
};

static __forceinline void** GetItems_140417d20(BSTSmallArrayHeapAllocator<0x200>* collection)
{
    if (collection->flags & 0x80000000u)
        return (void**)(&collection->items);
    return collection->items;
}

typedef BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x200>> AllocatorFunctor_140417d20;

struct Holder_140417d20
{
    BSTSmallArrayHeapAllocator<0x200>* collection;       
};

struct Context_140417d20
{
    uint8_t unk00[0x18];                    
    void* key;                              
};

static __forceinline void PushBack_140417d20(BSTSmallArrayHeapAllocator<0x200>* collection, void* entry)
{
    uint32_t capacity = collection->flags & 0x7fffffffu;
    AllocatorFunctor_140417d20 allocator(collection);
    uint32_t added = collection->array.AddUninitialized(allocator, capacity, sizeof(void*));
    if (added != UINT32_MAX)
    {
        void** slot = GetItems_140417d20(collection) + added;
        if (slot != 0)
            *slot = entry;
    }
}

// src: PC_PDB_2019 0x140417d20
int FUN_140417d20(Holder_140417d20* holder, const Context_140417d20* context)
{
    void* entry = FUN_14008a430(context->key);
    BSTSmallArrayHeapAllocator<0x200>* collection = holder->collection;

    uint32_t found = UINT32_MAX;
    uint32_t count = collection->array.size;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (GetItems_140417d20(collection)[index] == entry)
            found = index;
    }
    if (found == UINT32_MAX)
        PushBack_140417d20(collection, entry);
    return 1;
}
}   // namespace f4m_140417d20

// @f4 0x140417e20
namespace f4m_140417e20 {
struct Reference;
struct ObjectData
{
    virtual ~ObjectData();
    long referenceCount;
};
struct VisitContext
{
    Reference* reference;
    ObjectData* data;
};
struct VisitCallback
{
    virtual uint32_t Visit(Reference** reference, VisitContext* context);
};
struct VisitOperation
{
    VisitCallback* callback;
    Reference** reference;
};

VisitContext* FUN_1402f7b50(VisitContext* context, Reference* reference, ObjectData* data);

uint32_t FUN_140417e20(VisitOperation* operation, ObjectData* data)
{
    VisitContext context;
    Reference* reference = *operation->reference;
    uint32_t result = operation->callback->Visit(operation->reference,
        FUN_1402f7b50(&context, reference, data));
    ObjectData* retained = context.data;
    if (retained && _InterlockedDecrement(&retained->referenceCount) == 0)
        delete retained;
    return result;
}
}   // namespace f4m_140417e20

// @f4 0x140417eb0
namespace f4m_140417eb0 {
// src: PC_PDB_2019 0x140417eb0 (declaration types; members are read and written at byte offsets)

struct TESForm140417eb0
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (formType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

struct TESBoundObject140417eb0 : TESForm140417eb0
{
};

struct TESObjectMISC140417eb0 : TESBoundObject140417eb0
{
    enum { kFormType = 0x23 };

    uint8_t unk1b[0x158 - 0x1b];
    void* componentData;  // 158: BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>*
};

struct ComponentArray140417eb0;  // BSTArray<TESForm*, BSScrapArrayAllocator>

// BGSTypedFormValuePair::GetFormValue
uint32_t FUN_140154f60(void* array, const TESForm140417eb0* form);
// AddUnique<TESForm*, BSScrapArrayAllocator>
uint32_t FUN_14041a1f0(ComponentArray140417eb0& array, TESForm140417eb0* const& form);

// Lambda: collect every misc item that has the captured component.
struct CollectItemsWithComponent140417eb0
{
    TESForm140417eb0*& component;
    ComponentArray140417eb0& result;

    uint32_t FUN_140417eb0(TESBoundObject140417eb0* const& item);
};

uint32_t CollectItemsWithComponent140417eb0::FUN_140417eb0(TESBoundObject140417eb0* const& item)
{
    TESForm140417eb0* form = item;
    TESObjectMISC140417eb0* misc = (form && form->formType == TESObjectMISC140417eb0::kFormType)
        ? form->As<TESObjectMISC140417eb0>() : 0;
    if (misc && FUN_140154f60(misc->componentData, component)) {
        FUN_14041a1f0(result, item);
    }
    return 1;  // continue
}
}   // namespace f4m_140417eb0

// @f4 0x140417f40
namespace f4m_140417f40 {
struct Form;

struct FormDispatch
{
    void (*formOperations[0x170 / sizeof(void*)])();
    bool (*isCountable)(Form*);
};

struct Form
{
    FormDispatch* dispatch;
    uint32_t flags;
    uint32_t id;
    uint64_t fileState;
    uint16_t fileIndex;
    uint8_t type;
};

struct CountVisitor
{
    uint32_t* total;
    void* inventory;
    const uint8_t* filter;
};

uint32_t FUN_1403ffea0(void* inventory, Form* form, void* extra, bool includeEquipped, void* context);
uint32_t FUN_140400370(void* inventory, Form* form, uint8_t filter);
uint32_t FUN_1403fb480(void* inventory, Form* form);

uint32_t FUN_140417f40(CountVisitor* visitor, Form* form)
{
    if (form->type == 4) {
        *visitor->total += FUN_1403ffea0(visitor->inventory, form, 0, false, 0);
    } else if (form->type == 8) {
        *visitor->total += FUN_140400370(visitor->inventory, form, *visitor->filter);
    } else if (form->dispatch->isCountable(form)) {
        *visitor->total += FUN_1403fb480(visitor->inventory, form);
    }
    return 1;
}
}   // namespace f4m_140417f40

// @f4 0x140417ff0
namespace f4m_140417ff0 {
extern "C" int FUN_1401a61d0(void* self);

struct FUN_140417ff0_Inner {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct FUN_140417ff0_Outer {
    uint8_t unk00[0xf8];
    uint64_t unkf8;
};

struct FUN_140417ff0_Self {
    FUN_140417ff0_Outer* unk00;
    int* unk08;
};

extern "C" int FUN_140417ff0(FUN_140417ff0_Self* self, FUN_140417ff0_Inner** param)
{
    if (self->unk00->unkf8 == 0 && (*param)->unk1a == 0x38) {
        return 1;
    }
    int* counter = self->unk08;
    int result = FUN_1401a61d0(param);
    *counter += result;
    return 1;
}
}   // namespace f4m_140417ff0
