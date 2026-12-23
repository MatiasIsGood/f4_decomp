// src/f4staging/f4blk_141eb0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141eb7d30
namespace f4m_141eb7d30 {
extern "C" {
    extern void* DAT_142e89658[];
    void __fastcall FUN_141f88350(void* p, uint32_t id);
    void __fastcall FUN_1414b01e0(void* dst, const char* s);
}

struct _141eb7d30_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141eb7d30_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141eb7d30_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x98];
    _141eb7d30_Base(uint32_t id) { FUN_141f88350(this, id); }
};

struct _141eb7d30_Mid : public _141eb7d30_Base {
    _141eb7d30_Mid(uint32_t id) : _141eb7d30_Base(id) {
        vtbl = DAT_142e89658;
    }
};

struct _141eb7d30_Op : public _141eb7d30_Mid {
    _141eb7d30_Arr a1;
    _141eb7d30_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141eb7d30_Op();
};

_141eb7d30_Op::_141eb7d30_Op() : _141eb7d30_Mid(0x1e) {
    FUN_1414b01e0(nameSlot, "Object-Space Mesh Mesh Deform Operator (P)");
}
}   // namespace f4m_141eb7d30

// @f4 0x141eb7da0
namespace f4m_141eb7da0 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141eb7da0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

// A heap block of items; the top bit of capacity marks storage that must not be freed.
struct HeapArray_141eb7da0 {
    void* items;            // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0c
};

struct Operator_141eb7da0 {
    const void* vtable;     // 0x00
    uint8_t unk08[0xa0];
    HeapArray_141eb7da0 second;   // 0xa8
    HeapArray_141eb7da0 first;    // 0xb8
};

extern const char DAT_142e89658;
extern uint8_t DAT_14382a4d0[];

void FUN_141f88430(Operator_141eb7da0* self);

static inline MemoryAllocator_141eb7da0* Allocator_141eb7da0()
{
    return reinterpret_cast<MemoryAllocator_141eb7da0*>(DAT_14382a4d0);
}

static inline void Release_141eb7da0(HeapArray_141eb7da0* array, uint32_t stride)
{
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141eb7da0()->unk20(array->items, (capacity & 0x3fffffff) * stride);
    array->items = 0;
    array->capacity = 0x80000000;
}

void FUN_141eb7da0(Operator_141eb7da0* self)
{
    self->vtable = &DAT_142e89658;
    Release_141eb7da0(&self->first, 256);
    Release_141eb7da0(&self->second, 128);
    FUN_141f88430(self);
}
}   // namespace f4m_141eb7da0

// @f4 0x141eb7e60
namespace f4m_141eb7e60 {
class hclObjectSpaceMeshMeshDeformPOperator;

unsigned int FUN_141eb7e60(const hclObjectSpaceMeshMeshDeformPOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141eb7e60

// @f4 0x141eb7e70
namespace f4m_141eb7e70 {
void FUN_141f884f0(void*, void*);

void* FUN_141eb7e70(void* apArg1, void* apArg2)
{
    FUN_141f884f0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141eb7e70

// @f4 0x141eb7e90
namespace f4m_141eb7e90 {
struct Object;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	char pad28[0x28];
	Member50_Object k50;
};

void FUN_141fb0710(unsigned __int64, unsigned int);
void FUN_141fb0540(unsigned __int64, unsigned int, unsigned int);
void FUN_141fb2930(void*, unsigned __int64, unsigned int, unsigned int);

void FUN_141eb7e90(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141fb0710(auiArg1, apThis->u20);
	FUN_141fb0540(auiArg1, apThis->u20, 0);
	FUN_141fb2930(&apThis->k50, auiArg1, apThis->u24, 0);
}
}   // namespace f4m_141eb7e90

// @f4 0x141eb7ee0
namespace f4m_141eb7ee0 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long tlsIndex);

extern const char DAT_142c630d0[];  // "Et"
extern const char DAT_142e9c5d8[];  // "TtObject-Space Mesh Mesh Deform (P)"
extern unsigned DAT_145b02f18;

struct hclBuffer {
    char pad[0x20];
    uint8_t m_flags;
};

struct hclObjectSpaceMeshMeshDeformPOperator {
    char pad[0xa8];
    void* m_localPs_data;              // 0xa8
    int32_t m_localPs_size;            // 0xb0
    char pad2[0x4];
    void* m_localUnpackedPs_data;      // 0xb8
};

extern "C" {
void FUN_141eb8180(hclObjectSpaceMeshMeshDeformPOperator* pOperator, void* pData, const hclBuffer* pInputMesh, const hclBuffer* pBufferOut);
void FUN_141eb8310(hclObjectSpaceMeshMeshDeformPOperator* pOperator, void* pData, const hclBuffer* pInputMesh, const hclBuffer* pBufferOut);
void FUN_141eb84a0(hclObjectSpaceMeshMeshDeformPOperator* pOperator, void* pData, const hclBuffer* pInputMesh, const hclBuffer* pBufferOut);
void FUN_141eb8630(hclObjectSpaceMeshMeshDeformPOperator* pOperator, void* pData, const hclBuffer* pInputMesh, const hclBuffer* pBufferOut);
}

void __fastcall FUN_141eb7ee0(
    hclObjectSpaceMeshMeshDeformPOperator* pOperator,
    const hclBuffer* pInputMesh,
    const hclBuffer* pBufferOut)  // src: PDB 1.10.155 (hclObjectSpaceMeshMeshDeformPOperator::executeCpu)
{
    unsigned long slotID = DAT_145b02f18;
    unsigned __int64* pValue = (unsigned __int64*)TlsGetValue(slotID);
    unsigned __int64 cursor = pValue[1];

    if (cursor < pValue[3]) {
        *(unsigned __int64*)cursor = (unsigned __int64)DAT_142e9c5d8;
        uint32_t timeLow = (uint32_t)__rdtsc();
        *(uint32_t*)(cursor + 8) = timeLow;
        pValue[1] = cursor + 16;
    }

    if (pOperator->m_localPs_size > 0) {
        void* pData = pOperator->m_localPs_data;
        if (pBufferOut->m_flags & 1) {
            FUN_141eb8310(pOperator, pData, pInputMesh, pBufferOut);
        } else {
            FUN_141eb8180(pOperator, pData, pInputMesh, pBufferOut);
        }
    } else {
        void* pData = pOperator->m_localUnpackedPs_data;
        if (pBufferOut->m_flags & 1) {
            FUN_141eb8630(pOperator, pData, pInputMesh, pBufferOut);
        } else {
            FUN_141eb84a0(pOperator, pData, pInputMesh, pBufferOut);
        }
    }

    unsigned __int64 cursor2 = pValue[1];
    if (cursor2 < pValue[3]) {
        *(unsigned __int64*)cursor2 = (unsigned __int64)DAT_142c630d0;
        *(uint32_t*)(cursor2 + 8) = (uint32_t)__rdtsc();
        pValue[1] = cursor2 + 16;
    }
}
}   // namespace f4m_141eb7ee0
