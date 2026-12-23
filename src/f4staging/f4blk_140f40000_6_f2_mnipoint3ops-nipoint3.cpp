// src/f4staging/f4blk_140f40000_6_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140f46000
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140f46000 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
class NiPoint2 {
public:
    float x, y;
    NiPoint2() {}
    NiPoint2(float ax, float ay) : x(ax), y(ay) {}
    NiPoint2 operator*(const NiPoint2 &p) const { return NiPoint2(x * p.x, y * p.y); }
};
namespace Movement {
struct MaxSpeeds {
    MaxSpeeds() {
        for (int i = 0; i < 7; ++i)
            for (int j = 0; j < 4; ++j)
                speeds[i][j] = 0.0f;
    }
    float speeds[7][4];
};
}
class IMovementState {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds &) const;
    void GetMaxRotationSpeed(const Movement::MaxSpeeds &, NiPoint3 &) const;
};
class PlayerCharacter {
public:
    char pad[0x128];
    IMovementState movementState;
};
class PlayerControls {
public:
    char pad[0x254];
    NiPoint2 lookInputOffset;
    void ProcessLookInput(NiPoint2 &arInput, NiPoint2 *apLookNormalized);
};
class BSInputDeviceManager;
extern bool FUN_141b2bf40(const BSInputDeviceManager *self);
namespace BSSpring {
template <class T> class SpringState {
public:
    T Position, Velocity;
    float fSpringConstant;
    void Simulate(float afTimeDeltaSec, const T &arTarget);
};
}
struct PlayerControlsData {
    void *unk00;
    NiPoint2 lookInput;
    NiPoint2 lookNormalized;
    char pad18[0x10];
    BSSpring::SpringState<NiPoint3> lookSpring;
};
extern PlayerControls *DAT_1459da218;
extern BSInputDeviceManager *DAT_145a5f668;
extern PlayerCharacter *DAT_145aa4388;
extern NiPoint3 DAT_1438487e0;
extern float DAT_14379a7f8;
extern float DAT_145b5b6d4;

static inline void CopyPoint(NiPoint3 &arTo, const NiPoint3 &arFrom) {
  arTo.x = arFrom.x;
  arTo.y = arFrom.y;
  arTo.z = arFrom.z;
}
namespace PlayerControlsUtils {
// src: PC_PDB_2019 0x140f46000
void ProcessLookControls(PlayerControlsData &arData)
{
    float offsetX = DAT_1459da218->lookInputOffset.x;
    float offsetY = DAT_1459da218->lookInputOffset.y;
    arData.lookInput.x += offsetX;
    arData.lookInput.y += offsetY;
    DAT_1459da218->ProcessLookInput(arData.lookInput, &arData.lookNormalized);
    if (FUN_141b2bf40(DAT_145a5f668)) {
        Movement::MaxSpeeds maxSpeeds;
        DAT_145aa4388->movementState.GetMaxSpeeds(maxSpeeds);
        NiPoint3 rotationSpeeds;
        DAT_145aa4388->movementState.GetMaxRotationSpeed(maxSpeeds, rotationSpeeds);
        if (rotationSpeeds.x > 0.0f && rotationSpeeds.z > 0.0f) {
            if (DAT_1438487e0 == arData.lookSpring.Position)
                CopyPoint(arData.lookSpring.Position, rotationSpeeds);
            arData.lookSpring.fSpringConstant = DAT_14379a7f8;
            arData.lookSpring.Simulate(DAT_145b5b6d4, rotationSpeeds);
            float pitch = arData.lookSpring.Position.z / rotationSpeeds.z;
            float yaw = arData.lookSpring.Position.x / rotationSpeeds.x;
            if (pitch > 1.0f)
                pitch = 1.0f;
            if (yaw > 1.0f)
                yaw = 1.0f;
            arData.lookInput = arData.lookInput * NiPoint2(pitch, yaw);
        }
    }
}
}
}   // namespace f4m_140f46000
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
