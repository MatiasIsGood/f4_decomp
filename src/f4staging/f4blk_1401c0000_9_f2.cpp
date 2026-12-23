// src/f4staging/f4blk_1401c0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>

// @f4 0x1401c9860
namespace f4m_1401c9860 {
class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& kRot) const;

    float m_fW, m_fX, m_fY, m_fZ;
};

extern NiPoint3 DAT_14384a538;      // NiQuatTransform invalid translate
extern NiQuaternion DAT_145c0a848;  // NiQuatTransform invalid rotate
extern const float DAT_142e1ce4c;   // NiQuatTransform invalid scale

class NiQuatTransform
{
public:
    NiQuatTransform() : m_kTranslate(DAT_14384a538), m_kRotate(DAT_145c0a848), m_fScale(DAT_142e1ce4c) {}

    bool IsTranslateValid() const { return m_kTranslate.x != -FLT_MAX; }
    bool IsRotateValid() const { return m_kRotate.m_fX != -FLT_MAX; }
    bool IsScaleValid() const { return m_fScale != -FLT_MAX; }

    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // +0x00
    NiPoint3 m_Translate;   // +0x30
    float m_fScale;         // +0x3c
};

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
};

class NiAVObject : public NiObjectNET
{
public:
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiTransform m_kLocal;   // +0x30
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t m_uFlags;      // +0x108
};

class NiBlendTransformInterpolator
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class NiMultiTargetTransformController
{
public:
    virtual ~NiMultiTargetTransformController();

    uint64_t unk8;
    uint16_t m_uFlags;                                  // +0x10
    uint8_t unk12;
    uint8_t unk13;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    NiBlendTransformInterpolator* m_pkBlendInterps;     // +0x48
    NiAVObject** m_ppkTargets;                          // +0x50
    uint16_t m_usNumInterps;                            // +0x58
};

class BSTransCon : public NiMultiTargetTransformController
{
public:
    void UpdateTarget(unsigned short asIndex, float afTime);
};

// src: PC_PDB_2019 0x1401c9860
void BSTransCon::UpdateTarget(unsigned short asIndex, float afTime)
{
    NiQuatTransform kTransform;
    NiAVObject* pkTarget = m_ppkTargets[asIndex];
    if (pkTarget && ((uint8_t)(pkTarget->m_uFlags >> 1) & 1))
    {
        if (m_pkBlendInterps[asIndex].Update(afTime, pkTarget, kTransform))
        {
            if (kTransform.IsTranslateValid())
                pkTarget->m_kLocal.m_Translate = kTransform.m_kTranslate;
            if (kTransform.IsRotateValid())
                kTransform.m_kRotate.ToRotation(pkTarget->m_kLocal.m_Rotate);
            if (kTransform.IsScaleValid())
                pkTarget->m_kLocal.m_fScale = fabs(kTransform.m_fScale);
            else if ((uint8_t)(m_uFlags >> 6) & 1)
                pkTarget->m_kLocal.m_fScale = (float)fabs(1.0);
        }
    }
}
}   // namespace f4m_1401c9860

// @f4 0x1401c99d0
namespace f4m_1401c99d0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
struct NiMatrix3;
struct NiQuaternion {
  void FUN_1401a27b0(NiMatrix3 &result) const;
  float w, x, y, z;
  NiQuaternion(const NiQuaternion &q) : w(q.w), x(q.x), y(q.y), z(q.z) {}
};
struct NiMatrix3 {
  __declspec(align(16)) float rows[3][4];
};
extern const NiPoint3 DAT_14384a538;
extern const NiQuaternion DAT_145c0a848;
extern const float DAT_142e1ce4c;
struct NiAVObject {
  char sceneGraphData[0x30];
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  char worldState[0x98];
  unsigned __int64 flags;
  bool selective() const { return (flags & 2) != 0; }
};
struct NiQuatTransform {
  NiPoint3 translate;
  NiQuaternion rotate;
  float scale;
  NiQuatTransform()
      : translate(DAT_14384a538), rotate(DAT_145c0a848), scale(DAT_142e1ce4c) {}
  void apply(NiAVObject &target) const {
    if (translate.x != -FLT_MAX)
      target.translate = translate;
    if (rotate.x != -FLT_MAX)
      rotate.FUN_1401a27b0(target.rotate);
    if (scale != -FLT_MAX)
      target.scale = fabsf(scale);
  }
};
struct NiBlendTransformInterpolator;
struct BlendMethods {
  void *interpolationMethods[40];
  bool (*update)(NiBlendTransformInterpolator *, float, NiAVObject *,
                 NiQuatTransform *);
};
struct NiBlendTransformInterpolator {
  BlendMethods *methods;
  char blendState[0x40];
};
struct MultiTargetController {
  char objectState[0x10];
  unsigned short flags;
  bool active() const { return (flags & 8) != 0; }
  char controllerState[0x36];
  NiBlendTransformInterpolator *interpolators;
  NiAVObject **targets;
  unsigned short count;
};
void FUN_1401c99d0(MultiTargetController *controller, float time,
                   bool normalPass) {
  if (!controller->active() || !controller->count)
    return;
  NiQuatTransform value;
  int last = controller->count - 1;
  int i = 0;
  for (; i < last; ++i) {
    NiAVObject *target = controller->targets[i];
    if (!target)
      continue;
    if (!normalPass) {
      if (!target->selective())
        continue;
    } else if (target->selective())
      continue;
    if (controller->interpolators[i].methods->update(
            &controller->interpolators[i], time, target, &value))
      value.apply(*target);
  }
  NiAVObject *target = controller->targets[i];
  if (target && (normalPass || target->selective())) {
    if (controller->interpolators[i].methods->update(
            &controller->interpolators[i], time, target, &value))
      value.apply(*target);
  }
}
}   // namespace f4m_1401c99d0
