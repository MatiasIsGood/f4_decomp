// src/f4staging/f4blk_1415d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1415d61a0
namespace f4m_1415d61a0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

struct TreeNode64 { char data[64]; };

struct hkArrayNodes
{
    hkArrayNodes() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    void clearAndDeallocate()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(TreeNode64));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    TreeNode64* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct DynamicTree
{
    DynamicTree();

    hkArrayNodes m_nodes;       // 0x00
    void* m_firstFree;          // 0x10
    void* m_numLeaves;          // 0x18
    void* m_root;               // 0x20
};

// src: PC_PDB_2019 0x1415d61a0
DynamicTree::DynamicTree()
{
    m_firstFree = 0;
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_numLeaves = 0;
}
}   // namespace f4m_1415d61a0

// @f4 0x1415d67d0
namespace f4m_1415d67d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

struct Object3
{
    uint8_t pad0[0x60];
    Object4* m60; // +0x60
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142dbdf90[];
void FUN_14186f530(void*, Object2*);

void* FUN_1415d67d0(Object* apArg1, Object3* apArg2)
{
    apArg1->m0 = DAT_142dbdf90;
    Object2* sub = (Object2*)&apArg1->m10;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->mc = 0x80000000;
    apArg1->m8 = apArg2;
    FUN_14186f530(&apArg2->m60->m10, sub);
    return apArg1;
}
}   // namespace f4m_1415d67d0

// @f4 0x1415d6c30
namespace f4m_1415d6c30 {
// src: PC_PDB_2019 0x1415d6c30
extern const unsigned char DAT_142dbdf48[];
extern "C" void FUN_1415df270(void* self);

struct hkBaseObject {
    virtual void vf();
    hkBaseObject();
};

struct hkArray {
    void* m_data;
    int m_size;
    int m_capacity;
    hkArray();
};

struct hkcdSimdTree : hkBaseObject {
    hkArray m_nodes;
    hkcdSimdTree();
};

inline hkBaseObject::hkBaseObject() { *(const unsigned char**)(this) = DAT_142dbdf48; }
inline hkArray::hkArray() { m_capacity = 0x80000000; m_data = 0; m_size = 0; }

hkcdSimdTree::hkcdSimdTree() { FUN_1415df270(this); }
}   // namespace f4m_1415d6c30

// @f4 0x1415d6ee0
namespace f4m_1415d6ee0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    int m18;
    int m1c;
    void* m20;
    int m28;
    int m2c;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142dbdf08[];
extern unsigned char DAT_14382a4d0[];

void FUN_1415d6ee0(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m20, (value & 0x3fffffff) * 4);
    }
    apArg1->m20 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    int value2 = apArg1->m1c;
    apArg1->m18 = 0;
    if (value2 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m10, (value2 & 0x3fffffff) * 4);
    }
    apArg1->m10 = 0;
    (&apArg1->m1c)[0] = 0x80000000;
    apArg1->m0 = DAT_142dbdf08;
}
}   // namespace f4m_1415d6ee0

// @f4 0x1415d6f80
namespace f4m_1415d6f80 {
// src: placeholder name for hkLocalArray destructor FUN_1415d6f80 (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int DAT_145b02960;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4d0;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_1415d6f80 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_1415d6f80();
};
hkLocalArrayStub_1415d6f80::~hkLocalArrayStub_1415d6f80()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (3 << 5) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(DAT_145b02960))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (3 << 5));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1415d6f80
