// src/f4staging/f4blk_140db0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>

// @f4 0x140db7010
#pragma push_macro("VF")
namespace f4m_140db7010 {
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x48 - 8];
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
#define VF(n) virtual void Unk##n();
  VF(1) VF(2) VF(3) VF(4) VF(5) VF(6) VF(7) VF(8) VF(9) VF(10) VF(11) VF(12) VF(13) VF(14) VF(15)
#undef VF
  virtual bool GetGraphVariableImpl(unsigned int auiGraphVarID, float &arOut) const;
};

class TESObjectREFR;
struct ReferenceVTable {
  void *methods0[0x470 / 8];
  bool (*Is3rdPersonVisible)(const TESObjectREFR *);
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder {
public:
  char refData[0x110 - 0x50];
};

class Actor : public TESObjectREFR {
public:
  float GetLooking() const;
  NiPoint3 &GetActorRotation(NiPoint3 &arRotation) const;
  float GetAimLooking() const;
};

class CombatUtilities {
public:
  static NiPoint3 &CalculateHeadingVector(float afAimHeadingAngle, float afAimLookingAngle,
                                          const NiPoint3 &arActorRotation, NiPoint3 &arHeadingVector);
};

extern Actor *DAT_1459d6fd0;
extern ReferenceVTable **DAT_145aa4388;

extern const float DAT_1437925dc;

static inline float NiASin(float fValue) {
  if (fValue > -1.0f) {
    if (fValue < 1.0f)
      return asinf(fValue);
    return DAT_1437925dc;
  }
  return -DAT_1437925dc;
}

// src: PC_PDB_2019 0x140db7010
float Actor::GetAimLooking() const {
  float fresult = 0.0f;
  if (this == DAT_1459d6fd0 && !(*DAT_145aa4388)->Is3rdPersonVisible((const TESObjectREFR *)DAT_145aa4388))
    return GetLooking();
  NiPoint3 actorRotation;
  GetActorRotation(actorRotation);
  if (actorRotation.x == 0.0f && actorRotation.y == 0.0f) {
    GetGraphVariableImpl(0x17, fresult);
    return actorRotation.x - fresult;
  }
  float faimHeading = 0.0f;
  float faimLooking = 0.0f;
  if (this == DAT_1459d6fd0 && !(*DAT_145aa4388)->Is3rdPersonVisible((const TESObjectREFR *)DAT_145aa4388)) {
    faimHeading = 0.0f;
    faimLooking = GetLooking();
  } else {
    if (!GetGraphVariableImpl(0x16, faimHeading) || !GetGraphVariableImpl(0x17, faimLooking))
      return actorRotation.x;
    faimHeading = -faimHeading;
    faimLooking = -faimLooking;
  }
  NiPoint3 aimVector;
  CombatUtilities::CalculateHeadingVector(faimHeading, faimLooking, actorRotation, aimVector);
  return -NiASin(aimVector.z);
}
}   // namespace f4m_140db7010
#pragma pop_macro("VF")

// @f4 0x140db7380
namespace f4m_140db7380 {
// src: PC_PDB_2019 0x140db7380

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    float GetZAngleFromVector() const;

    float x;
    float y;
    float z;
};

// What the movement interface's slot 1 returns: a kind code and a world point.
struct MovementTarget {
    int iKind;       // 0x00
    NiPoint3 Point;  // 0x04
};

// The interface found below (type not identified).
class UnknownMovementInterface {
public:
    virtual ~UnknownMovementInterface();
    virtual const MovementTarget* VirtualSlot01() const;
};

// Interface ID object (runtime-initialized, bss).
extern void* DAT_146594890;

// MovementControllerAI slot 3 looks up an interface by the ID object passed in (compares its first qword
// against the controller's interface table under a read lock).
class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual UnknownMovementInterface* VirtualSlot03(void* const* apInterfaceID);
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class Actor {
public:
    virtual ~Actor();

    float GetAimHeading() const;
    float GetDesiredAimHeading() const;

    void* pUnknown008[25];                                // 0x008 .. 0x0CF
    NiPoint3 Location;                                    // 0x0D0 (TESObjectREFR data)
    void* pUnknown0E0[71];                                // 0x0E0 .. 0x317
    BSTSmartPointer<MovementControllerNPC> spMovementController;  // 0x318
};

