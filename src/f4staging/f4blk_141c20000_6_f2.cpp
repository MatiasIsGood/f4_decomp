// src/f4staging/f4blk_141c20000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x141c26390
namespace f4m_141c26390 {
// src: PC_PDB_2019 (class names)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    float x, y, z;
};
class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

// src: PC_PDB_2019 (class and member names)
class NiQuaternion {
public:
    void ToRotation(NiMatrix3& kRot) const;

    float m_fW, m_fX, m_fY, m_fZ;
};

// NiPoint3::ZERO, NiQuaternion::IDENTITY and the transform's invalid scale (unnamed data)
extern const NiPoint3 DAT_14384a538;
extern const NiQuaternion DAT_145c0a848;
extern const float DAT_142e1ce4c;
// NiTimeController's invalid time (unnamed data)
extern const float DAT_142e1cc08;

// src: PC_PDB_2019 (class and member names)
class NiQuatTransform {
public:
    NiQuatTransform() : m_kTranslate(DAT_14384a538), m_kRotate(DAT_145c0a848), m_fScale(DAT_142e1ce4c) {}

    bool IsTranslateValid() const { return m_kTranslate.x != -FLT_MAX; }
    bool IsRotateValid() const { return m_kRotate.m_fX != -FLT_MAX; }
    bool IsScaleValid() const { return m_fScale != -FLT_MAX; }

    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

// src: PC_PDB_2019 (class and member names)
class NiAVObject {
public:
    void SetTranslate(const NiPoint3& kTranslate) { m_kLocal_Translate = kTranslate; }
    void SetScale(float fScale) { m_kLocal_fScale = fScale; }

    uint8_t unk00[0x30];
    NiMatrix3 m_kLocal_Rotate;
    NiPoint3 m_kLocal_Translate;
    float m_kLocal_fScale;
};

// src: PC_PDB_2019 (class and member names)
class NiUpdateData {
public:
    float fTime;
    void* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObjectNET;

// src: PC_PDB_2019 (class name).  Reasoned: the transform Update is virtual slot 40, AlwaysUpdate slot 57.
class NiInterpolator {
public:
    virtual ~NiInterpolator();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);   // slot 40
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual bool AlwaysUpdate() const;   // slot 57
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class and member names)
class NiTimeController {
public:
    virtual ~NiTimeController();

    bool GetManagerControlled() const { return (m_uFlags >> 5) & 1; }
    bool DontDoUpdate(float fTime);

    uint8_t unk08[0x10 - 0x08];
    uint16_t m_uFlags;
    uint8_t unk12[0x30 - 0x12];
    float m_fScaledTime;
    uint8_t unk34[0x38 - 0x34];
    NiObjectNET* m_pkTarget;
};

// src: PC_PDB_2019 (class name)
class NiSingleInterpController : public NiTimeController {
public:
    uint8_t unk40[0x48 - 0x40];
    NiPointer<NiInterpolator> m_spInterpolator;
};

// src: PC_PDB_2019 (class and member names)
class NiTransformController : public NiSingleInterpController {
public:
    virtual void Update(NiUpdateData& kUpdateData);
};

// src: PC_PDB_2019 0x141c26390
void NiTransformController::Update(NiUpdateData& kUpdateData)
{
    if (GetManagerControlled()) {
        m_fScaledTime = DAT_142e1cc08;
    } else if (DontDoUpdate(kUpdateData.fTime) && (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate())) {
        return;
    }

    if (m_spInterpolator && m_pkTarget) {
        NiQuatTransform kTransform;
        if (m_spInterpolator->Update(m_fScaledTime, m_pkTarget, kTransform)) {
            kUpdateData.Flags |= 0x100000;
            NiAVObject* pkTarget = reinterpret_cast<NiAVObject*>(m_pkTarget);
            if (kTransform.IsTranslateValid()) {
                pkTarget->SetTranslate(kTransform.m_kTranslate);
            }
            if (kTransform.IsRotateValid()) {
                kTransform.m_kRotate.ToRotation(pkTarget->m_kLocal_Rotate);
            }
            if (kTransform.IsScaleValid()) {
                pkTarget->SetScale(fabsf(kTransform.m_fScale));
            }
        }
    }
}
}   // namespace f4m_141c26390

// @f4 0x141c26cf0
namespace f4m_141c26cf0 {
extern float DAT_142c4b1f4;
extern void FUN_141c2f480(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141c2f560(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141c2f640(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141c26cf0(int64_t argument1,float *argument2)
{
  float value1;
  float value2;

  value1 = DAT_142c4b1f4;
  if (DAT_142c4b1f4 != argument2[4]) {
    *(float *)(argument1 + 0x24) = argument2[3];
    *(float *)(argument1 + 0x28) = argument2[4];
    *(float *)(argument1 + 0x2c) = argument2[5];
    *(float *)(argument1 + 0x30) = argument2[6];
    if (*(int64_t *)(argument1 + 0x38) != 0) {
      FUN_141c2f480((uint64_t)(*(int64_t *)(argument1 + 0x38)), (uint64_t)(0), (uint64_t)(0), (uint64_t)(0));
    }
  }
  if (argument2[7] != value1) {
    *(float *)(argument1 + 0x34) = argument2[7];
    if (*(int64_t *)(argument1 + 0x38) != 0) {
      FUN_141c2f640((uint64_t)(*(int64_t *)(argument1 + 0x38)), (uint64_t)(0), (uint64_t)(0), (uint64_t)(0));
    }
  }
  if (*argument2 != value1) {
    value1 = argument2[1];
    value2 = argument2[2];
    *(float *)(argument1 + 0x18) = *argument2;
    *(float *)(argument1 + 0x1c) = value1;
    *(float *)(argument1 + 0x20) = value2;
    if (*(int64_t *)(argument1 + 0x38) != 0) {
      FUN_141c2f560((uint64_t)(*(int64_t *)(argument1 + 0x38)), (uint64_t)(0), (uint64_t)(0), (uint64_t)(0));
    }
  }
  return;
}
}   // namespace f4m_141c26cf0
