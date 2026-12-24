#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFaceGenAnimationData.h"

// Copies one FaceEmotionalIdles::InstanceData into another (0x1409c1070; its name is not in the symbol map).
FaceEmotionalIdles::InstanceData* FUN_1409c1070(FaceEmotionalIdles::InstanceData* apTo, const FaceEmotionalIdles::InstanceData* apFrom);

// Takes another face's state for character generation: its emotional idle, expression, blink state, lid position and
// the three sets of morph channels.
// src: PC_PDB_2019 (the name, as the caller's copy tagged PC_PDB_2019 declares it); the body was matched from the code
void BSFaceGenAnimationData::CopyDataForCharGen(BSFaceGenAnimationData* apOther)
{
    if (!apOther)
        return;
    FUN_1409c1070(&EmotionalIdleHandle, &apOther->EmotionalIdleHandle);
    sExpression = apOther->sExpression;
    eBlinkState = apOther->eBlinkState;
    fBlinkTime = apOther->fBlinkTime;
    fLidsFollowingEyes = apOther->fLidsFollowingEyes;
    memcpy_s(CurrentSpeechMorphData, sizeof(CurrentSpeechMorphData), apOther->CurrentSpeechMorphData, sizeof(apOther->CurrentSpeechMorphData));
    memcpy_s(CurrentMorphData, sizeof(CurrentMorphData), apOther->CurrentMorphData, sizeof(apOther->CurrentMorphData));
    memcpy_s(CurrentEmotionalStateData, sizeof(CurrentEmotionalStateData), apOther->CurrentEmotionalStateData, sizeof(apOther->CurrentEmotionalStateData));
}
