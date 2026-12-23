// src/f4staging/f4blk_140250000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x140253090
namespace f4m_140253090 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hknpTriangleShape
{
public:
    static hknpTriangleShape* createEmptyTriangleShape(float radius);
    void setVertices(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c);

    static hknpTriangleShape* createTriangleShape(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, float radius);
};

// src: PC_PDB_2019 0x140253090
hknpTriangleShape* hknpTriangleShape::createTriangleShape(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, float radius)
{
    hknpTriangleShape* shape = createEmptyTriangleShape(radius);
    shape->setVertices(a, b, c);
    return shape;
}
}   // namespace f4m_140253090

// @f4 0x1402530f0
namespace f4m_1402530f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1402530f0(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_1402530f0

// @f4 0x140253130
namespace f4m_140253130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140253130(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140253130

// @f4 0x140253170
namespace f4m_140253170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140253170(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140253170

// @f4 0x1402531b0
namespace f4m_1402531b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1402531b0(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_1402531b0

// @f4 0x1402531f0
namespace f4m_1402531f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1402531f0(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_1402531f0

// @f4 0x140253230
namespace f4m_140253230 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140253230(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140253230

// @f4 0x140253270
namespace f4m_140253270 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140253270(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140253270

// @f4 0x1402532b0
namespace f4m_1402532b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1402532b0(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_1402532b0

// @f4 0x1402532f0
namespace f4m_1402532f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1402532f0(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_1402532f0

// @f4 0x140253330
namespace f4m_140253330 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140253330(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140253330

// @f4 0x140253370
namespace f4m_140253370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140253370(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140253370

// @f4 0x1402533b0
namespace f4m_1402533b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1402533b0(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_1402533b0

// @f4 0x140253c60
namespace f4m_140253c60 {
// addr: 0x140253c60
// src: reasoned from PC_PDB_2019 0x140253c60
// hkArray<hknpBodyCinfo,hkContainerHeapAllocator>::expandOne

struct hknpBodyCinfo_140253c60
{
    uint64_t m_storage[12];
};

struct hkArrayBodyCinfo_140253c60
{
    hknpBodyCinfo_140253c60* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint8_t DAT_14382a4d0;

// hkArrayUtil::_reserveMore
void FUN_1414d7200(void* allocator, void* array, int sizeElem);
// hknpBodyCinfo constructor
void FUN_1414db1e0(hknpBodyCinfo_140253c60* self);

hknpBodyCinfo_140253c60* FUN_140253c60(hkArrayBodyCinfo_140253c60* array)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x60);

    hknpBodyCinfo_140253c60* slot = array->m_data + array->m_size;
    if (slot != 0)
        FUN_1414db1e0(slot);

    return array->m_data + array->m_size++;
}
}   // namespace f4m_140253c60

// @f4 0x140253cc0
namespace f4m_140253cc0 {
struct Object_140253cc0
{
    __m128 unk00;                   
    __m128 unk10;                   
    __m128 unk20;                   
    __m128 unk30;                   
    __m128 unk40;                   
    uint64_t unk50;                 
    uint32_t unk58;                 
    uint32_t unk5c;                 
    uint64_t unk60;                 
    uint64_t unk68;                 
    uint64_t unk70;                 
    uint64_t unk78;                 
};

struct EntryArray_140253cc0
{
    Object_140253cc0* data;          
    int32_t size;                   
    uint32_t flags;                 
};

extern uint8_t DAT_14382a4d0[];
extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern __m128 DAT_143828650;
extern __m128 DAT_143828480;
void FUN_1414d7200(void*,void*,int);
void FUN_1416550c0(uint32_t* object, uint32_t a, uint32_t b);

Object_140253cc0* FUN_140253cc0(EntryArray_140253cc0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(reinterpret_cast<uint8_t*>(&DAT_14382a4d0), (void*)array, 0x80);

    Object_140253cc0* entry = array->data + array->size;
    if (entry != 0)
    {
        __m128 v0 = DAT_143828620;
        __m128 v1 = DAT_143828630;
        __m128 v2 = DAT_143828640;
        __m128 v3 = DAT_143828650;
        entry->unk00 = v0;
        entry->unk10 = v1;
        entry->unk20 = v2;
        entry->unk30 = v3;
        entry->unk40 = DAT_143828480;
        (&entry->unk50)[0] = 0;
        entry->unk58 = 0xffffffff;
        entry->unk00.m128_u32[3] = 0x3f000040;
        FUN_1416550c0(&entry->unk5c, 0, 30);
    }

    return array->data + array->size++;
}
}   // namespace f4m_140253cc0
