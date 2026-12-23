// src/f4staging/f4blk_142790000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142799000
namespace f4m_142799000 {
struct Holder;

Holder* FUN_142799000(Holder* self)
{
    return self;
}
}   // namespace f4m_142799000

// @f4 0x142799010
namespace f4m_142799010 {
void* FUN_142799010(void* self) {
    return self;
}
}   // namespace f4m_142799010

// @f4 0x142799020
namespace f4m_142799020 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142799020(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142799020

// @f4 0x142799030
namespace f4m_142799030 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143082888;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_52f4adbe_Move(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &DAT_143082888;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace f4m_142799030

// @f4 0x1427990d0
namespace f4m_1427990d0 {
// src: reasoned name

extern unsigned char DAT_1438c3020[];

void* FUN_1427990d0()
{
    return DAT_1438c3020;
}
}   // namespace f4m_1427990d0

// @f4 0x1427990e0
namespace f4m_1427990e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1427990e0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1427990e0

// @f4 0x142799130
namespace f4m_142799130 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_142799130(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_142799130

// @f4 0x142799190
namespace f4m_142799190 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object5* m8;
    uint8_t pad10[0x8];
    unsigned char m18;
    uint8_t pad19[0x27];
    unsigned char m40;
    uint8_t pad41[0xf];
    unsigned char m50;
    uint8_t pad51[0x2f];
    unsigned char m80;
    uint8_t pad81[0x2f];
    unsigned char mb0;
    uint8_t padb1[0x2f];
    unsigned char me0;
    uint8_t pade1[0x2f];
    unsigned char m110;
    uint8_t pad111[0x2f];
    unsigned char m140;
    uint8_t pad141[0x2f];
    unsigned char m170;
    uint8_t pad171[0x2f];
    unsigned char m1a0;
    uint8_t pad1a1[0x27];
    unsigned char m1c8;
    uint8_t pad1c9[0x17];
    unsigned char m1e0;
    uint8_t pad1e1[0x7];
    unsigned char m1e8;
    uint8_t pad1e9[0xf];
    unsigned char m1f8;
};

struct Object2
{
    uint8_t pad0[0x4];
    uint32_t m4;
    uint32_t m8;
    uint32_t mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
    void* m10;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
};

struct Object5
{
    virtual void* vf0(int);
    int m8;
};

void FUN_141323ac0(void*);
void FUN_1416372e0(void*);
void FUN_141b10fc0(void*);
void FUN_141b14580(void*, void*);
void FUN_141b41e60(void*);
void FUN_142708740(void*);
void FUN_142791b40(void*);
void FUN_1427a1f80(void*, void*, unsigned char);
void FUN_1427a67b0(Object2*);
void FUN_1427a6850(void*);
void FUN_1427a6920(void*);
void FUN_1427a85a0(void*, unsigned char);
void FUN_1427aa670();

void FUN_142799190(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1 + 0x1a0);
    Object3* cur = (Object3*)sub->m20;
    uint32_t count;
    void* zero;

    if (cur != 0)
    {
        count = sub->m4;
        if (count != 0)
        {
            zero = 0;
            do
            {
                count--;
                if (cur->m10 != zero)
                {
                    Object4* value6 = cur->m8;
                    if (value6 != 0)
                    {
                        FUN_1427a6850(&((Object4*)((uint8_t*)value6 - 0x8))->m10);
                        FUN_141b14580(((Object4*)((uint8_t*)value6 - 0x8))->m0, (uint8_t*)value6 - 8);
                    }
                    cur->m10 = zero;
                    FUN_141b41e60(cur);
                }
                cur = (Object3*)((uint8_t*)cur + 0x18);
            } while (count != 0);
        }
        else
        {
            zero = 0;
        }
    }
    else
    {
        zero = 0;
        sub->m4 = (uint32_t)zero;
    }
    uint32_t result = sub->m4;
    sub->m8 = result;
    sub->mc = result;
    FUN_141323ac0((uint8_t*)apArg1 + 0x1f8);
    FUN_141b41e60((uint8_t*)apArg1 + 0x1e8);
    FUN_1427a85a0((uint8_t*)apArg1 + 0x1c8, 1);
    FUN_141b10fc0((uint8_t*)apArg1 + 0x1e0);
    FUN_1427a67b0(sub);
    FUN_1427a6850((uint8_t*)apArg1 + 0x170);
    FUN_1427a6850((uint8_t*)apArg1 + 0x140);
    FUN_1427a1f80((uint8_t*)apArg1 + 0x110, FUN_1427aa670, 1);
    FUN_142708740((uint8_t*)apArg1 + 0xe0);
    FUN_1416372e0((uint8_t*)apArg1 + 0xb0);
    FUN_142708740((uint8_t*)apArg1 + 0x80);
    FUN_1427a6920((uint8_t*)apArg1 + 0x50);
    FUN_141b41e60((uint8_t*)apArg1 + 0x40);
    FUN_142791b40((uint8_t*)apArg1 + 0x18);
    if (apArg1->m8 != 0)
    {
        Object5* value28 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value28->vf0(1);
        }
    }
    FUN_141b41e60(apArg1);
}
}   // namespace f4m_142799190

// @f4 0x142799310
namespace f4m_142799310 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    uint8_t pad44[0x4];
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    void* m50; // +0x50
    void* m58; // +0x58
    int m60; // +0x60
    uint8_t pad64[0x4];
    unsigned char m68; // +0x68
    uint8_t pad69[0x7];
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    uint8_t pad84[0x4];
    unsigned char m88; // +0x88
    uint8_t pad89[0x7];
    void* m90; // +0x90
    void* m98; // +0x98
};

extern unsigned char DAT_1430828c8[];
void FUN_141b10d00(void*);

Object* FUN_142799310(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_1430828c8;
    apArg1->m8 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    FUN_141b10d00(&apArg1->m48);
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    FUN_141b10d00(&apArg1->m68);
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    FUN_141b10d00(&apArg1->m88);
    apArg1->m90 = apArg3;
    apArg1->m98 = apArg4;
    return apArg1;
}
}   // namespace f4m_142799310

// @f4 0x142799b50
namespace f4m_142799b50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_142799b50(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_142799b50
