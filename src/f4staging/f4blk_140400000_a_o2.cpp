// src/f4staging/f4blk_140400000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14040a370
namespace f4m_14040a370 {
extern int DAT_1438cce00;
extern int DAT_1438cce04;
extern unsigned char DAT_1438cc980[];
void* FUN_14000a8a0(void*, void*);
void* FUN_1401ab0e0(void*, void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void FUN_14042d9a0(void*, void*);

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
    uint8_t pad41[0xb7];
    void* mf8;
};

void FUN_14040a370(Object* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 0x80, 0, 0);
    void* value7;
    if (result != 0)
    {
        int tmp;
        if (!(apArg1 != 0 && ((*(int*)((uint8_t*)apArg1 + 0x28)) & 0x3ff) == 0))
        {
            FUN_14000a8a0(&tmp, apArg1);
            void* result5 = FUN_1401ab0e0(result, apArg2, &tmp);
            value7 = result5;
        }
        else
        {
            tmp = DAT_1438cce04;
            void* result3 = FUN_1401ab0e0(result, apArg2, &tmp);
            value7 = result3;
        }
    }
    else
    {
        value7 = result;
    }
    apArg1->mf8 = value7;
    FUN_14042d9a0(apArg1->mf8, &apArg1->m40);
}
}   // namespace f4m_14040a370

// @f4 0x14040a430
namespace f4m_14040a430 {
struct MemoryManager;
struct InventoryEventSource;
struct InventoryEventSink
{
    const void* vtable;
};

struct ReferencePosition
{
    float x;
    float y;
    float z;
};

struct TESObjectREFR
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formRuntimeData;
    const void* handleVtable;
    uint32_t handleReferences;
    const void* inactiveGraphEventVtable;
    const void* animationEventVtable;
    InventoryEventSink inventoryEvents;
    const void* animationGraphManagerVtable;
    const void* keywordFormVtable;
    const void* actorValueOwnerVtable;
    const void* actorValueEventSourceVtable;
    void* baseObject;
    ReferencePosition rotation;
    ReferencePosition position;
    void* parentCell;
    void* loadedData;
    void* extraData;
    uint64_t referenceStorageA0;
    uint64_t referenceStorageA8;
    uint64_t referenceStorageB0;
    uint64_t referenceStorageB8;
    uint64_t referenceStorageC0;
    uint64_t referenceStorageC8;
    uint64_t referenceStorageD0;
    uint64_t referenceStorageD8;
    uint64_t referenceStorageE0;
    uint64_t referenceStorageE8;
    uint64_t referenceStorageF0;
    InventoryEventSource* inventoryEventSource;

    void FUN_14040a430();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14042f480(InventoryEventSource* inventoryEventSource, InventoryEventSink* sink);
void FUN_1401ab1c0(InventoryEventSource* inventoryEventSource);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void DestroyInventoryEventSource(InventoryEventSource* inventoryEventSource)
{
    if (inventoryEventSource)
    {
        FUN_1401ab1c0(inventoryEventSource);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, inventoryEventSource, false);
    }
}

void TESObjectREFR::FUN_14040a430()
{
    if (inventoryEventSource)
    {
        FUN_14042f480(inventoryEventSource, &inventoryEvents);
        DestroyInventoryEventSource(inventoryEventSource);
        inventoryEventSource = 0;
    }
}
}   // namespace f4m_14040a430

// @f4 0x14040a4c0
namespace f4m_14040a4c0 {
struct TESObjectREFR;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct NiMatrix3;

struct TESObjectREFR
{
    uint8_t pad0[0xc0];
    unsigned char mc0;
    uint8_t padc1[0xf];
    int md0;
    int md4;
    int md8;
    uint8_t paddc[0x24];
    void* m100;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object3* vf4(void*);
    int m8;
};

struct __declspec(align(16)) NiPoint4
{
    float m0;
    float m4;
    float m8;
    float mc;
    void Set(float a, float b, float c, float d) { m0 = a; m4 = b; m8 = c; mc = d; }
    NiPoint4& operator=(const NiPoint4& other) { Set(other.m0, other.m4, other.m8, other.mc); return *this; }
};

struct NiMatrix3
{
    NiPoint4 mRow[3];
};

struct Object3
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
    virtual int vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void* vf48(void*);
    int m8;
    uint8_t padc[0x34];
    NiMatrix3 m40; // +0x40
};

