#include "f4_common.h"

namespace {

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned int DAT_1438cce04;
extern float DAT_145ac7a08;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct MemoryManager_140e37ec0 {
};

struct Result_140e37ec0 {
    uint32_t unk00; 
    float unk04;    
    float unk08;    
    float unk0c;    
    unsigned int unk10;    
    unsigned int unk14;    


    Result_140e37ec0() : unk10(0xff7fffff) {
        unk14 = 0;
        unk00 = 0;
        unk04 = DAT_145c08da0;
        unk08 = DAT_145c08da4;
        (&unk0c)[0] = DAT_145c08da8;
        unk10 = 0xff7fffff;
        unk14 = DAT_1438cce04;
    }
};

struct Holder_140e37ec0 {
    uint8_t unk00[0x4b8];      
    Result_140e37ec0* result;  
};

struct Self_140e37ec0 {
    uint8_t unk00[0x10];       
    Holder_140e37ec0* holder;  
};

struct Arg3_140e37ec0 {
    float unk00; 
    float unk04; 
    float unk08; 
};

struct Extra_140e37ec0 {
    uint8_t unk00[0x28]; 
    uint32_t unk28;      
};


extern "C" void FUN_141b0f450(void* allocator, unsigned int* state);
extern "C" void FUN_14000a8a0(unsigned int* value, void* ref);
extern "C" void* FUN_141b0efd0(void* manager, unsigned __int64 size, unsigned int alignment, bool inPlace);

}  // namespace

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}


// src: PC_PDB_2019 0x140e37ec0
void FUN_140e37ec0(Self_140e37ec0* self, void* unused, Arg3_140e37ec0* arg3, uint32_t arg4, Extra_140e37ec0* arg5)
{
    Holder_140e37ec0* holder = self->holder;
    if (holder == 0)
        return;

    Result_140e37ec0* result = holder->result;
    if (result == 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        void* mem = FUN_141b0efd0(DAT_1438cc980, 0x18, 0, false);
        result = mem ? new (mem) Result_140e37ec0() : 0;
    }

    result->unk00 = arg4;
    result->unk04 = arg3->unk00;
    result->unk08 = arg3->unk04;
    result->unk0c = arg3->unk08;

    unsigned int value;
    *(float*)&value = DAT_145ac7a08;
    result->unk10 = value;

    if (arg5 != 0 && (arg5->unk28 & 0x3ff) == 0)
        result->unk14 = DAT_1438cce04;
    else
    {
        FUN_14000a8a0((unsigned int*)&value, arg5);
        result->unk14 = value;
    }

    self->holder->result = result;
}
