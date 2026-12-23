#include "f4_common.h"
#include "BSFaceGenAnimationData.h"

extern const float DAT_1437333e0;   // fFGBlinkClosedValue (a game setting's value)
extern const unsigned int DAT_1437333f8;   // the morph channel of the left eye's lid
extern const unsigned int DAT_143733410;   // the morph channel of the right eye's lid

template<class T> inline T Smaller(const T& a, const T& b) { return a < b ? a : b; }
template<class T> inline T Larger(const T& a, const T& b) { return a > b ? a : b; }

// Closes both eyes by the given amount, from where the lids rest towards the closed value.
// src: PC_PDB_2019 0x1406683c0
void BSFaceGenAnimationData::BlinkEyes(float afAmount)
{
    const float maximum = DAT_1437333e0;
    const float interpolated = fLidsFollowingEyes + (maximum - fLidsFollowingEyes) * afAmount;
    const float blink = Larger(Smaller(maximum, interpolated), 0.0f);
    CurrentMorphData[DAT_1437333f8] = 0.0f > blink ? 0.0f : blink;
    CurrentMorphData[DAT_143733410] = 0.0f > blink ? 0.0f : blink;
}
