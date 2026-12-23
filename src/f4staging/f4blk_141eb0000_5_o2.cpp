// src/f4staging/f4blk_141eb0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141eb5930
namespace f4m_141eb5930 {
// Bone-space mesh mesh deform operator, PNT variant. Builds the operator: it runs the
// hclBoneSpaceMeshMeshDeformOperator base with kind 0x1C, installs this operator's own
// vtable, clears the two caches that follow the base, and labels the named object the base
// carries at +0x10.
// src: RTTI (this function is what stores ??_7hclBoneSpaceMeshMeshDeformPNTOperator@@6B@, and
// the executable carries the complete-object locator for the same class name)

struct hclBoneSpaceMeshMeshDeformPNTOperator;

extern "C" {

// Runs the hclBoneSpaceMeshMeshDeformOperator base of an operator.
void FUN_141f7eec0(hclBoneSpaceMeshMeshDeformPNTOperator* self, uint32_t kind);

// Gives the named object an operator label.
void FUN_1414b01e0(void* named, const char* label);

// const hclBoneSpaceMeshMeshDeformPNTOperator::`vftable'
extern unsigned char DAT_142e85f28;
}

struct hclBoneSpaceMeshMeshDeformPNTOperator
{
    void*         vftable;      // 0x00
    uint32_t      field_08;     // 0x08 set by the base
    uint32_t      field_0C;     // 0x0C set by the base
    unsigned char named[0x88];  // 0x10 named object held by the operator base
    uint64_t      field_98;     // 0x98
    uint32_t      field_A0;     // 0xA0
    uint32_t      field_A4;     // 0xA4
    uint64_t      field_A8;     // 0xA8
    uint32_t      field_B0;     // 0xB0
    uint32_t      field_B4;     // 0xB4
};

hclBoneSpaceMeshMeshDeformPNTOperator* FUN_141eb5930(hclBoneSpaceMeshMeshDeformPNTOperator* self)
{
    FUN_141f7eec0(self, 0x1C);

    // Installed before anything else of this operator is touched: from here on the object
    // dispatches as a PNT operator while the rest of it is still being filled in.
    void*& table = self->vftable;
    table = &DAT_142e85f28;

    self->field_A4 = 0x80000000;
    self->field_98 = 0;

    // This one is cleared here: the label's text is taken straight after it, and the two caches
    // that follow it are cleared after that.
    uint32_t& clearedA0 = self->field_A0;
    clearedA0 = 0;

    self->field_A8 = 0;
    self->field_B0 = 0;
    self->field_B4 = 0x80000000;

    FUN_1414b01e0(self->named, "Bone-Space Mesh Mesh Deform Operator (PNT)");
    return self;
}
}   // namespace f4m_141eb5930

// @f4 0x141eb59a0
namespace f4m_141eb59a0 {
struct Operator_141eb4350;

// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141eb59a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

// A heap block of items; the top bit of capacity marks storage that must not be freed.
struct HeapArray_141eb59a0 {
    void* items;            // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0c
};

struct Operator_141eb59a0 {
    const void* vtable;     // 0x00
    uint8_t unk08[0x90];
    HeapArray_141eb59a0 second;   // 0x98
    HeapArray_141eb59a0 first;    // 0xa8
};

extern const char DAT_142e85f28;
extern uint8_t DAT_14382a4d0[];
void FUN_141f7ef90(Operator_141eb4350*);

static inline MemoryAllocator_141eb59a0* Allocator_141eb59a0()
{
    return reinterpret_cast<MemoryAllocator_141eb59a0*>(DAT_14382a4d0);
}

static inline void Release_141eb59a0(HeapArray_141eb59a0* array, uint32_t stride)
{
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141eb59a0()->unk20(array->items, (capacity & 0x3fffffff) * stride);
    array->items = 0;
    array->capacity = 0x80000000;
}

void FUN_141eb59a0(Operator_141eb59a0* self)
{
    self->vtable = &DAT_142e85f28;
    Release_141eb59a0(&self->first, 768);
    Release_141eb59a0(&self->second, 512);
    FUN_141f7ef90((Operator_141eb4350*)self);
}
}   // namespace f4m_141eb59a0

