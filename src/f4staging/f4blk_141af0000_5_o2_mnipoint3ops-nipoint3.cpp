// src/f4staging/f4blk_141af0000_5_o2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141af55f0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141af55f0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern const float DAT_143842cd0; // fSecondsPerMillisecondC

struct X3DAUDIO_VECTOR {
    float x;
    float y;
    float z;
};

struct X3DAUDIO_LISTENER {
    X3DAUDIO_VECTOR OrientFront;
    X3DAUDIO_VECTOR OrientTop;
    X3DAUDIO_VECTOR Position;
    X3DAUDIO_VECTOR Velocity;
    void* pCone;
};

class BSAudioListener {
public:
    virtual ~BSAudioListener();
    virtual void SetPosition(const NiPoint3& arNewPosition);

    NiPoint3 kPosition;
    NiPoint3 kForward;
    NiPoint3 kUp;
    NiPoint3 kVelocity;
    unsigned __int64 uiLastUpdateTime;
    unsigned int unk40;
};

class BSXAudio2AudioListener : public BSAudioListener {
public:
    virtual void SetPosition(const NiPoint3& arNewPosition);

    X3DAUDIO_LISTENER X3DListener;
};

// Q14: passing X3DAUDIO_VECTOR& keeps the trailing uiLastUpdateTime store after the branch.
static inline void SetX3DVector(X3DAUDIO_VECTOR& arDst, float fX, float fY, float fZ) {
    arDst.x = fX;
    arDst.y = fZ;
    arDst.z = fY;
}

// src: PC_PDB_2019 0x141af55f0
void BSXAudio2AudioListener::SetPosition(const NiPoint3& arNewPosition) {
    unsigned __int64 uiNow = GetTickCount64();
    NiPoint3 kOldPosition(X3DListener.Position.x, X3DListener.Position.y, X3DListener.Position.z);
    kPosition = arNewPosition;
    X3DListener.Position.x = arNewPosition.x;
    X3DListener.Position.y = arNewPosition.z;
    X3DListener.Position.z = arNewPosition.y;
    float fElapsed = static_cast<float>(uiNow - uiLastUpdateTime) * DAT_143842cd0;
    if (fElapsed > 0.0f) {
        NiPoint3 kNewPosition(X3DListener.Position.x, X3DListener.Position.y, X3DListener.Position.z);
        kNewPosition -= kOldPosition;
        float fInvElapsed = 1.0f / fElapsed;
        float fVelX = kNewPosition.x * fInvElapsed;
        float fVelY = kNewPosition.y * fInvElapsed;
        fInvElapsed *= kNewPosition.z; // Q14: coalesce Z velocity into the reciprocal register
        kVelocity.x = fVelX;
        kVelocity.y = fVelY;
        kVelocity.z = fInvElapsed;
        SetX3DVector(X3DListener.Velocity, fVelX, fVelY, fInvElapsed);
    }
    uiLastUpdateTime = uiNow;
}
}   // namespace f4m_141af55f0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
