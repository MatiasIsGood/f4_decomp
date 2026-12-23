// src/f4staging/f4blk_1403f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403f0390
namespace f4m_1403f0390 {
extern "C" void* FUN_140154b60(void* self, uint32_t type);
extern "C" void FUN_1401acb20(void* self, void* param);

struct FUN_1403f0390_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
};

extern "C" void FUN_1403f0390(FUN_1403f0390_Struct* self, void* param_rdx)
{
    if (self->unkF8 == 0)
    {
        void* obj = (void*)self->unkE0;
        if (obj != nullptr)
        {
            void* result = FUN_140154b60(obj, 0x544e4343);
            if (result != nullptr)
            {
                void** vtable = (void**)self->unk00;
                typedef void (*FUN_VTABLE_FUNC)(void*, void*);
                FUN_VTABLE_FUNC func = (FUN_VTABLE_FUNC)vtable[0xA7];
                func(self, result);
            }
        }
    }

    void* target = (void*)self->unkF8;
    if (target != nullptr)
    {
        FUN_1401acb20(target, param_rdx);
    }
}
}   // namespace f4m_1403f0390

// @f4 0x1403f0400
namespace f4m_1403f0400 {
extern uint32_t DAT_1438cce04;

void* FUN_140154b60(void* handle, uint32_t fourCC);
void FUN_14000a8a0(uint32_t* value, void* object);
void FUN_1401ab0e0(void* target, void* source, uint32_t* value);
void FUN_1401acc00(void* target, void* arg);
void FUN_1401ab1c0(void* target);

struct Target_1403f0400 {
    uint8_t unk00[0x80];
};

typedef void (*VTableEntry_1403f0400)(void* self, void* result);

struct Object_1403f0400 {
    VTableEntry_1403f0400* unk00;
    uint8_t unk08[0x20];
    uint32_t flags;
    uint8_t unk2c[0xb4];
    void* unkE0;
    uint8_t unkE8[0x10];
    void* unkF8;
};

void FUN_1403f0400(void* objectPtr, void* arg)
{
    Object_1403f0400* object = (Object_1403f0400*)objectPtr;

    if (object->unkF8 == 0 && object->unkE0 != 0) {
        void* match = FUN_140154b60(object->unkE0, 0x544e4343);
        if (match)
            object->unk00[167](object, match);
    }

    if (object->unkF8 != 0)
        FUN_1401acc00(object->unkF8, arg);
    else {
        uint32_t value;
        if ((object->flags & 0x3ff) == 0) {
            value = DAT_1438cce04;
        } else {
            FUN_14000a8a0(&value, object);
        }

        void* source = 0;
        if (object->unkE0)
            source = FUN_140154b60(object->unkE0, 0x544e4343);

        Target_1403f0400 target;
        FUN_1401ab0e0(&target, source, &value);
        FUN_1401acc00(&target, arg);
        FUN_1401ab1c0(&target);
    }
}
}   // namespace f4m_1403f0400
