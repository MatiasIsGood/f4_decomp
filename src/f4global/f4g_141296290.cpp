#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// src: PC_PDB_2019 0x141296290 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, bases and layouts of the stand-in types)

// appTimer.uiLastTime (src: PDB 1.10.155: the member uiLastTime, at +0x18, of the global BSTimer appTimer); the shared map names neither
extern unsigned __int64 DAT_145b5b6d8;

// src: PDB 1.10.155 (class, the constructor, the size, 0x1)
class EaseInEaseOutInterpolator
{
public:
    EaseInEaseOutInterpolator();
};

// src: PDB 1.10.155 (class template, the constructor, the size, 0x1)
template <class T>
class GetCurrentRotationPositionFunctor
{
public:
    GetCurrentRotationPositionFunctor();
};

// src: PDB 1.10.155 (class, the constructors, static members and members, the size, 0x10)
class NiQuaternion
{
public:
    NiQuaternion(float fAngle, const NiPoint3& axis);
    NiQuaternion(float w, float x, float y, float z);
    NiQuaternion();

    static const NiQuaternion IDENTITY;
    static const NiQuaternion ZERO;
    static const float ms_fEpsilon;

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PDB 1.10.155 (struct, members, the size, 0x1c)
struct RotationPositionInfo
{
    NiPoint3 Position;
    NiQuaternion Rotation;
};

// src: PDB 1.10.155 (class template and its instantiation, members, the size, 0x48)
template <class TValue, class TInterpolator, template <class> class TFunctor>
class BSTInterpolator
{
public:
    void StartInterpolation(TValue aStart, TValue aFinish, float afMilliseconds, float afStartPercent);
    void StartInterpolation(TInterpolator& aInterpFunc, TFunctor<TValue>& aCurrFunc, TValue aStart, TValue aFinish,
                            float afMilliseconds, float afStartPercent)
    {
        Interpolate = aInterpFunc;
        GetCurr = aCurrFunc;
        Start = aStart;
        Finish = aFinish;
        fStartTime = static_cast<float>(DAT_145b5b6d8) - afMilliseconds * afStartPercent;
        fDuration = afMilliseconds;
        bFinished = false;
    }

    TInterpolator Interpolate;  // 00
    TFunctor<TValue> GetCurr;   // 01
    TValue Start;               // 04
    TValue Finish;              // 20
    float fDuration;            // 3c
    float fStartTime;           // 40
    bool bFinished;             // 44
};

// src: PC_PDB_2019 0x141296290
template <>
void BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, GetCurrentRotationPositionFunctor>::StartInterpolation(
    RotationPositionInfo aStart, RotationPositionInfo aFinish, float afMilliseconds, float afStartPercent)
{
    StartInterpolation(Interpolate, GetCurr, aStart, aFinish, afMilliseconds, afStartPercent);
}
