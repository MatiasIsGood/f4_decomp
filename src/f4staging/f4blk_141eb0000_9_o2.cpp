// src/f4staging/f4blk_141eb0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <limits.h>
#include <intrin.h>

// @f4 0x141eb95c0
namespace f4m_141eb95c0 {
extern "C" {
    extern void* DAT_142e89538[];
    void __fastcall FUN_141f88350(void* p, uint32_t id);
    void __fastcall FUN_1414b01e0(void* dst, const char* s);
}

struct _141eb95c0_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141eb95c0_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141eb95c0_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x98];
    _141eb95c0_Base(uint32_t id) { FUN_141f88350(this, id); }
};

struct _141eb95c0_Mid : public _141eb95c0_Base {
    _141eb95c0_Mid(uint32_t id) : _141eb95c0_Base(id) {
        vtbl = DAT_142e89538;
    }
};

struct _141eb95c0_Op : public _141eb95c0_Mid {
    _141eb95c0_Arr a1;
    _141eb95c0_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141eb95c0_Op();
};

_141eb95c0_Op::_141eb95c0_Op() : _141eb95c0_Mid(0x20) {
    FUN_1414b01e0(nameSlot, "Object-Space Mesh Mesh Deform Operator (PNT)");
}
}   // namespace f4m_141eb95c0

// @f4 0x141eb9630
namespace f4m_141eb9630 {
struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* buffer, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* buffer, int32_t bytes);
};

extern HavokAllocator DAT_14382a4d0;
extern const void* const DAT_142e89538[];

struct DeformOperator
{
    const void* const* dispatch;
    unsigned char operatorState[0xa0];
};
void FUN_141f88430(DeformOperator* op);

template <class Entry>
struct DeformationBuffer
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void ClearAndDeallocate()
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
        {
            HavokAllocator* heap = &DAT_14382a4d0;
            heap->BufferFree(entries, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Entry)));
        }
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct PositionNormalBlock { float values[96]; };
struct PositionNormalTangentBlock { float values[192]; };

struct MeshDeformPNTOperator : DeformOperator
{
    DeformationBuffer<PositionNormalBlock> positionNormalBlocks;
    DeformationBuffer<PositionNormalTangentBlock> positionNormalTangentBlocks;

    void FUN_141eb9630();
};

void MeshDeformPNTOperator::FUN_141eb9630()
{
    dispatch = DAT_142e89538;
    positionNormalTangentBlocks.ClearAndDeallocate();
    positionNormalBlocks.ClearAndDeallocate();
    FUN_141f88430(this);
}
}   // namespace f4m_141eb9630

