#include "f4_common.h"
#include "BSFaceGenAnimationData.h"

extern float DAT_1437333c8;   // the scale of the lids' movement: a game setting's value (its name is not in the symbol map)

// Has the eyelids follow the eyes by the given amount; a change asks for an update.
// src: PC_PDB_2019 (the name, as the caller's copy declares it); the body was matched from the code; the parameter name is ours
void BSFaceGenAnimationData::SetLidsToFollowEyes(float afValue)
{
    if (!(afValue == fLidsFollowingEyes)) {
        const float fScale = DAT_1437333c8;
        bMustUpdate = true;
        fLidsFollowingEyes = fScale * afValue;
    }
}
