// src/f4staging/f4blk_141eb0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141eba730
namespace f4m_141eba730 {
extern "C" {
    extern void* DAT_142e89418[];
    void __fastcall FUN_141f88350(void* p, uint32_t id);
    void __fastcall FUN_1414b01e0(void* dst, const char* s);
}

struct _141eba730_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141eba730_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141eba730_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x98];
    _141eba730_Base(uint32_t id) { FUN_141f88350(this, id); }
};

struct _141eba730_Mid : public _141eba730_Base {
    _141eba730_Mid(uint32_t id) : _141eba730_Base(id) {
        vtbl = DAT_142e89418;
    }
};

struct _141eba730_Op : public _141eba730_Mid {
    _141eba730_Arr a1;
    _141eba730_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141eba730_Op();
};

_141eba730_Op::_141eba730_Op() : _141eba730_Mid(0x21) {
    FUN_1414b01e0(nameSlot, "Object-Space Mesh Mesh Deform Operator (PNTB)");
}
}   // namespace f4m_141eba730

// @f4 0x141eba7a0
namespace f4m_141eba7a0 {
struct Operator_141eb7da0;

// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141eba7a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

// A heap block of items; the top bit of capacity marks storage that must not be freed.
struct HeapArray_141eba7a0 {
    void* items;            // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0c
};

struct Operator_141eba7a0 {
    const void* vtable;     // 0x00
    uint8_t unk08[0xa0];
    HeapArray_141eba7a0 second;   // 0xa8
    HeapArray_141eba7a0 first;    // 0xb8
};

extern const char DAT_142e89418;
extern uint8_t DAT_14382a4d0[];
void FUN_141f88430(Operator_141eb7da0*);

static inline MemoryAllocator_141eba7a0* Allocator_141eba7a0()
{
    return reinterpret_cast<MemoryAllocator_141eba7a0*>(DAT_14382a4d0);
}

static inline void Release_141eba7a0(HeapArray_141eba7a0* array, uint32_t stride)
{
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141eba7a0()->unk20(array->items, (capacity & 0x3fffffff) * stride);
    array->items = 0;
    array->capacity = 0x80000000;
}

void FUN_141eba7a0(Operator_141eba7a0* self)
{
    self->vtable = &DAT_142e89418;
    Release_141eba7a0(&self->first, 1024);
    Release_141eba7a0(&self->second, 512);
    FUN_141f88430((Operator_141eb7da0*)self);
}
}   // namespace f4m_141eba7a0

// @f4 0x141eba860
namespace f4m_141eba860 {
class hclObjectSpaceMeshMeshDeformPNTBOperator;

unsigned int FUN_141eba860(const hclObjectSpaceMeshMeshDeformPNTBOperator*)
{
    return 1u;
}
}   // namespace f4m_141eba860

