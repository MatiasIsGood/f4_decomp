// src/f4staging/f4blk_140ff0000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140ffa890
namespace f4m_140ffa890 {
class TESObjectREFR {public:virtual ~TESObjectREFR();};
class Actor:public TESObjectREFR {public:float GetAimHeading()const;};
template<class T> class NiPointer {public:T* ptr;};
class BGSAction;
class ActionInput {
public:
    struct Data {union {float fData;int iData;unsigned int uiData;};Data():fData(0) {}};
    enum ACTIONPRIORITY {};
    virtual ~ActionInput();
    NiPointer<TESObjectREFR> spRef,spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
    BSFixedString AnimEvent,TargetAnimEvent;
    int iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};
class BGSActionData:public ActionInput,public ActionOutput {public:unsigned int uiFlags;};
class TESActionData:public BGSActionData {};
template<class T> struct __declspec(align(8)) BSScrapArray {unsigned char storage[32];};
namespace AnimationSystemUtils {class UtilsClipData;}
class NiPoint3 {
public:
    float x,y,z;
    float UnitizeGetLength();
    float GetZAngleFromVector()const;
};
float GetAngleDelta(float first,float second);
enum COMBAT_DIRECTION {};
class CombatUtilities {public:static COMBAT_DIRECTION GetCombatDirection(float angle);};
class CombatAnimation {
public:
    enum ANIM {};
    enum STATE {};
    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    STATE eState;
    CombatAnimation(Actor*,ANIM,ActionInput::Data);
};
class CombatMovementAnimation:public CombatAnimation {
public:
    NiPoint3 MovementVector,EndLocation;
    float fMovementDirection,fMovementDistance;
    CombatMovementAnimation(Actor* actor,ANIM anim,const NiPoint3& movement);
};
// src: PC_PDB_2019 0x140ffa890
CombatMovementAnimation::CombatMovementAnimation(Actor* actor,ANIM anim,const NiPoint3& movement)
    :CombatAnimation(actor,anim,ActionInput::Data()),MovementVector(movement) {
    NiPoint3* vector=&MovementVector;
    fMovementDistance=vector->UnitizeGetLength();
    float direction=0;
    if(vector->x!=0 || vector->y!=0)direction=vector->GetZAngleFromVector();
    fMovementDirection=direction;
    float heading=static_cast<Actor*>(ActionData.spRef.ptr)->GetAimHeading();
    ActionData.ActionData.iData=CombatUtilities::GetCombatDirection(GetAngleDelta(heading,direction));
}
}   // namespace f4m_140ffa890
