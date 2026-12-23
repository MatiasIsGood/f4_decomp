// src/f4staging/f4blk_141ae0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141aeecc0
namespace f4m_141aeecc0 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }
    NiPoint3 operator+(const NiPoint3& arPoint) const { return NiPoint3(x + arPoint.x, y + arPoint.y, z + arPoint.z); }
    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    float operator*(const NiPoint3& arPoint) const { return x * arPoint.x + y * arPoint.y + z * arPoint.z; }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }

    float x, y, z;
};

class BSAudioManager;

BSAudioManager* FUN_141ac9a70();                          // BSAudioManager::QPlatformInstance
const NiPoint3* FUN_141acceb0(BSAudioManager* apManager);   // BSAudioManager::GetListenerFront (listener position)
const NiPoint3* FUN_141acced0(BSAudioManager* apManager);   // BSAudioManager::GetListenerFront (second listener vector)

class BSGameSound
{
public:
    virtual ~BSGameSound();

protected:
    float CalcEffectiveDistance(const NiPoint3& arActualPosition, NiPoint3& arEffectivePosition) const;

    uint64_t uiUnknown08;        // MonitorsA (BSTSmallArray), not used here
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    NiPoint3 vBeamEnd;           // +0x30
    NiPoint3 BackupPosition;     // +0x3C
    uint32_t uiFileDir;          // +0x48 File (BSResource::ID)
    uint32_t uiFileName;
    uint32_t uiFileExt;
    uint32_t uiFilePad;
    void* pQueuedMessagesHead;   // +0x58 QueuedMessages
    void* pQueuedMessagesTail;
    void* spSource;              // +0x68
    const void* pCategory;       // +0x70
    const void* pOutputModel;    // +0x78
    const void* pEffectChain;    // +0x80
    uint64_t uiLastPositionSetTime;  // +0x88
    unsigned int uiSoundID;          // +0x90
    unsigned int uiSoundTypeFlags;   // +0x94
    unsigned int uiStateFlags;       // +0x98
};

// src: PC_PDB_2019 0x141aeecc0
float BSGameSound::CalcEffectiveDistance(const NiPoint3& arActualPosition, NiPoint3& arEffectivePosition) const
{
    const NiPoint3& listenerPos = *FUN_141acceb0(FUN_141ac9a70());
    arEffectivePosition = arActualPosition;
    bool bBeam = ((uiStateFlags >> 6) & 1) != 0;
    if (bBeam)
    {
        NiPoint3 beamEnd = vBeamEnd;
        NiPoint3 toBeamEnd = beamEnd - arActualPosition;
        float fDot = (listenerPos - arActualPosition) * toBeamEnd;
        if (fDot > 0.0f)
        {
            float fLengthSq = toBeamEnd * toBeamEnd;
            if (fLengthSq <= fDot)
            {
                arEffectivePosition = beamEnd;
            }
            else
            {
                float fRatio = fDot / fLengthSq;
                arEffectivePosition = toBeamEnd * fRatio + arActualPosition;
            }
        }
    }
    else if ((uiSoundTypeFlags & 0x400) || ((uiSoundTypeFlags & 2) && !(uiSoundTypeFlags & 4)))
    {
        arEffectivePosition = listenerPos + *FUN_141acced0(FUN_141ac9a70()) * 69.99f;
    }
    return (arEffectivePosition - listenerPos).Length();
}
}   // namespace f4m_141aeecc0
