// src/f4staging/f4blk_141f90000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9f2b0
namespace f4m_141f9f2b0 {
struct Record_141f9f2b0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    float value;
};
float FUN_141f9f2b0(const Record_141f9f2b0* record)
{
    return record->value;
}
}   // namespace f4m_141f9f2b0

// @f4 0x141f9f7b0
namespace f4m_141f9f7b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142ea9ea8[];

Object* FUN_141f9f7b0(Object* apArg1)
{
    apArg1->m10 = 2;
    apArg1->m0 = DAT_142ea9ea8;
    return apArg1;
}
}   // namespace f4m_141f9f7b0

// @f4 0x141f9f7d0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f9f7d0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkaAnimatedReferenceFrame : public hkReferencedObject {
public:
  virtual void getReferenceFrame(float, hkQsTransformf &) const;
  virtual void getDeltaReferenceFrame(float, float, int, hkQsTransformf &,
                                      float, float) const;
  virtual float getDuration() const;
  char m_frameType;
};
class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame {
public:
  hkVector4f m_up, m_forward;
  float m_duration;
  hkArray<hkVector4f> m_referenceFrameSamples;
};
class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame {
public:
  virtual void getParameters(hkVector4f &) const = 0;
};
class hkaDirectionalReferenceFrame : public hkaParameterizedReferenceFrame {
public:
  virtual void getParameters(hkVector4f &) const;
  hkVector4f m_movementDir;
};

// src: PC_PDB_2019 0x141f9f7d0
void hkaDirectionalReferenceFrame::getParameters(
    hkVector4f &outParamVec) const {
  hkSimdFloat32 duration;
  duration.setFromFloat(getDuration());
  hkSimdFloat32 speed = m_movementDir.length<3>() * duration.reciprocal();
  hkSimdFloat32 dirAngle;
  if (speed.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
    hkVector4f direction;
    direction.load<4, HK_IO_SIMD_ALIGNED>(&m_movementDir(0));
    direction.normalize<3>();
    hkQuaternionf restQuat, rotQuat;
    hkQuaternionfUtil::_computeShortestRotation(m_forward, direction, rotQuat);
    rotQuat.decomposeRestAxis(m_up, restQuat, dirAngle);
  } else
    dirAngle.setZero();
  const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
  outParamVec.set(dirAngle, speed, zero, zero);
}
}   // namespace f4m_141f9f7d0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f9fb60
namespace f4m_141f9fb60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142ea9cb8[];
extern unsigned char DAT_14382a4d0[];

void* FUN_141f9fb60(Object* apArg1)
{
    apArg1->m0 = DAT_142ea9cb8;
    int value = (&apArg1->m54)[0];
    apArg1->m50 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m48, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m48 = 0;
    apArg1->m54 = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f9fb60

// @f4 0x141f9fbd0
namespace f4m_141f9fbd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141f9fbd0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f9fbd0
