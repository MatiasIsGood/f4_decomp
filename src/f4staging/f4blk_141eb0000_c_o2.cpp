// src/f4staging/f4blk_141eb0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ebc3e0
namespace f4m_141ebc3e0 {
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    __forceinline static hkMonitorStream& getInstance();
    __forceinline hkBool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

__forceinline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *hkMonitorStream__m_instance.getData();
}

struct hclVectorBuffer
{
    hkVector4f* m_bufferStart;
    unsigned int m_stride;
    unsigned char m_type;
    unsigned int m_numElements;
};

struct hclTriangleBuffer
{
    const unsigned short* m_indices;
    unsigned int m_numTriangles;
    unsigned short m_format;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

class hclMeshBoneDeformOperator
{
private:
    void _buildTriangleTransforms(
        const hclBuffer& inputMesh,
        hkArray<hkMatrix4f, hkContainerHeapAllocator>& triangleTransforms) const;
};

// src: PC_PDB_2019 0x141ebc3e0
void hclMeshBoneDeformOperator::_buildTriangleTransforms(
    const hclBuffer& inputMesh,
    hkArray<hkMatrix4f, hkContainerHeapAllocator>& triangleTransforms) const
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtBuild Triangle Transforms";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hclVectorBuffer& posBuf = inputMesh.m_positions;
    const hclTriangleBuffer& triBuf = inputMesh.m_triangles;
    const unsigned int numTriangles = triBuf.m_numTriangles;
    const hkVector4f* positions = posBuf.m_bufferStart;
    const unsigned short* indices = triBuf.m_indices;
    for (unsigned int i = 0; i < numTriangles; ++i)
    {
        const hkVector4f& v0 = positions[*indices++];
        const hkVector4f& v1 = positions[*indices++];
        const hkVector4f& v2 = positions[*indices++];
        hkMatrix4f& transform = triangleTransforms[i];
        hkVector4f center;
        center.setAdd(v0, v1);
        center.add(v2);
        center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f edge0;
        edge0.setSub(v0, center);
        hkVector4f edge1;
        edge1.setSub(v1, center);
        hkVector4f normal;
        normal.setCross(edge0, edge1);
        transform.setCols(edge0, edge1, normal, center);
        transform.resetFourthRow();
    }

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}
}   // namespace f4m_141ebc3e0

// @f4 0x141ebc6b0
namespace f4m_141ebc6b0 {
// src: PC_PDB_2019 0x141ebc6b0

struct hkStringPtr {
    const char* m_ptr;
};

extern "C" {
void FUN_1414b0120(hkStringPtr* self, const char* text);
hkStringPtr& FUN_1414b01e0(hkStringPtr* self, const char* text);
}

struct hkArray {
    void*   m_data;
    int     m_size;
    int     m_capacity;
    hkArray() : m_data(nullptr), m_size(0), m_capacity(static_cast<int>(0x80000000u)) {}
};

class hkReferencedObject {
public:
    unsigned int m_flags;
    hkReferencedObject() : m_flags(0xffff0001u) {}
    virtual ~hkReferencedObject() {}
};

class hclOperator : public hkReferencedObject {
public:
    hkStringPtr m_name;
    int         m_field18;
    hclOperator() { FUN_1414b0120(&m_name, nullptr); m_field18 = 0x11; }
    virtual void op() {}
};

class hclSimpleMeshBoneDeformOperator : public hclOperator {
public:
    unsigned int m_inputBufferIdx;
    unsigned int m_outputTransformSetIdx;
    hkArray m_triangleBonePairs;
    hkArray m_localBoneTransforms;
    hclSimpleMeshBoneDeformOperator(int initTag);
    virtual void deform() {}
};

// src: PC_PDB_2019 0x141ebc6b0
hclSimpleMeshBoneDeformOperator::hclSimpleMeshBoneDeformOperator(int)
{
    FUN_1414b01e0(&m_name, "Mesh Bone Deform");
}
}   // namespace f4m_141ebc6b0

// @f4 0x141ebc730
namespace f4m_141ebc730 {
class hclSimpleMeshBoneDeformOperator;

unsigned int FUN_141ebc730(const hclSimpleMeshBoneDeformOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141ebc730

// @f4 0x141ebc740
namespace f4m_141ebc740 {
// FUN_141ebc740 - hclSimpleMeshBoneDeformOperator, virtual function slot 4 (RTTI).
// Checks the bone index stored on the deformer against the per-bone limits.

struct TargetBone {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
};

struct BoneSource {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    TargetBone** bones;
};

struct SimpleMeshBoneDeformOperator {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    int32_t boneIndex;
};

uint8_t* FUN_141ebc740(SimpleMeshBoneDeformOperator* self, uint8_t* out, BoneSource* source)
{
    int32_t index = self->boneIndex;
    TargetBone** bones = source->bones;
    TargetBone* bone = bones[index];
    if (bone->unk18 > 0x400u) {
        *out = 0;
        return out;
    }
    *out = (uint8_t)(bone->unk30 <= 0x400u);
    return out;
}
}   // namespace f4m_141ebc740

// @f4 0x141ebc780
namespace f4m_141ebc780 {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned int u20;
};

void FUN_141fb0710(unsigned __int64, unsigned int);
void FUN_141fb0540(unsigned __int64, unsigned int, unsigned int);

void FUN_141ebc780(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141fb0710(auiArg1, apThis->u20);
	FUN_141fb0540(auiArg1, apThis->u20, 0);
}
}   // namespace f4m_141ebc780

// @f4 0x141ebc7c0
namespace f4m_141ebc7c0 {
struct hclTransformSetUsage
{
    enum Component
    {
        unknown000 = 0
    };
};

class hclTransformSetUsageTracker
{
public:
    void flagTransformWritten(unsigned int, unsigned int, hclTransformSetUsage::Component);
};

struct BoneEntry
{
    uint16_t unknown000;
    uint8_t unknown002[0x2];
};

struct hclSimpleMeshBoneDeformOperator
{
    uint8_t unknown000[0x24];
    uint32_t unknown024;
    BoneEntry* entries;
    int32_t count;
};

void FUN_141ebc7c0(const hclSimpleMeshBoneDeformOperator* object, hclTransformSetUsageTracker& tracker)
{
    int64_t count = object->count;
    for (int64_t index = 0; index < count; ++index)
    {
        tracker.flagTransformWritten(object->unknown024, object->entries[index].unknown000 >> 6, (hclTransformSetUsage::Component)0);
    }
}
}   // namespace f4m_141ebc7c0

// @f4 0x141ebcdc0
namespace f4m_141ebcdc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    int m38; // +0x38
    unsigned int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142e858f8[];
extern unsigned char DAT_142e8c528[];
void FUN_1414b0120(void*, int);
void FUN_1414b01e0(void*, const char*);

void* FUN_141ebcdc0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e858f8;
    FUN_1414b0120(&apArg1->m10, 0);
    apArg1->m18 = 1;
    apArg1->m24 = 1;
    (&apArg1->m28)[0] = 2;
    apArg1->m0 = DAT_142e8c528;
    apArg1->m20 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    FUN_1414b01e0(&apArg1->m10, "Simulate");
    return apArg1;
}
}   // namespace f4m_141ebcdc0
