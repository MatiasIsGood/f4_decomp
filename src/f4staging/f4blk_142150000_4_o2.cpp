// src/f4staging/f4blk_142150000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421543e0
namespace f4m_1421543e0 {
struct Object;

struct Object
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
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93(int, int);
    uint8_t pad8[0x350];
    unsigned char m358; // +0x358
    uint8_t pad359[0x3716f];
    unsigned char m374c8; // +0x374c8
};

void FUN_142150780(void*, void*, void*, void*, void*, void*, int, int, void*, void*);

void FUN_1421543e0(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, int apArg7, int apArg8, void* apArg9)
{
    FUN_142150780(&apArg1->m358, apArg2, apArg3, apArg4, apArg5, apArg6, apArg7, apArg8, apArg9, &apArg1->m374c8);
    apArg1->vf88();
    apArg1->vf93(6, 6 - 5);
}
}   // namespace f4m_1421543e0

// @f4 0x142154470
namespace f4m_142154470 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class ScaleformRenderD3D1xDeviceContext
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0(unsigned int indexCount, unsigned int instanceCount, unsigned int startIndexLocation, int baseVertexLocation, unsigned int startInstanceLocation);
};

class ScaleformRenderD3D1xHAL
{
public:
    uint8_t unknown000[0x38690];
    ScaleformRenderD3D1xDeviceContext* pDeviceContext;

    void FUN_142154470(unsigned int indexCount, unsigned int vertexCount, unsigned int meshCount, unsigned __int64 indexPtr, unsigned __int64 vertexOffset);
};

void ScaleformRenderD3D1xHAL::FUN_142154470(unsigned int indexCount, unsigned int vertexCount, unsigned int meshCount, unsigned __int64 indexPtr, unsigned __int64 vertexOffset)
{
    pDeviceContext->unknown0a0(indexCount, meshCount, (unsigned int)indexPtr, (int)vertexOffset, 0);
}
}   // namespace f4m_142154470

// @f4 0x1421544a0
namespace f4m_1421544a0 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1421544a0(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5,uint32_t argument6)
{
                     ((Callback4V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x38690) + 0x60)))((uint64_t)(*(int64_t **)(argument1 + 0x38690)), (uint64_t)(argument2), (uint64_t)(argument5), (uint64_t)(argument6));
  return;
}
}   // namespace f4m_1421544a0

// @f4 0x1421548e0
namespace f4m_1421548e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void FUN_1421548e0(int64_t argument1,uint64_t argument2)
{
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x38690) + 0x68)))((uint64_t)(*(int64_t **)(argument1 + 0x38690)), (uint64_t)(argument2), (uint64_t)(0));
  return;
}
}   // namespace f4m_1421548e0

// @f4 0x142154900
namespace f4m_142154900 {
extern uint32_t DAT_142ebc358;
extern uint32_t DAT_142ebc35c;

struct SubObject_142154900 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90(uint32_t arg0, uint32_t arg1, uint64_t* value,
                        uint32_t* first, uint32_t* second) = 0;
};

struct MainObject_142154900 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8(uint32_t arg0, uint32_t arg1) = 0;

    uint8_t pad08[0x38688];             
    SubObject_142154900* subObject;     
    uint8_t pad38698[0x228];            
    uint64_t value;                     
};

void FUN_142154900(MainObject_142154900* object)
{
    uint64_t current = object->value;
    object->subObject->unk90(0, 1, &current, &DAT_142ebc358, &DAT_142ebc35c);
    object->unk2e8(6, 1);
}
}   // namespace f4m_142154900
