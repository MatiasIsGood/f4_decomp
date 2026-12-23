#include "f4_common.h"
#include <windows.h>

extern void* DAT_142db8cc0;
extern void* DAT_142c17680;
extern void* DAT_142c177f0;
extern void* DAT_142c177e8;
extern void* DAT_142c177b0;

void FUN_14054ab00(void* stream);

struct StreamObject_14148c660
{
    void* vtable;                 
    int32_t unk08;                
    int32_t unk0c;                
    uint8_t unk10[0x78];          
    void* streamVtable;           
    uint8_t unk90[0x78];          
};

void FUN_14148c660(StreamObject_14148c660* object)
{
    void* vtable = object->vtable;
    uint8_t* base = reinterpret_cast<uint8_t*>(object) + 0x88;
    int32_t offset = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable) + 4);
    *reinterpret_cast<void**>(base + offset - 0x88) = &DAT_142db8cc0;

    void* vtable2 = *reinterpret_cast<void**>(base - 0x88);
    int32_t offset2 = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable2) + 4);
    *reinterpret_cast<int32_t*>(base + offset2 - 0x8c) = offset2 - 0x88;

    FUN_14054ab00(base - 0x80);

    reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c17680)(base - 0x78);

    *reinterpret_cast<void**>(base) = DAT_142c177f0;
    *reinterpret_cast<void**>(base) = DAT_142c177e8;

    reinterpret_cast<void(__cdecl*)(void*)>(DAT_142c177b0)(base);
}