// @f4 0x141eba870
namespace f4m_141eba870 {
void FUN_141f884f0(void*, void*);

void* FUN_141eba870(void* apArg1, void* apArg2)
{
    FUN_141f884f0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141eba870

// @f4 0x141eba890
namespace f4m_141eba890 {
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

void FUN_141eba890(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141fb0710(auiArg1, apThis->u20);
	FUN_141fb0540(auiArg1, apThis->u20, 0);
	FUN_141fb2930(&apThis->k50, auiArg1, apThis->u24, 0);
	FUN_141fb2930(&apThis->k50, auiArg1, apThis->u24, 1);
	FUN_141fb2930(&apThis->k50, auiArg1, apThis->u24, 2);
	FUN_141fb2930(&apThis->k50, auiArg1, apThis->u24, 3);
}
}   // namespace f4m_141eba890

// @f4 0x141eba930
namespace f4m_141eba930 {
struct MonitorEvent
{
    const char* name;
    uint32_t timestamp;
};

struct MonitorStream
{
    MonitorEvent* begin;
    MonitorEvent* head;
    MonitorEvent* limit;
    MonitorEvent* end;
    void Record(const char* name)
    {
        MonitorEvent* entry = head;
        if (entry < end)
        {
            entry->name = name;
            entry->timestamp = static_cast<uint32_t>(__rdtsc());
            head = entry + 1;
        }
    }
};

extern uint32_t DAT_145b02f18;
extern const char DAT_142c630d0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

// Stand-in (layout not in the pack): names from PDB 1.10.155. The flag at +0x10 is read here as a sign-extended
// byte (movsx byte; and 1), so it is modelled as hkInt8; bytes 0x0d-0x0f are unknown.
struct hclVectorBuffer
{
    void* m_bufferStart;            // 0x00
    unsigned int m_numElements;     // 0x08
    unsigned char m_stride;         // 0x0c
    char unknown0d[3];              // 0x0d
    hkInt8 m_flags;                 // 0x10
};

struct hclTriangleBuffer
{
    void* m_bufferStart;            // 0x00
    unsigned int m_numElements;     // 0x08
    unsigned char m_stride;         // 0x0c
};

class hclBuffer
{
public:
    void* vtbl;                     // 0x00 (hkReferencedObject)
    unsigned int m_memSizeAndRefCount;  // 0x08
    hclVectorBuffer m_positions;    // 0x10
    hclTriangleBuffer m_triangles;  // 0x28
    hclVectorBuffer m_normals;      // 0x38
    hclVectorBuffer m_tangents;     // 0x50
    hclVectorBuffer m_biTangents;   // 0x68
};

namespace hclObjectSpaceDeformer
{
    struct LocalBlockPNTB;
    struct LocalBlockUnpackedPNTB;
}

namespace hclNSObjectSpaceDeformer
{
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
}


class hclObjectSpaceMeshMeshDeformOperator
{
protected:
    template <class LocalBlockType, class BlockDataType, class P, class N, class T, class B>
    void _executeCpu(const LocalBlockType* localBlocks, const hclBuffer& inputMesh, const hclBuffer& bufferOut) const;
public:
    char pad00[0xa8];
};

class hclObjectSpaceMeshMeshDeformPNTBOperator : public hclObjectSpaceMeshMeshDeformOperator
{
public:
    void executeCpu(const hclBuffer& inputMesh, const hclBuffer& bufferOut) const;

    hkArray<hclObjectSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator> m_localPNTBs;                 // 0xa8
    hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator> m_localUnpackedPNTBs; // 0xb8
};

using namespace hclObjectSpaceDeformer;
using namespace hclNSObjectSpaceDeformer;

// src: PC_PDB_2019 0x141eba930
void hclObjectSpaceMeshMeshDeformPNTBOperator::executeCpu(const hclBuffer& inputMesh, const hclBuffer& bufferOut) const
{
    MonitorStream* stream = static_cast<MonitorStream*>(TlsGetValue(DAT_145b02f18));
    {
        MonitorEvent* entry = stream->head;
        if (entry < stream->end)
        {
            entry->name = "TtObject-Space Mesh Mesh Deform (PNTB)";
            uint32_t t = static_cast<uint32_t>(__rdtsc());
            entry->timestamp = t;
            stream->head = entry + 1;
        }
    }
    const int key = ((bufferOut.m_positions.m_flags & 1) ? 0x1000 : 0) + ((bufferOut.m_normals.m_flags & 1) ? 0x100 : 0) + ((bufferOut.m_tangents.m_flags & 1) ? 0x10 : 0) + ((bufferOut.m_biTangents.m_flags & 1) ? 1 : 0);
    if (m_localPNTBs.getSize() > 0)
    {
        switch (key)
        {
        case 0x1000: _executeCpu<LocalBlockPNTB, PackedBlockData, SIMDComponent, FloatComponent, FloatComponent, FloatComponent>(m_localPNTBs.begin(), inputMesh, bufferOut); break;
        case 0x1100: _executeCpu<LocalBlockPNTB, PackedBlockData, SIMDComponent, SIMDComponent, FloatComponent, FloatComponent>(m_localPNTBs.begin(), inputMesh, bufferOut); break;
        case 0x1110: _executeCpu<LocalBlockPNTB, PackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, FloatComponent>(m_localPNTBs.begin(), inputMesh, bufferOut); break;
        case 0x1111: _executeCpu<LocalBlockPNTB, PackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, SIMDComponent>(m_localPNTBs.begin(), inputMesh, bufferOut); break;
        default: _executeCpu<LocalBlockPNTB, PackedBlockData, FloatComponent, FloatComponent, FloatComponent, FloatComponent>(m_localPNTBs.begin(), inputMesh, bufferOut); break;
        }
    }
    else
    {
        switch (key)
        {
        case 0x1000: _executeCpu<LocalBlockUnpackedPNTB, UnpackedBlockData, SIMDComponent, FloatComponent, FloatComponent, FloatComponent>(m_localUnpackedPNTBs.begin(), inputMesh, bufferOut); break;
        case 0x1100: _executeCpu<LocalBlockUnpackedPNTB, UnpackedBlockData, SIMDComponent, SIMDComponent, FloatComponent, FloatComponent>(m_localUnpackedPNTBs.begin(), inputMesh, bufferOut); break;
        case 0x1110: _executeCpu<LocalBlockUnpackedPNTB, UnpackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, FloatComponent>(m_localUnpackedPNTBs.begin(), inputMesh, bufferOut); break;
        case 0x1111: _executeCpu<LocalBlockUnpackedPNTB, UnpackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, SIMDComponent>(m_localUnpackedPNTBs.begin(), inputMesh, bufferOut); break;
        default: _executeCpu<LocalBlockUnpackedPNTB, UnpackedBlockData, FloatComponent, FloatComponent, FloatComponent, FloatComponent>(m_localUnpackedPNTBs.begin(), inputMesh, bufferOut); break;
        }
    }
    stream->Record(DAT_142c630d0);
}
}   // namespace f4m_141eba930
