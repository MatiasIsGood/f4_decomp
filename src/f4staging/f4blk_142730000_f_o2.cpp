// src/f4staging/f4blk_142730000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14273fbe0
namespace f4m_14273fbe0 {
struct Context_14273fbe0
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
    void* handler;  
};

struct Capture_14273fbe0
{
    void* text;      
    uint32_t* code;  
};

struct Message_14273fbe0
{
    void* vtable;                
    Capture_14273fbe0* capture;  
};

struct Object_14273fbe0
{
    void* data; 
};

struct Locals_14273fbe0
{
    Capture_14273fbe0 capture;   
    Message_14273fbe0 message;   
    Object_14273fbe0 str;   
};

extern uint8_t DAT_14307f8f0;

extern "C" void FUN_14270a120(void* destination, void* text, uint32_t code);
extern "C" void FUN_141b41ca0(Object_14273fbe0* result);
extern "C" void FUN_14270a8f0(void* handler, Message_14273fbe0* message, uint32_t code);
extern "C" void FUN_141b41e60(Object_14273fbe0* str);
extern "C" void FUN_14270a140(Message_14273fbe0* message);

void FUN_14273fbe0(Context_14273fbe0* context, void* text, uint32_t code)
{
    void* handler = context->handler;
    Locals_14273fbe0 locals;

    locals.capture.code = &code;
    uint32_t savedCode = code;
    locals.capture.text = text;

    FUN_14270a120(&locals.message, text, code);
    locals.message.vtable = &DAT_14307f8f0;
    locals.message.capture = &locals.capture;

    FUN_141b41ca0(&locals.str);
    FUN_14270a8f0(handler, &locals.message, savedCode);
    FUN_141b41e60(&locals.str);
    FUN_14270a140(&locals.message);
}
}   // namespace f4m_14273fbe0

// @f4 0x14273fc70
namespace f4m_14273fc70 {
extern unsigned char DAT_14307f908[];
void FUN_141b41ca0(__int64);
void FUN_141b41e60(__int64);
void FUN_14270a120(__int64);
void FUN_14270a140(__int64);
void FUN_14270a8f0(__int64, __int64, int);

void FUN_14273fc70(__int64 a0, __int64 a1, unsigned int a2, unsigned int a3)
{
    struct { __int64 q[7]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1038;
    unsigned int v1039;
    __int64 v1040;
    __int64 v1054;
    __int64 v1068;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 128));
    v1005 = (__int64)((__int64)&a2);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)((__int64)(a0));
    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)((__int64)(v1005));
    v1006 = (__int64)((__int64)&a3);
    v1007 = (__int64)((__int64)&lframe);
    v1008 = (unsigned int)((unsigned int)(a3));
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)((__int64)(a1));
    *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)((__int64)(v1006));
    FUN_14270a120((__int64)(v1007));
    v1022 = (__int64)((__int64)DAT_14307f908);
    v1023 = (__int64)((__int64)&lframe + (__int64)16);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1022);
    v1024 = (__int64)((__int64)&lframe + (__int64)24);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1024);
    FUN_141b41ca0((__int64)(v1023));
    v1038 = (__int64)((__int64)&lframe);
    v1039 = (unsigned int)(v1008);
    v1040 = (__int64)(v1004);
    FUN_14270a8f0((__int64)(v1040), (__int64)(v1038), (int)((int)(v1039)));
    v1054 = (__int64)((__int64)&lframe + (__int64)16);
    FUN_141b41e60((__int64)(v1054));
    v1068 = (__int64)((__int64)&lframe);
    FUN_14270a140((__int64)(v1068));
    return;
}
}   // namespace f4m_14273fc70
