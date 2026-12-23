// src/f4staging/f4blk_1418a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418a5050
namespace f4m_1418a5050 {
extern uint32_t DAT_145b02960;

struct TlsSlot_1418a5050
{
    void* unk00[0xb];
    void* unk58;
};

struct Object_1418a5050
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* pointer, uint32_t size);
};

void FUN_1418a5050(void* pointer)
{
    if (pointer == 0)
        return;

    TlsSlot_1418a5050* tls = (TlsSlot_1418a5050*)TlsGetValue(DAT_145b02960);
    Object_1418a5050* allocator = (Object_1418a5050*)tls->unk58;
    allocator->unk10(pointer, 0xa8);
}
}   // namespace f4m_1418a5050

// @f4 0x1418a5090
namespace f4m_1418a5090 {
// addr: 0x1418a5090
// src: reasoned constructor layout for hkbReferencePoseGenerator

extern void FUN_1418bb520(void* self, int type);
extern void FUN_141872490(void* self);

extern const void* DAT_142dc2218[];
extern const void* DAT_142dcdda8[];

struct GeneratorObject_1418a5090 {
    const void* vtable;
    uint8_t pad08[0x48];
    uint8_t partitionInfo[0x28];
    void* syncInfo;
    uint8_t pad80[8];
    const void* skeleton;
};

GeneratorObject_1418a5090* FUN_1418a5090(GeneratorObject_1418a5090* self)
{
    FUN_1418bb520(self, 7);
    self->vtable = DAT_142dc2218;
    FUN_141872490(self->partitionInfo);
    self->syncInfo = 0;
    self->vtable = DAT_142dcdda8;
    self->skeleton = 0;
    return self;
}
}   // namespace f4m_1418a5090

// @f4 0x1418a50e0
namespace f4m_1418a50e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
};

extern unsigned char DAT_142dc2218[];
extern unsigned char DAT_142dcdda8[];
void FUN_141872490(void*);
void FUN_1418bb520(void*, int);

void* FUN_1418a50e0(Object* apArg1, void* apArg2)
{
    FUN_1418bb520(apArg1, 7);
    apArg1->m0 = DAT_142dc2218;
    FUN_141872490(&apArg1->m50);
    apArg1->m0 = DAT_142dcdda8;
    apArg1->m88 = apArg2;
    apArg1->m78 = 0;
    return apArg1;
}
}   // namespace f4m_1418a50e0

// @f4 0x1418a5140
namespace f4m_1418a5140 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
};

struct Object2
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};

extern unsigned char DAT_142dc2218[];
extern unsigned char DAT_142dcdda8[];
void FUN_141872490(void*);
void FUN_1418bb5a0(void*, void*);

void* FUN_1418a5140(Object* apArg1, Object2* apArg2)
{
    FUN_1418bb5a0(apArg1, apArg2);
    apArg1->m0 = DAT_142dc2218;
    FUN_141872490(&apArg1->m50);
    apArg1->m0 = DAT_142dcdda8;
    apArg1->m78 = 0;
    apArg1->m88 = apArg2->m88;
    return apArg1;
}
}   // namespace f4m_1418a5140

// @f4 0x1418a51a0
namespace f4m_1418a51a0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1418a5140(uint64_t, uint64_t);