// @f4 0x141eb96f0
namespace f4m_141eb96f0 {
class hclObjectSpaceMeshMeshDeformPNTOperator;

unsigned int FUN_141eb96f0(const hclObjectSpaceMeshMeshDeformPNTOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141eb96f0

// @f4 0x141eb9700
namespace f4m_141eb9700 {
void FUN_141f884f0(void*, void*);

void* FUN_141eb9700(void* apArg1, void* apArg2)
{
    FUN_141f884f0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141eb9700

// @f4 0x141eb9720
namespace f4m_141eb9720 {
struct UsageCollector141eb9720;
// Register the read usage of a buffer, and its usage by component.
void FUN_141fb0710(UsageCollector141eb9720* collector, uint32_t buffer);
void FUN_141fb0540(UsageCollector141eb9720* collector, uint32_t buffer, uint32_t component);
// Register one output component of the deform.
void FUN_141fb2930(void* deformer, UsageCollector141eb9720* collector, uint32_t buffer, uint32_t component);

// Stand-in for hclObjectSpaceMeshMeshDeformPNTOperator.
struct MeshDeformOperator141eb9720 {
    char pad00[0x20];
    uint32_t inputBuffer;   // 20
    uint32_t outputBuffer;  // 24
    char pad28[0x28];
    char deformer[0x10];    // 50

    void FUN_141eb9720(UsageCollector141eb9720* collector);
};

// src: RTTI - hclObjectSpaceMeshMeshDeformPNTOperator, virtual function slot 7: register buffer usage
// (input buffer, then position, normal and tangent of the output buffer).
void MeshDeformOperator141eb9720::FUN_141eb9720(UsageCollector141eb9720* collector)
{
    FUN_141fb0710(collector, inputBuffer);
    FUN_141fb0540(collector, inputBuffer, 0);
    FUN_141fb2930(deformer, collector, outputBuffer, 0);
    FUN_141fb2930(deformer, collector, outputBuffer, 1);
    FUN_141fb2930(deformer, collector, outputBuffer, 2);
}
}   // namespace f4m_141eb9720

// @f4 0x141eb97b0
namespace f4m_141eb97b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

struct ProfileEntry_141eb97b0
{
    const char* name;
    uint32_t cycles;
};

struct ProfileContext_141eb97b0
{
    uint64_t unk00;
    ProfileEntry_141eb97b0* writePos;
    uint64_t unk10;
    ProfileEntry_141eb97b0* endPos;

    void Push(const char* name)
    {
        ProfileEntry_141eb97b0* entry = writePos;
        if (entry < endPos)
        {
            entry->name = name;
            uint32_t t = (uint32_t)__rdtsc();
            ProfileEntry_141eb97b0* next = entry + 1;
            entry->cycles = t;
            writePos = next;
        }
    }
};

struct MeshObject_141eb97b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    void* unkA8;
    int32_t unkB0;
    uint32_t unkB4;
    void* unkB8;
};

struct FlagsObject_141eb97b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int8_t unk20;
    uint8_t unk21;
    uint16_t unk22;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    int8_t unk48;
    uint8_t unk49;
    uint16_t unk4A;
    uint32_t unk4C;
    uint64_t unk50;
    uint64_t unk58;
    int8_t unk60;
};

extern uint32_t DAT_145b02f18;
extern const char DAT_142c630d0[];

void FUN_141eb9ab0(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);
void FUN_141eb9c40(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);
void FUN_141eb9dd0(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);
void FUN_141eb9f60(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);
void FUN_141eba0f0(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);
void FUN_141eba280(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);
void FUN_141eba410(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);
void FUN_141eba5a0(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);

void FUN_141eb97b0(MeshObject_141eb97b0* mesh, void* arg2, FlagsObject_141eb97b0* arg3)
{
    ProfileContext_141eb97b0* context = (ProfileContext_141eb97b0*)TlsGetValue(DAT_145b02f18);
    context->Push("TtObject-Space Mesh Mesh Deform (PNT)");

    unsigned code = (arg3->unk48 & 1) << 4;
    code += (arg3->unk20 & 1) << 8;
    code += arg3->unk60 & 1;

    if (mesh->unkB0 > 0)
    {
        void* data = mesh->unkA8;
        switch (code)
        {
        case 0x100:
            FUN_141eb9f60(mesh, data, arg2, arg3);
            break;
        case 0x110:
            FUN_141eb9dd0(mesh, data, arg2, arg3);
            break;
        case 0x111:
            FUN_141eb9c40(mesh, data, arg2, arg3);
            break;
        default:
            FUN_141eb9ab0(mesh, data, arg2, arg3);
            break;
        }
    }
    else
    {
        void* data = mesh->unkB8;
        switch (code)
        {
        case 0x100:
            FUN_141eba5a0(mesh, data, arg2, arg3);
            break;
        case 0x110:
            FUN_141eba410(mesh, data, arg2, arg3);
            break;
        case 0x111:
            FUN_141eba280(mesh, data, arg2, arg3);
            break;
        default:
            FUN_141eba0f0(mesh, data, arg2, arg3);
            break;
        }
    }

    context->Push(DAT_142c630d0);
}
}   // namespace f4m_141eb97b0
