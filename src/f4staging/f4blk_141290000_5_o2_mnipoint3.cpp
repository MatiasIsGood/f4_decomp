// src/f4staging/f4blk_141290000_5_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1412952f0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1412952f0 {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1412952f0 (type name)
class NiQuaternion {
public:
    // src: reasoned names for the scalar and vector components
    float w;
    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 0x1412952f0
struct RotationPositionInfo {
    RotationPositionInfo(const RotationPositionInfo& other)
        : Position(other.Position.x, other.Position.y, other.Position.z),
          Rotation(other.Rotation)
    {}

    NiPoint3 Position;
    NiQuaternion Rotation;
};

// src: PC_PDB_2019 0x1412952f0
class EaseInEaseOutInterpolator {};

// src: PC_PDB_2019 0x141290610
template <class T>
class GetCurrentRotationPositionFunctor {
public:
    template <class U>
    void operator()(U& aCurrent, U aStart, U aFinish, float aInterpolation) const;
};

// src: PC_PDB_2019 0x1412952f0
template <class T, class Interpolator, template <class> class CurrentFunctor>
class BSTInterpolator {
public:
    void GetCurrent(T& aCurrent);

protected:
    float GetInterpolationValue(); // src: PC_PDB_2019 0x1412953e0

private:
    Interpolator Interpolate;
    CurrentFunctor<T> GetCurr;
    T Start;
    T Finish;
    float fDuration;
    float fStartTime;
    bool bFinished;
};

// src: PC_PDB_2019 0x1412952f0
template <>
void BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator,
    GetCurrentRotationPositionFunctor>::GetCurrent(RotationPositionInfo& aCurrent)
{
    GetCurr(aCurrent, Start, Finish, GetInterpolationValue());
}
}   // namespace f4m_1412952f0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
