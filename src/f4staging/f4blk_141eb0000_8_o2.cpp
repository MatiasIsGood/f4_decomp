// src/f4staging/f4blk_141eb0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x141eb87c0
namespace f4m_141eb87c0 {
extern "C" {
    extern void* DAT_142e89308[];
    void __fastcall FUN_141f88350(void* p, uint32_t id);
    void __fastcall FUN_1414b01e0(void* dst, const char* s);
}

struct _141eb87c0_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141eb87c0_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141eb87c0_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x98];
    _141eb87c0_Base(uint32_t id) { FUN_141f88350(this, id); }
};

struct _141eb87c0_Mid : public _141eb87c0_Base {
    _141eb87c0_Mid(uint32_t id) : _141eb87c0_Base(id) {
        vtbl = DAT_142e89308;
    }
};

struct _141eb87c0_Op : public _141eb87c0_Mid {
    _141eb87c0_Arr a1;
    _141eb87c0_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141eb87c0_Op();
};

_141eb87c0_Op::_141eb87c0_Op() : _141eb87c0_Mid(0x1f) {
    FUN_1414b01e0(nameSlot, "Object-Space Mesh Mesh Deform Operator (PN)");
}
}   // namespace f4m_141eb87c0

// @f4 0x141eb8830
namespace f4m_141eb8830 {
struct Operator_141eb7da0;

// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141eb8830 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

// A heap block of items; the top bit of capacity marks storage that must not be freed.
struct HeapArray_141eb8830 {
    void* items;            // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0c
};

struct Operator_141eb8830 {
    const void* vtable;     // 0x00
    uint8_t unk08[0xa0];
    HeapArray_141eb8830 second;   // 0xa8
    HeapArray_141eb8830 first;    // 0xb8
};

extern const char DAT_142e89308;
extern uint8_t DAT_14382a4d0[];
void FUN_141f88430(Operator_141eb7da0*);

static inline MemoryAllocator_141eb8830* Allocator_141eb8830()
{
    return reinterpret_cast<MemoryAllocator_141eb8830*>(DAT_14382a4d0);
}

static inline void Release_141eb8830(HeapArray_141eb8830* array, uint32_t stride)
{
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141eb8830()->unk20(array->items, (capacity & 0x3fffffff) * stride);
    array->items = 0;
    array->capacity = 0x80000000;
}

void FUN_141eb8830(Operator_141eb8830* self)
{
    self->vtable = &DAT_142e89308;
    Release_141eb8830(&self->first, 512);
    Release_141eb8830(&self->second, 256);
    FUN_141f88430((Operator_141eb7da0*)self);
}
}   // namespace f4m_141eb8830

// @f4 0x141eb88f0
namespace f4m_141eb88f0 {
class hclObjectSpaceMeshMeshDeformPNOperator;

unsigned int FUN_141eb88f0(const hclObjectSpaceMeshMeshDeformPNOperator*)
{
    return 1u;
}
}   // namespace f4m_141eb88f0

// @f4 0x141eb8900
namespace f4m_141eb8900 {
void FUN_141f884f0(void*, void*);

void* FUN_141eb8900(void* apArg1, void* apArg2)
{
    FUN_141f884f0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141eb8900

// @f4 0x141eb8920
namespace f4m_141eb8920 {
void FUN_141fb0710(void* context, uint32_t buffer);
void FUN_141fb0540(void* context, uint32_t buffer, uint32_t flags);
void FUN_141fb2930(void* deformer, void* context, uint32_t buffer, uint32_t pass);

// src: RTTI
class hclObjectSpaceMeshMeshDeformPNOperator
{
public:
    void FUN_141eb8920(void* context);

    uint8_t  unk00[0x20];
    uint32_t inputBuffer;  // 0x20
    uint32_t outputBuffer; // 0x24
    uint8_t  unk28[0x28];
    uint8_t  deformer[0x10]; // 0x50
};

// Virtual slot 7: prepares the input buffer, then runs both deform passes into the output buffer.
void hclObjectSpaceMeshMeshDeformPNOperator::FUN_141eb8920(void* context)
{
    FUN_141fb0710(context, inputBuffer);
    FUN_141fb0540(context, inputBuffer, 0);
    FUN_141fb2930(deformer, context, outputBuffer, 0);
    FUN_141fb2930(deformer, context, outputBuffer, 1);
}
}   // namespace f4m_141eb8920

// @f4 0x141eb8990
namespace f4m_141eb8990 {
extern "C" DWORD DAT_145b02f18;
extern "C" const char DAT_142c630d0[];

struct TimerEntry
{
    const char* m_name;
    unsigned int m_time;
    unsigned int m_pad;
};

struct TimerBuffer
{
    char m_pad0[8];
    TimerEntry* m_current;
    char m_pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timer_begin(TimerBuffer* tls, const char* name)
{
    TimerEntry*& current = tls->m_current;
    if (current < tls->m_end)
    {
        current->m_name = name;
        unsigned long long stamp = __rdtsc();
        current->m_time = (unsigned int)stamp;
        current = current + 1;
    }
}

namespace hclObjectSpaceDeformer
{
    struct LocalBlockPN;
    struct LocalBlockUnpackedPN;
}

namespace hclNSObjectSpaceDeformer
{
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
    struct IgnoreComponent;
}

class hclBuffer;

class hclObjectSpaceMeshMeshDeformOperator
{
    char m_baseData[168];

protected:
    template <class A, class B, class C, class D, class E, class F>
    void _executeCpu(A const*, hclBuffer const&, hclBuffer const&) const;
};

template <class T>
struct BlockArray
{
    T* m_data;
    int m_size;
    int m_capacity;
};

class hclBuffer
{
    char m_data[272];
};

class hclObjectSpaceMeshMeshDeformPNOperator : public hclObjectSpaceMeshMeshDeformOperator
{
public:
    BlockArray<hclObjectSpaceDeformer::LocalBlockPN> m_localPNs;
    BlockArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN> m_localUnpackedPNs;

    void executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const;
};

// src: PC_PDB_2019 0x141eb8990
void hclObjectSpaceMeshMeshDeformPNOperator::executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const
{
    TimerBuffer* __restrict tls = (TimerBuffer*)TlsGetValue(DAT_145b02f18);
    timer_begin(tls, "TtObject-Space Mesh Mesh Deform (PN)");

    int component = ((const char*)&bufferOut)[0x20];
    component &= 1;
    int normal = ((const char*)&bufferOut)[0x48];
    normal &= 1;
    component = (component << 4) + normal;

    if (m_localPNs.m_size > 0)
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        }
    }
    else
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        }
    }

    timer_begin(tls, DAT_142c630d0);
}
}   // namespace f4m_141eb8990