void FUN_1418a51a0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x90));
  if (value1 == 0) {
    return;
  }
  FUN_1418a5140((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1418a51a0

// @f4 0x1418a51f0
namespace f4m_1418a51f0 {
struct Chain_1418a51f0 {
    char unk00[0x30];        
    uint32_t unk30;          
    uint32_t unk34;          
    void* unk38;             
};

struct Leaf_1418a51f0 {
    char unk00[0x14];        
    int16_t unk14;           
};

struct Table30_1418a51f0 {
    Leaf_1418a51f0* leaf;    
};

struct BranchNode_1418a51f0 {
    char unk00[0x20];        
    Chain_1418a51f0* chain;  
};

struct Holder_1418a51f0 {
    char unk00[0x30];                 
    Table30_1418a51f0* table;         
    char unk38[0x40];                 
    BranchNode_1418a51f0* branch;     
};

struct FirstArg_1418a51f0 {
    char unk00[0x88];        
    Chain_1418a51f0* chain;  
};

void FUN_1418e0860(const char* data, void* value, uint32_t flags);

void FUN_1418a51f0(FirstArg_1418a51f0* first, Holder_1418a51f0** second)
{
    Chain_1418a51f0* chain = first->chain;
    if (!chain)
        chain = (*second)->branch->chain;

    Holder_1418a51f0* holder = *second;
    uint32_t flags = chain->unk30;
    void* value = chain->unk38;
    Table30_1418a51f0* table = holder->table;
    Leaf_1418a51f0* leaf = table->leaf;
    const char* data = (const char*)leaf + (int64_t)leaf->unk14;

    return FUN_1418e0860(data, value, flags);
}
}   // namespace f4m_1418a51f0

// @f4 0x1418a5280
namespace f4m_1418a5280 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418a5280(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418a5280

// @f4 0x1418a52b0
namespace f4m_1418a52b0 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* p, int numBytes);  // 10
};

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long DAT_145b02960;

class hkReferencedObject
{
public:
	virtual void Unk00();
	uint16_t m_referenceCount;   // 08
	uint16_t m_memSizeAndFlags;  // 0A
};

class hkbReferencePoseGenerator : public hkReferencedObject
{
public:
	static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x1418a52b0
void hkbReferencePoseGenerator::operator delete(void* p, size_t nbytes)
{
	hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
	const int numBytes = (b->m_memSizeAndFlags == 0xFFFF) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags;
	hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
	router->heap->blockFree(p, numBytes);
}
}   // namespace f4m_1418a52b0

// @f4 0x1418a5300
namespace f4m_1418a5300 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1418a4df0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418a5300(hkObj* self, uint32_t flags) {
    FUN_1418a4df0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418a5300

// @f4 0x1418a53b0
namespace f4m_1418a53b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    __m128 m10; // +0x10
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
    unsigned short m24; // +0x24
};

struct Object2
{
    __m128 m0; // +0x0
};



Object* FUN_1418a53b0(Object* apArg1, unsigned short apArg2, unsigned short apArg3, unsigned short apArg4, Object2* apArg5)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    (&apArg1->m20)[0] = apArg2;
    (&apArg1->m8)[0] = 0;
    apArg1->m22 = apArg3;
    (&apArg1->m24)[0] = apArg4;
    (&apArg1->m10)[0] = (&apArg5->m0)[0];
    return apArg1;
}
}   // namespace f4m_1418a53b0

// @f4 0x1418a5980
namespace f4m_1418a5980 {
class hkaPoseMatchingUtility {
    char pad_00[0x10];
    hkVector4f m_upAxis;
    hkInt16 m_rootBone;

    void computeOrientation(const hkQsTransformf* pose, hkQuaternionf& qOut) const;
public:
    void computeAlignment(const hkQsTransformf* poseA, const hkQsTransformf* poseB, hkQsTransformf& alignAxisOut, hkQsTransformf& alignFullOut) const;
};

void hkaPoseMatchingUtility::computeAlignment(const hkQsTransformf* poseA, const hkQsTransformf* poseB, hkQsTransformf& alignAxisOut, hkQsTransformf& alignFullOut) const {
    hkQuaternionf qA;
    hkQuaternionf qB;
    computeOrientation(poseA, qA);
    computeOrientation(poseB, qB);
    alignFullOut.setIdentity();
    const hkQsTransformf& rootB = poseB[m_rootBone];
    const hkQsTransformf& rootA = poseA[m_rootBone];
    alignFullOut.m_translation = rootB.m_translation;
    alignFullOut.m_rotation.setMulInverse(qB, qA);
    hkVector4f rotatedA;
    rotatedA._setRotatedDir(alignFullOut.m_rotation, rootA.m_translation);
    alignFullOut.m_translation.sub(rotatedA);
    alignAxisOut.setIdentity();
    alignAxisOut = alignFullOut;
    hkQuaternionf rest;
    hkSimdFloat32 angle;
    alignAxisOut.m_rotation.decomposeRestAxis(m_upAxis, rest, angle);
    alignAxisOut.m_rotation.setAxisAngle(m_upAxis, angle);
}
}   // namespace f4m_1418a5980

// @f4 0x1418a5b60
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418a5b60 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkaPoseMatchingUtility {
    struct CandidatePoseInfo;
    hkArray<CandidatePoseInfo> m_candidatePoses;
    hkVector4f m_rotationAxis;
    short m_rootBoneIdx, m_otherBoneIdx, m_anotherBoneIdx;
    void computeOrientation(const hkQsTransformf* poseModelSpace, hkQuaternionf& frameOut) const;
};

// src: PC_PDB_2019 0x1418a5b60
void hkaPoseMatchingUtility::computeOrientation(const hkQsTransformf* poseModelSpace, hkQuaternionf& frameOut) const
{
    const hkVector4f& root = poseModelSpace[m_rootBoneIdx].m_translation;
    hkVector4f axis, side, normal;
    axis.setSub(poseModelSpace[m_otherBoneIdx].m_translation, root);
    side = poseModelSpace[m_anotherBoneIdx].m_translation;
    axis.normalize<3>();
    side.sub(root);
    side.normalize<3>();
    normal.setCross(side, axis);
    normal.normalize<3>();
    side.setCross(normal, axis);
    side.normalize<3>();
    hkRotationf r;
    r.setColumn<0>(side);
    normal.setCross(axis, side);
    r.setColumn<1>(normal);
    r.setColumn<2>(axis);
    frameOut.set(r);
}
}   // namespace f4m_1418a5b60
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