// @f4 0x141eb5a60
namespace f4m_141eb5a60 {
class hclBoneSpaceMeshMeshDeformPNTOperator;

unsigned int FUN_141eb5a60(const hclBoneSpaceMeshMeshDeformPNTOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141eb5a60

// @f4 0x141eb5a70
namespace f4m_141eb5a70 {
void FUN_141f7f020(void*, void*);

void* FUN_141eb5a70(void* apArg1, void* apArg2)
{
    FUN_141f7f020(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141eb5a70

// @f4 0x141eb5a90
namespace f4m_141eb5a90 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	char pad28[0x18];
	Member40_Object k40;
};

void FUN_141fb0710(unsigned __int64, unsigned int);
void FUN_141fb0540(unsigned __int64, unsigned int, unsigned int);
void FUN_141fb2580(void*, unsigned __int64, unsigned int, unsigned int);

void FUN_141eb5a90(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141fb0710(auiArg1, apThis->u20);
	FUN_141fb0540(auiArg1, apThis->u20, 0);
	FUN_141fb2580(&apThis->k40, auiArg1, apThis->u24, 0);
	FUN_141fb2580(&apThis->k40, auiArg1, apThis->u24, 1);
	FUN_141fb2580(&apThis->k40, auiArg1, apThis->u24, 2);
}
}   // namespace f4m_141eb5a90

// @f4 0x141eb5b20
namespace f4m_141eb5b20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    bool pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object2
{
    const char* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x20];
    signed char m20;
    int8_t pad21[0x27];
    signed char m48;
    int8_t pad49[0x17];
    signed char m60;
};

struct Object4
{
    uint8_t pad0[0x98];
    void* m98;
    int ma0;
    uint8_t pada4[0x4];
    void* ma8;
    void FUN_141eb5b20(void* apArg2, Object3* apArg3);
};

extern int DAT_145b02f18;
extern unsigned char DAT_142c630d0[];
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);
void FUN_141eb5d00(void*, void*, void*, void*);
void FUN_141eb5e90(void*, void*, void*, void*);
void FUN_141eb6020(void*, void*, void*, void*);
void FUN_141eb61b0(void*, void*, void*, void*);
void FUN_141eb6340(void*, void*, void*, void*);
void FUN_141eb64d0(void*, void*, void*, void*);
void FUN_141eb6660(void*, void*, void*, void*);
void FUN_141eb67f0(void*, void*, void*, void*);

void Object4::FUN_141eb5b20(void* apArg2, Object3* apArg3)
{
    Object* __restrict result = TlsGetValue(DAT_145b02f18);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtBone-Space Mesh Mesh Deform (PNT)";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    auto t1 = apArg3->m60;
    auto t2 = apArg3->m48;
    uint32_t value = (((t2) & 1) << 4u) + (((&apArg3->m20)[0] & 1) << 8) + (1 & t1);
    if (this->ma0 > 0) {
        void* value8 = this->m98;
        switch (value)
        {
        case 0x100: FUN_141eb61b0(this, value8, apArg2, apArg3); break;
        case 0x110: FUN_141eb6020(this, value8, apArg2, apArg3); break;
        case 0x111: FUN_141eb5e90(this, value8, apArg2, apArg3); break;
        default: FUN_141eb5d00(this, value8, apArg2, apArg3); break;
        }
    } else {
        void* value12 = this->ma8;
        switch (value)
        {
        case 0x100: FUN_141eb67f0(this, value12, apArg2, apArg3); break;
        case 0x110: FUN_141eb6660(this, value12, apArg2, apArg3); break;
        case 0x111: FUN_141eb64d0(this, value12, apArg2, apArg3); break;
        default: FUN_141eb6340(this, value12, apArg2, apArg3); break;
        }
    }
    if ((void*)result->m8 < (void*)result->m18)
    {
        result->m8->m0 = (const char*)DAT_142c630d0;
        Object2* value16 = result->m8;
        value16->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value16->m10;
    }
}
}   // namespace f4m_141eb5b20
