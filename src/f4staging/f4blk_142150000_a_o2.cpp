// src/f4staging/f4blk_142150000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14215a380
namespace f4m_14215a380 {
void FUN_1421595a0();

void FUN_14215a380(void)
{
    FUN_1421595a0();
    return;
}
}   // namespace f4m_14215a380

// @f4 0x14215a5a0
namespace f4m_14215a5a0 {
void FUN_14215a390();

void FUN_14215a5a0(void)
{
    FUN_14215a390();
    return;
}
}   // namespace f4m_14215a5a0

// @f4 0x14215a5b0
namespace f4m_14215a5b0 {
void FUN_142080fd0(void* a, void* b);

void FUN_14215a5b0(void* unused1, void* unused2, void* arg3, void* arg4)
{
    FUN_142080fd0(arg4, arg3);
}
}   // namespace f4m_14215a5b0

// @f4 0x14215a7e0
namespace f4m_14215a7e0 {
extern "C" int32_t DAT_14657e428;
extern "C" void (*DAT_14657e420)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14215a7e0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657e420(DAT_14657e428 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14215a7e0

// @f4 0x14215a8f0
namespace f4m_14215a8f0 {
struct RefCounted_14215a930;

struct RefCounted_14215a8f0 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint32_t refCount;           
};

struct SourceObject_14215a8f0 {
    uint64_t unk00;              
    uint64_t unk08;              
    void* unk10;                 
};

void* FUN_1421a1f80(void* source, RefCounted_14215a8f0** out);
void FUN_1420810c0(void* context, void* value);
void FUN_1421aca00(RefCounted_14215a930*);

void FUN_14215a8f0(void* arg1, void* arg2, SourceObject_14215a8f0* source, void* context)
{
    RefCounted_14215a8f0* local;
    void* value = FUN_1421a1f80(source->unk10, &local);
    FUN_1420810c0(context, value);
    RefCounted_14215a8f0* object = local;
    if (--object->refCount == 0)
        FUN_1421aca00((RefCounted_14215a930*)object);
}
}   // namespace f4m_14215a8f0

// @f4 0x14215a930
namespace f4m_14215a930 {
struct Context_14215a930 {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* data;
};

struct RefCounted_14215a930 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

void* FUN_1421a25c0(void* first, RefCounted_14215a930** outObject, uint8_t* source);
void FUN_1420810c0(void* target, void* result);
void FUN_1421aca00(RefCounted_14215a930* object);

void FUN_14215a930(void* unused, Context_14215a930* second, Context_14215a930* third, void* target)
{
    RefCounted_14215a930* object;
    void* result = FUN_1421a25c0(third->data, &object, second->data + 0x70);
    FUN_1420810c0(target, result);
    RefCounted_14215a930* obj = object;
    if (--obj->refCount == 0)
        FUN_1421aca00(obj);
}
}   // namespace f4m_14215a930

// @f4 0x14215ad40
namespace f4m_14215ad40 {
extern "C" int32_t DAT_14657d438;
extern "C" void (*DAT_14657d430)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14215ad40(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657d430(DAT_14657d438 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14215ad40
