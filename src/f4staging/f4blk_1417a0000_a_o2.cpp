// src/f4staging/f4blk_1417a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417aad20
namespace f4m_1417aad20 {
struct AllocatorVtable_1417aad20 {
    void* slot0;
    void* slot1;
    void* slot2;
    void* (*unk18)(void* self, uint32_t* size);
};

struct Object_1417aad20 {
    AllocatorVtable_1417aad20* vtable;
};

extern Object_1417aad20 DAT_14382a4d0;

void FUN_1417aad20(void* unused, int count, void** out)
{
    uint32_t size = (uint32_t)count * 0x8e0;
    void* block = DAT_14382a4d0.vtable->unk18(&DAT_14382a4d0, &size);

    for (int i = 0; i < count; ++i) {
        out[i] = block;
        block = (uint8_t*)block + 0x8e0;
    }
}
}   // namespace f4m_1417aad20

// @f4 0x1417aad90
namespace f4m_1417aad90 {
struct Object_1417aad20;

struct AllocatorVtable_1417aad90 {
    void* unk00;                                               
    void* unk08;                                               
    void* unk10;                                               
    void* unk18;                                               
    void (*unk20)(void* self, void* context, uint32_t size);    
};

struct Allocator_1417aad90 {
    AllocatorVtable_1417aad90* vtable;                         
};

extern Object_1417aad20 DAT_14382a4d0;

struct Object_1417aad90 {
    void* data;                                                
    uint64_t unk08;                                            
    uint64_t unk10;                                            
    uint64_t unk18;                                            
};

void FUN_1417aad90(void* context, Object_1417aad90* buffer, int count)
{
    (*reinterpret_cast<Allocator_1417aad90*>(&DAT_14382a4d0)).vtable->unk20(reinterpret_cast<Allocator_1417aad90*>(&DAT_14382a4d0), buffer->data, (uint32_t)(count * 0x8e0));

    uint64_t* words = (uint64_t*)buffer;
    for (int i = 0; i < count; ++i)
        words[i] = 0;
}
}   // namespace f4m_1417aad90

// @f4 0x1417aade0
namespace f4m_1417aade0 {
void FUN_1417aade0(uint64_t argument1,int64_t argument2,uint64_t *argument3,int argument4)
{
  int64_t value1;
  uint64_t value2;
  int64_t value3;

  value3 = (int64_t)argument4;
  if (0 < argument4) {
    argument2 = argument2 - (int64_t)argument3;
    do {
      value1 = *(int64_t *)(argument2 + (int64_t)argument3);
      value2 = *argument3;
      argument3 = argument3 + 1;
      *(uint64_t *)(value1 + 0x810) = value2;
      *(uint64_t *)(value1 + 0x800) = 0;
      value3 = value3 + -1;
    } while (value3 != 0);
  }
  return;
}
}   // namespace f4m_1417aade0

// @f4 0x1417aae20
namespace f4m_1417aae20 {
struct hknpCsContactJacInjector
{
    struct __declspec(align(16)) Entry
    {
        hkUint32 m_key;
        hkUint32 m_jacobianState[3];
    };

    void removeFrontEntries(int count)
    {
        const int size = m_numEntries;
        Entry* source = m_entries;
        int i = 0;
        for (; i < count; ++i, ++source)
            source->m_key = 0;

        Entry* destination = m_entries;
        for (; i < size; ++i, ++destination, ++source)
            *destination = *source;
        m_numEntries = size - count;
    }

    Entry m_entries[128];
    int m_jacobianWriteIndex;
    int m_numEntries;
};

class hknpMxContactSolver
{
public:
    virtual void flushInjectors(hknpCsContactJacInjector** injectors, int numInjectors);
};

// src: PC_PDB_2019 0x1417aae20
void hknpMxContactSolver::flushInjectors(hknpCsContactJacInjector** injectors, int numInjectors)
{
    for (hkLong i = 0; i < numInjectors; ++i) {
        hknpCsContactJacInjector& injector = *injectors[i];
        if (injector.m_numEntries != 0)
            injector.removeFrontEntries(injector.m_numEntries);
    }
}
}   // namespace f4m_1417aae20

// @f4 0x1417aaed0
namespace f4m_1417aaed0 {
class hknpBody;

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
};

struct hknpMxContactSolverSetup
{
    // Field names below are guesses; offsets come from the out-of-line copy of _init.
    struct BuildConfig
    {
        hkRotationf rotationA;
        hkRotationf rotationB;
        hkUint32 uiUnknown60;   // meaning unknown
        hkUint32 uiUnknown64;   // meaning unknown
        hkUint32 uiUnknown68;   // meaning unknown
        hkVector4f vectorUnknown70;   // meaning unknown
        hkVector4f vectorUnknown80;   // meaning unknown
        hkVector4f vectorUnknown90;   // meaning unknown

        __forceinline void _init(const hknpMotion* motionA, const hknpMotion* motionB)
        {
            uiUnknown60 = 0;
            hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionA->m_orientation, rotationA);
            hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionB->m_orientation, rotationB);
            uiUnknown64 = 1;
            uiUnknown68 = 0;
            vectorUnknown70.setZero();
            vectorUnknown90.setZero();
            vectorUnknown80.setZero();
        }
    };
};

struct hknpCsContactJacInjector
{
};

// Injector used by the Mx solver (name guessed; 0x8e0 bytes per createInjectors).
struct hknpMxContactJacInjector : public hknpCsContactJacInjector
{
    // A real buffer: flushInjectors walks these 16-byte entries up to the count at 0x804.
    hkVector4f entries[128];
    hkUint32 uiUnknown800;   // meaning unknown
    hkInt32 iEntryCount;     // name guessed
    hkUint64 uiUnknown808;   // meaning unknown
    hkUint64 uiUnknown810;   // meaning unknown
    hkUint64 uiUnknown818;   // meaning unknown
    hkUint32 uiUnknown820;   // meaning unknown
    hkUint32 uiUnknown824;   // meaning unknown
    hkUint32 uiUnknown828;   // meaning unknown
    hkUint32 uiUnknown82C;   // meaning unknown
    hkUint64 uiUnknown830;   // meaning unknown
    hkUint64 uiUnknown838;   // meaning unknown
    hknpMxContactSolverSetup::BuildConfig config;
};

class hknpContactConstraintSolver
{
};

class hknpMxContactSolver : public hknpContactConstraintSolver
{
public:
    virtual void initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA, const hknpBody* bodyA,
                              const hknpMotion* motionB, const hknpBody* bodyB);
};

// src: PC_PDB_2019 0x1417aaed0
void hknpMxContactSolver::initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA,
                                       const hknpBody* bodyA, const hknpMotion* motionB, const hknpBody* bodyB)
{
    hknpMxContactJacInjector* mxInjector = static_cast<hknpMxContactJacInjector*>(injector);
    mxInjector->config._init(motionA, motionB);
    mxInjector->uiUnknown820 = 0;
}
}   // namespace f4m_1417aaed0
