// src/f4staging/f4blk_140290000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14029a330
namespace f4m_14029a330 {
struct Object_14029a330 {
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    uint64_t unk40;             
    void* unk48;                
};

struct Context_14029a330 {
    void** result;              
    Object_14029a330** object;  
};

struct NameInfo_14029a330 {
    const char* name;           
    uint32_t unk08;             
};

struct Scratch_14029a330 {
    char buffer[0x1000];        
    NameInfo_14029a330 info;    
};

struct String_14029a330 {
    const char* text;           
};

extern "C" const char DAT_142c4bb83;
extern "C" void* FUN_141ba1eb0(void* allocator, int count);
extern "C" int FUN_14029ddd0(Context_14029a330* context, const void* value);
extern "C" const char* FUN_141b41fe0(const char* name);
extern "C" void FUN_1402a1d30(char* buffer, const char* format, const char* value);
extern "C" void* FUN_141b41d40(String_14029a330* self, const char* text);
extern "C" void FUN_141b41e60(String_14029a330* self);

int FUN_14029a330(Object_14029a330* object, const char* name)
{
    String_14029a330 value;
    void* result = FUN_141ba1eb0(object->unk48, 1);
    Context_14029a330 context;
    context.result = &result;
    context.object = &object;
    int status = FUN_14029ddd0(&context, name);
    if (status != -1)
        return status;

    Scratch_14029a330 scratch;
    scratch.info.name = 0;
    scratch.info.unk08 = 0;
    const char* source = FUN_141b41fe0(name);
    FUN_1402a1d30(scratch.buffer, "%s_skin", source);
    const char* chosen = scratch.info.name != 0 ? scratch.info.name : &DAT_142c4bb83;
    void* built = FUN_141b41d40(&value, chosen);
    int outcome = FUN_14029ddd0(&context, built);
    FUN_141b41e60(&value);
    return outcome;
}
}   // namespace f4m_14029a330

// @f4 0x14029a720
namespace f4m_14029a720 {
struct Object;

struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010[0x10];
    uint8_t unknown020[0x10];
    uint8_t unknown030[0x10];
    uint8_t unknown040[0x10];
    uint8_t unknown050[0x10];
    uint8_t unknown060[0x10];
    uint8_t unknown070[0x10];
    uint8_t unknown080[0x1];
    uint8_t unknown081[0x1];
    uint8_t unknown082[0x1];
    uint8_t unknown083[0xd];
    uint16_t unknown090;
};

void FUN_141d2a450(void*, uint16_t, uint64_t, uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, Object*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*);  // BSGraphics::Utility::UnpackVertexData (src: PDB 1.10.155)

namespace BSDismember {
    void ExtractVertexData(void*, uint16_t, uint64_t, Object*);
}

// src: PDB 1.10.155 (function name, parameter names)
void BSDismember::ExtractVertexData(void* vertices, uint16_t index, uint64_t vertexDesc, Object* vD)
{
    vD->unknown090 = index;
    FUN_141d2a450(vertices, index, vertexDesc, vD->unknown020, vD->unknown060, vD->unknown070, vD->unknown030, vD->unknown040, vD->unknown050, vD, vD->unknown010, vD->unknown080, vD->unknown081, vD->unknown082, vD->unknown083);
}
}   // namespace f4m_14029a720
