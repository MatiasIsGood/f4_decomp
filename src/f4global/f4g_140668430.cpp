#include "f4_common.h"
#include "BSFaceGenAnimationData.h"

// The name every BSFaceGenAnimationData carries as extra data, "FAD": a function-local static BSFixedString (its once flag
// at 0x1459de7f8, its exit-time destructor 0x142bb6e90), built here or by 0x140668690, whichever runs first.
extern unsigned int DAT_1459de7f8;
extern BSFixedString DAT_1459de7f0;
extern const char DAT_142cea420[];   // "FAD"
void FUN_142bb6e90();
// An empty BSFixedString kept the same way (0x1458d4170, once flag 0x1458d4178, exit-time destructor 0x142b57d10), shared
// with other units.
extern unsigned int DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];   // the empty string
void FUN_142b57d10();
extern const void* DAT_142ce9c58[];   // the vftable, ??_7BSFaceGenAnimationData@@6B@
extern const char* DAT_143733488;   // the default expression: a game setting's string value (its name is not in the symbol map)
extern float DAT_143733398;   // fBlinkDelayMin
extern float DAT_1437333b0;   // fBlinkDelayMax
extern float DAT_1437334b8;   // the transition time into the first emotional idle

// The base's constructor and BSFixedString's, called by name: include/ has no NiExtraData yet, so the base cannot be
// named in an initialiser list and the members cannot be constructed in one either (they would run before the base).
void FUN_141b96610(void* apThis, const BSFixedString& arName);   // NiExtraData::NiExtraData(const BSFixedString&)
FaceEmotionalIdles::InstanceData* FUN_1409c1030(FaceEmotionalIdles::InstanceData* apHandle);   // FaceEmotionalIdles::InstanceData::InstanceData()
int FUN_1409c10b0(FaceEmotionalIdles::InstanceData* apHandle);   // a FaceEmotionalIdles::InstanceData function whose name is not in the symbol map
void FUN_141b41ca0(BSFixedString* apThis);   // BSFixedString::BSFixedString()
BSFixedString* FUN_141b41d40(BSFixedString* apThis, const char* apString);   // BSFixedString::BSFixedString(const char*)
BSFixedString& FUN_141b41e70(BSFixedString* apThis, const char* apString);   // BSFixedString::operator=(const char*)
BSFixedString& FUN_141b41ed0(BSFixedString* apThis, const BSFixedString* apOther);   // BSFixedString::operator=(const BSFixedString&)
namespace BSRandom {
    float Float(float afMin, float afMax);   // 0x141b12e50
}

// A face at rest: no morphs, the first blink due after a random delay, no lip sync, and the default expression as its
// emotional idle (the empty expression when that idle cannot be entered).
// src: PC_PDB_2019 0x140668430
BSFaceGenAnimationData::BSFaceGenAnimationData()
{
    if (!(DAT_1459de7f8 & 1)) {
        DAT_1459de7f8 |= 1;
        FUN_141b41d40(&DAT_1459de7f0, DAT_142cea420);
        atexit(FUN_142bb6e90);
    }
    FUN_141b96610(this, DAT_1459de7f0);
    *reinterpret_cast<const void**>(NiExtraData_) = DAT_142ce9c58;
    fCurrentSpeechTime = 0.0f;
    FUN_1409c1030(&EmotionalIdleHandle);
    // eBlinkState, below, and hLipSynchAnim, further down, are the two stores this function cannot make through their
    // member: written as `eBlinkState = 0` the compiler knows the store cannot touch the members around it and schedules
    // it one instruction later than the game's build does, and the same for the handle. Through this they keep their
    // place. The subscript is part of it: `*(uint32_t*)((char*)this + 0x2a8) = 0` schedules like the member again.
    // With NiExtraData in include/ this whole body becomes an initialiser list, which has no such freedom.
    ((uint32_t*)((char*)this + 0x2a8))[0] = 0;   // eBlinkState
    fLidsFollowingEyes = 0.0f;
    AnimLock.owningThread = 0;
    AnimLock.lockCount = 0;
    (void)*reinterpret_cast<volatile uint64_t*>(&AnimLock);   // the game reads the lock back as one quadword here
    ((uint64_t*)((char*)this + 0x2c0))[0] = 0;   // hLipSynchAnim.pEntry
    hCurrentSound.iSoundID = 0xffffffff;
    hCurrentSound.bAssumeSuccess = false;
    hCurrentSound.eState = 0;
    FUN_141b41ca0(&sExpression);
    bChangedLastUpdate = false;
    bMustUpdate = false;
    bDoNotUpdateNextTime = false;
    bDead = false;
    eSex = static_cast<SEX>(0);
    ucLipSynchState = LS_DONE;
    memset(CurrentSpeechMorphData, 0, sizeof(CurrentSpeechMorphData));
    memset(CurrentMorphData, 0, sizeof(CurrentMorphData));
    memset(CurrentEmotionalStateData, 0, sizeof(CurrentEmotionalStateData));
    fBlinkTime = BSRandom::Float(DAT_143733398, DAT_1437333b0);
    FUN_1409c10b0(&EmotionalIdleHandle);
    FUN_141b41e70(&sExpression, DAT_143733488);
    if (FaceEmotionalIdles::TransitionToState(sExpression, EmotionalIdleHandle, DAT_1437334b8) != 0) {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            atexit(FUN_142b57d10);
        }
        FUN_141b41ed0(&sExpression, &DAT_1458d4170);
    }
}