struct Object4
{
    int m0;
    float m4;
    float m8;
    float mc;
    int m10;
    float m14;
    float m18;
    float m1c;
    int m20;
    float m24;
    float m28;
    float m2c;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
    uint8_t padc[0xc];
    Object7* m18;
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object8
{
    uint8_t pad0[0x10];
    int m10;
    int m14;
    int m18;
    uint8_t pad1c[0x4];
    int m20;
    float m24;
    float m28;
    float m2c;
    int m30;
    float m34;
    float m38;
    float m3c;
    int m40;
    float m44;
    float m48;
    float m4c;
    uint8_t pad50[0x4];
    unsigned char m54;
};

extern "C" void* FUN_1400030d0(int);
extern "C" Object5* FUN_140090920(void*);
extern "C" void* FUN_1400909d0(void*, void*);
extern "C" Object8* FUN_140090b10(void*);
extern "C" Object2* FUN_140093a10(void*);
extern "C" NiMatrix3* FUN_140408790(void*, void*);
extern "C" Object6* FUN_141caa870(void*);

void FUN_14040a4c0(TESObjectREFR* apThis)
{
    NiMatrix3 rot;
    NiMatrix3 rot2;
    Object2* primitive = (Object2*)FUN_140093a10(apThis->m100);
    Object5* multibound = (Object5*)primitive;
    if (primitive != 0)
    {
        Object5* result = (Object5*)FUN_140090920(apThis->m100);
        Object5* value30 = (Object5*)primitive;
        if (result != 0 && primitive->m8 != 2)
        {
            FUN_1400909d0(apThis->m100, 0);
            Object3* shape = (Object3*)primitive->vf4((uint8_t*)apThis + 0xc0);
            shape->vf48((uint8_t*)apThis + 0xd0);
            int kind = shape->vf40();
            if (kind == 2)
            {
                NiMatrix3& orientation = *FUN_140408790(apThis, &rot);
                shape->m40 = orientation;
            }
            Object5* newMultiBound = (Object5*)FUN_140090920(apThis->m100);
            Object5* value26;
            if (newMultiBound != 0)
            {
                _InterlockedIncrement((long*)&newMultiBound->m8);
                value26 = newMultiBound;
            }
            else
            {
                void* memory = FUN_1400030d0(0x20);
                if (memory != 0)
                {
                    Object6* created = (Object6*)FUN_141caa870(memory);
                    if (created != 0)
                    {
                        _InterlockedIncrement((long*)&created->m8);
                        newMultiBound = (Object5*)created;
                    }
                }
                FUN_1400909d0(apThis->m100, newMultiBound);
                value26 = newMultiBound;
            }
            if ((void*)value26->m18 != (void*)shape)
            {
                Object7* oldShape = value26->m18;
                _InterlockedIncrement((long*)&shape->m8);
                value26->m18 = (Object7*)shape;
                if (oldShape != 0)
                {
                    long oldCount = _InterlockedDecrement((long*)&oldShape->m8);
                    if (oldCount == 0)
                    {
                        oldShape->vf1();
                    }
                }
            }
            long newCount = _InterlockedDecrement((long*)&value26->m8);
            if (newCount == 0)
            {
                value26->vf1();
            }
            value30 = value26;
        }
        multibound = value30;
    }
    Object8* occlusion = (Object8*)FUN_140090b10(apThis->m100);
    if (occlusion != 0)
    {
        occlusion->m10 = apThis->md0;
        occlusion->m14 = apThis->md4;
        occlusion->m18 = apThis->md8;
        (&occlusion->m54)[0] = 1;
        NiMatrix3& orientation2 = *FUN_140408790(apThis, &rot2);
        *(NiMatrix3*)&occlusion->m20 = orientation2;
        (&occlusion->m54)[0] = 1;
    }
}
}   // namespace f4m_14040a4c0
