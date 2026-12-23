// src/f4staging/f4blk_141eb0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ebbc40
namespace f4m_141ebbc40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0xc];
    void* m28; // +0x28
    int m30; // +0x30
    unsigned int m34; // +0x34
    void* m38; // +0x38
    int m40; // +0x40
    unsigned int m44; // +0x44
};

extern unsigned char DAT_142e858f8[];
extern unsigned char DAT_142e88d48[];
void FUN_1414b0120(void*, int);
void FUN_1414b01e0(void*, const char*);

void* FUN_141ebbc40(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e858f8;
    FUN_1414b0120(&apArg1->m10, 0);
    (&apArg1->m18)[0] = 0x10;
    apArg1->m0 = DAT_142e88d48;
    apArg1->m34 = 0x80000000;
    apArg1->m28 = 0;
    (&apArg1->m30)[0] = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m44 = 0x80000000;
    FUN_1414b01e0(&apArg1->m10, "Mesh Bone Deform");
    return apArg1;
}
}   // namespace f4m_141ebbc40

// @f4 0x141ebbcc0
namespace f4m_141ebbcc0 {
class hclMeshBoneDeformOperator;

unsigned int FUN_141ebbcc0(const hclMeshBoneDeformOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141ebbcc0

// @f4 0x141ebbcd0
namespace f4m_141ebbcd0 {
struct Bool_141ebbcd0 {
    char value;
    Bool_141ebbcd0(bool b) : value(b) {}
};

struct Buffer_141ebbcd0 {
    char unused0[0x18];
    uint32_t vertices;
    char unused1c[0x14];
    uint32_t bones;
};

struct Context_141ebbcd0 {
    char unused0[0x30];
    Buffer_141ebbcd0** buffers;
};

struct hclMeshBoneDeformOperator_141ebbcd0 {
    char unused0[0x20];
    int bufferIndex;
    Bool_141ebbcd0 FUN_141ebbcd0(const Context_141ebbcd0* context) const;
};

// src: RTTI (slot 4 of hclMeshBoneDeformOperator's vtable); the function's name is not known. Answers (as a one-byte
// boolean by value) whether the operator's buffer has at most 0x400 vertices and 0x400 bones.
Bool_141ebbcd0 hclMeshBoneDeformOperator_141ebbcd0::FUN_141ebbcd0(const Context_141ebbcd0* context) const
{
    const Buffer_141ebbcd0* buffer = context->buffers[bufferIndex];
    if (buffer->vertices > 0x400) {
        return Bool_141ebbcd0(false);
    }
    return Bool_141ebbcd0(buffer->bones <= 0x400);
}
}   // namespace f4m_141ebbcd0

// @f4 0x141ebbd10
namespace f4m_141ebbd10 {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned int u20;
};

void FUN_141fb0710(unsigned __int64, unsigned int);
void FUN_141fb0540(unsigned __int64, unsigned int, unsigned int);

void FUN_141ebbd10(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141fb0710(auiArg1, apThis->u20);
	FUN_141fb0540(auiArg1, apThis->u20, 0);
}
}   // namespace f4m_141ebbd10

// @f4 0x141ebbd50
namespace f4m_141ebbd50 {
template <class T, class Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    int getSize() const { return m_size; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

struct hclTransformSetUsage
{
    enum Component { COMPONENT_0 };
};

class hclClothData;

class hclTransformSetUsageTracker
{
public:
    void flagTransformWritten(unsigned int transformSetIndex, unsigned int transformIndex, hclTransformSetUsage::Component component);

    const hclClothData* m_clothData;
    char m_transformSetTransformUsage[0x10];
};

class hclOperator
{
public:
    virtual ~hclOperator();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void getTransformSetUsage(hclTransformSetUsageTracker& tracker) const;

    char pad08[0x18];
};

class hclMeshBoneDeformOperator : public hclOperator
{
public:
    struct TriangleBonePair { char pad[8]; };

    virtual void getTransformSetUsage(hclTransformSetUsageTracker& tracker) const;

    unsigned int m_inputBufferIdx;              // 0x20
    unsigned int m_outputTransformSetIdx;       // 0x24
    hkArray<TriangleBonePair, hkContainerHeapAllocator> m_triangleBonePairs;    // 0x28
    hkArray<unsigned short, hkContainerHeapAllocator> m_triangleBoneStartForBone; // 0x38
};

// src: PC_PDB_2019 0x141ebbd50
void hclMeshBoneDeformOperator::getTransformSetUsage(hclTransformSetUsageTracker& tracker) const
{
    const unsigned int numBones = m_triangleBoneStartForBone.getSize() - 1;
    for (unsigned int i = 0; i < numBones; i++)
    {
        const int numTriangles = m_triangleBoneStartForBone[i + 1] - m_triangleBoneStartForBone[i];
        if (numTriangles > 0)
            tracker.flagTransformWritten(m_outputTransformSetIdx, i, hclTransformSetUsage::COMPONENT_0);
    }
}
}   // namespace f4m_141ebbd50
