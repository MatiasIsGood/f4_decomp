// src/f4staging/f4blk_140c20000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <math.h>

// @f4 0x140c21580
namespace f4m_140c21580 {
template <class T> class BSTPointDefaultOps {};
template <class T, class Ops = BSTPointDefaultOps<T> >
struct BSTPoint2 {
    T x, y;
    BSTPoint2(T ax, T ay) : x(ax), y(ay) {}
    BSTPoint2 operator*(T scale) const { return BSTPoint2(x * scale, y * scale); }
    BSTPoint2 operator/(T scale) const { return *this * (T(1) / scale); }
    BSTPoint2& operator+=(const BSTPoint2& other) { x += other.x; y += other.y; return *this; }
    BSTPoint2& operator=(const BSTPoint2& other) { x = other.x; y = other.y; return *this; }
};

extern SettingT<INISettingCollection> fPipboyRotateFollowSpeed, fPipboyRotateSpeed;
extern float DAT_145b5b6d4;

class PipboyManager {
    char pad00[0x24];
    BSTPoint2<float> InputVector, NewInput;
protected:
    void SmoothInput();
};

// src: PC_PDB_2019 0x140c21580
void PipboyManager::SmoothInput()
{
    // Q14: Compute the rotation step before reading the follow speed.
    const float step = fPipboyRotateSpeed.uValue.f * DAT_145b5b6d4;
    const float follow = fPipboyRotateFollowSpeed.uValue.f;
    const float whole = floorf(follow);
    const float oldWeight = whole * step;
    const float newWeight = (follow - whole) * step;
    const float totalWeight = follow * step;
    BSTPoint2<float> weighted = InputVector * oldWeight;
    weighted += NewInput * newWeight;
    InputVector = weighted / totalWeight;
}
}   // namespace f4m_140c21580