float Actor::GetDesiredAimHeading() const {
    float fHeading = FLT_MAX;
    if (spMovementController) {
        UnknownMovementInterface* pInterface = spMovementController->VirtualSlot03(&DAT_146594890);
        if (pInterface) {
            const MovementTarget* pTarget = pInterface->VirtualSlot01();
            if (pTarget->iKind == 2 || pTarget->iKind == 3) {
                NiPoint3 vec = pTarget->Point - Location;
                if (vec.x == 0.0f && vec.y == 0.0f) {
                    fHeading = GetAimHeading();
                } else {
                    fHeading = vec.GetZAngleFromVector();
                }
            }
        }
    }
    if (fHeading < FLT_MAX) {
        return fHeading;
    }
    return GetAimHeading();
}
}   // namespace f4m_140db7380

// @f4 0x140db7440
namespace f4m_140db7440 {
class BSFixedString;

extern "C" BSFixedString DAT_146594890;
extern "C" const float DAT_1437925dc;

struct MovementTarget
{
    unsigned int eType;
    NiPoint3 kPos;
};

// Interface and slot names below are reasoned guesses.
class MovementTargetSource
{
public:
    virtual void UnknownVirtual0();
    virtual MovementTarget* GetTarget();
};

class MovementControllerNPC
{
public:
    virtual void UnknownVirtual0();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual MovementTargetSource* GetInterface(const BSFixedString& kName);
};

class Actor
{
public:
    uint64_t uiUnknown00;           // meaning unknown
    uint64_t uiUnknown08;           // meaning unknown
    uint64_t uiUnknown10;           // meaning unknown
    uint64_t uiUnknown18;           // meaning unknown
    uint64_t uiUnknown20;           // meaning unknown
    uint64_t uiUnknown28;           // meaning unknown
    uint64_t uiUnknown30;           // meaning unknown
    uint64_t uiUnknown38;           // meaning unknown
    uint64_t uiUnknown40;           // meaning unknown
    uint64_t uiUnknown48;           // meaning unknown
    uint64_t uiUnknown50;           // meaning unknown
    uint64_t uiUnknown58;           // meaning unknown
    uint64_t uiUnknown60;           // meaning unknown
    uint64_t uiUnknown68;           // meaning unknown
    uint64_t uiUnknown70;           // meaning unknown
    uint64_t uiUnknown78;           // meaning unknown
    uint64_t uiUnknown80;           // meaning unknown
    uint64_t uiUnknown88;           // meaning unknown
    uint64_t uiUnknown90;           // meaning unknown
    uint64_t uiUnknown98;           // meaning unknown
    uint64_t uiUnknownA0;           // meaning unknown
    uint64_t uiUnknownA8;           // meaning unknown
    uint64_t uiUnknownB0;           // meaning unknown
    void* pParentCell;
    NiPoint3 kAngle;
    float fUnknownCC;                 // meaning unknown
    NiPoint3 kLocation;
    float fUnknownDC;                 // meaning unknown
    uint64_t uiUnknownE0;           // meaning unknown
    uint64_t uiUnknownE8;           // meaning unknown
    uint64_t uiUnknownF0;           // meaning unknown
    uint64_t uiUnknownF8;           // meaning unknown
    uint64_t uiUnknown100;           // meaning unknown
    uint64_t uiUnknown108;           // meaning unknown
    uint64_t uiUnknown110;           // meaning unknown
    uint64_t uiUnknown118;           // meaning unknown
    uint64_t uiUnknown120;           // meaning unknown
    uint64_t uiUnknown128;           // meaning unknown
    uint64_t uiUnknown130;           // meaning unknown
    uint64_t uiUnknown138;           // meaning unknown
    uint64_t uiUnknown140;           // meaning unknown
    uint64_t uiUnknown148;           // meaning unknown
    uint64_t uiUnknown150;           // meaning unknown
    uint64_t uiUnknown158;           // meaning unknown
    uint64_t uiUnknown160;           // meaning unknown
    uint64_t uiUnknown168;           // meaning unknown
    uint64_t uiUnknown170;           // meaning unknown
    uint64_t uiUnknown178;           // meaning unknown
    uint64_t uiUnknown180;           // meaning unknown
    uint64_t uiUnknown188;           // meaning unknown
    uint64_t uiUnknown190;           // meaning unknown
    uint64_t uiUnknown198;           // meaning unknown
    uint64_t uiUnknown1A0;           // meaning unknown
    uint64_t uiUnknown1A8;           // meaning unknown
    uint64_t uiUnknown1B0;           // meaning unknown
    uint64_t uiUnknown1B8;           // meaning unknown
    uint64_t uiUnknown1C0;           // meaning unknown
    uint64_t uiUnknown1C8;           // meaning unknown
    uint64_t uiUnknown1D0;           // meaning unknown
    uint64_t uiUnknown1D8;           // meaning unknown
    uint64_t uiUnknown1E0;           // meaning unknown
    uint64_t uiUnknown1E8;           // meaning unknown
    uint64_t uiUnknown1F0;           // meaning unknown
    uint64_t uiUnknown1F8;           // meaning unknown
    uint64_t uiUnknown200;           // meaning unknown
    uint64_t uiUnknown208;           // meaning unknown
    uint64_t uiUnknown210;           // meaning unknown
    uint64_t uiUnknown218;           // meaning unknown
    uint64_t uiUnknown220;           // meaning unknown
    uint64_t uiUnknown228;           // meaning unknown
    uint64_t uiUnknown230;           // meaning unknown
    uint64_t uiUnknown238;           // meaning unknown
    uint64_t uiUnknown240;           // meaning unknown
    uint64_t uiUnknown248;           // meaning unknown
    uint64_t uiUnknown250;           // meaning unknown
    uint64_t uiUnknown258;           // meaning unknown
    uint64_t uiUnknown260;           // meaning unknown
    uint64_t uiUnknown268;           // meaning unknown
    uint64_t uiUnknown270;           // meaning unknown
    uint64_t uiUnknown278;           // meaning unknown
    uint64_t uiUnknown280;           // meaning unknown
    uint64_t uiUnknown288;           // meaning unknown
    uint64_t uiUnknown290;           // meaning unknown
    uint64_t uiUnknown298;           // meaning unknown
    uint64_t uiUnknown2A0;           // meaning unknown
    uint64_t uiUnknown2A8;           // meaning unknown
    uint64_t uiUnknown2B0;           // meaning unknown
    uint64_t uiUnknown2B8;           // meaning unknown
    uint64_t uiUnknown2C0;           // meaning unknown
    uint64_t uiUnknown2C8;           // meaning unknown
    uint64_t uiUnknown2D0;           // meaning unknown
    uint64_t uiUnknown2D8;           // meaning unknown
    uint64_t uiUnknown2E0;           // meaning unknown
    uint64_t uiUnknown2E8;           // meaning unknown
    uint64_t uiUnknown2F0;           // meaning unknown
    uint64_t uiUnknown2F8;           // meaning unknown
    uint64_t uiUnknown300;           // meaning unknown
    uint64_t uiUnknown308;           // meaning unknown
    uint64_t uiUnknown310;           // meaning unknown
    MovementControllerNPC* spMovementController;

    float GetAimLooking() const;
    float GetDesiredAimLooking() const;
};

// Gamebryo NiMath inline; the target inlines it.
inline float NiASin(float fValue)
{
    if (fValue > -1.0f) {
        if (fValue < 1.0f)
            return float(asin(fValue));
        return DAT_1437925dc;
    }
    return -DAT_1437925dc;
}

// src: PC_PDB_2019 0x140db7440
float Actor::GetDesiredAimLooking() const
{
    if (spMovementController) {
        MovementTargetSource* pSource = spMovementController->GetInterface(DAT_146594890);
        if (pSource) {
            MovementTarget* pTarget = pSource->GetTarget();
            if (pTarget->eType - 2 <= 1) {
                float fX = pTarget->kPos.x - kLocation.x;
                float fY = pTarget->kPos.y - kLocation.y;
                float fZ = pTarget->kPos.z - kLocation.z;
                float fLength = sqrtf(fX * fX + fY * fY + fZ * fZ);
                float fPitch = -NiASin(fZ / fLength);
                if (fPitch < FLT_MAX)
                    return fPitch;
            }
        }
    }
    return GetAimLooking();
}
}   // namespace f4m_140db7440
