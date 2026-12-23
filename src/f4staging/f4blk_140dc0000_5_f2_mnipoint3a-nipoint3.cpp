// src/f4staging/f4blk_140dc0000_5_f2_mnipoint3a-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x140dc5320
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140dc5320 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// Layouts the shared headers do not carry yet.  // src: PDB 1.10.155

class BGSAction;
class ActorMover;
class BSPathingRequest;
class PathingRequestFlyAction;
class TESIdleForm;
// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* object) {
        T* old = m_pObject;
        if (old != object) {
            if (object) object->IncRefCount();
            m_pObject = object;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFRHandle;

// bspathfinding/bspathingrequest.h: BSPathingGoal  // src: PDB 1.10.155
struct BSPathingGoal
{
    NiPoint3 TargetPoint;              // 0x0
    float fTargetAngleTolerance;       // 0xc
    BSPathingLocation Location;        // 0x10
    float fZDelta;                     // 0x40
    float fGoalRadius;                 // 0x44
    float fNormalizedSpeedAtGoal;      // 0x48
};

// bspathfinding/bspathingrequest.h: BSPathingStart  // src: PDB 1.10.155
struct BSPathingStart
{
    BSPathingLocation Location;        // 0x0
    float Tangent;                     // 0x30
};

// bspathfinding/bspathingrequest.h: BSPathingRequest  // src: PDB 1.10.155
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();       // 0x0
    virtual unsigned int GetType();    // 0x8

    long uiRefCount;                   // 0x8
    BSPathingStart Start;              // 0x10
    BSPathingGoal Goal;                // 0x48
};

// bspathfinding/pathingrequestflyaction.h: PathingRequestFlyAction  // src: PDB 1.10.155
class PathingRequestFlyAction : public BSPathingRequest
{
public:
    char pad_098[0xc8];                // the flight parameters this entry point does not read
    int eActionType;                   // 0x160: DEFAULT_OBJECT
    TESObjectREFRHandle hTarget;       // 0x164
    NiPoint3 TargetLocation;           // 0x168
    const TESIdleForm* pFormEntry;     // 0x178
    const TESIdleForm* pFormAction;    // 0x180
    const TESIdleForm* pFormActionFailed;  // 0x188
    bool bDisableCollisionChecks;      // 0x190
    unsigned int uiTargetCollisionGroup;   // 0x194
};

// shared/formcomponents/tesidleform.h: TESIdleForm  // src: PDB 1.10.155
class TESIdleForm
{
public:
    char pad_000[0x50];
    BSFixedString AnimEventName;       // 0x50
};

// shared/forms/bgsdefaultobjectmanager.h: BGSDefaultObjectManager  // src: PDB 1.10.155
class BGSDefaultObjectManager : public TESForm
{
public:
    TESForm* pObjectArray[394];        // 0x20
};

// bssystem/bstsmartpointer.h: ActionInput  // src: PDB 1.10.155
struct ActionInputData
{
    ActionInputData() {}
    ActionInputData(float value) : fData(value) {}
    union
    {
        float fData;
        int iData;
        unsigned int uiData;
    };
};

// shared/ai/action.h: ActionInput  // src: PDB 1.10.155
struct ActionInput
{
    void** vftable;                    // 0x0
    TESObjectREFR* spRef;              // 0x8
    TESObjectREFR* spTargetRef;        // 0x10
    BGSAction* pAction;                // 0x18
    int ePriority;                     // 0x20
    ActionInputData ActionData;        // 0x24
};

// shared/ai/action.h: ActionOutput  // src: PDB 1.10.155
struct ActionOutput
{
    BSFixedString AnimEvent;           // 0x0
    BSFixedString TargetAnimEvent;     // 0x8
    int iResult;                       // 0x10
    TESIdleForm* pSequence;            // 0x18
    const TESIdleForm* pAnimObjIdle;   // 0x20
    unsigned int uiSequenceIndex;      // 0x28
};

// shared/ai/action.h: BGSActionData  // src: PDB 1.10.155
struct BGSActionData : ActionInput, ActionOutput
{
    unsigned int uiFlags;              // 0x58
};

// shared/ai/action.h: TESActionData  // src: PDB 1.10.155
struct TESActionData : BGSActionData
{
};

// bssystem/bstsmartpointer.h: BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
template<> class BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    ~BSTSmartPointer()
    {
        BSPathingRequest* request = pPtr;
        if (request && _InterlockedDecrement(&request->uiRefCount) == 0)
            delete request;
    }

    BSPathingRequest* operator->() const { return pPtr; }

    BSPathingRequest* pPtr;
};

extern "C" {
extern const float DAT_142c48d60;                        // 1.0f
extern const float DAT_142c48d68;                        // FLT_MAX
extern const unsigned char DAT_142c4a270[];              // BGSActionData vftable
extern const unsigned char DAT_142c4a2a8[];              // TESActionData vftable
extern const float DAT_142c4b190;                        // 0.000001f
extern const float DAT_142c5442c;                        // 0.1f
extern unsigned __int64 DAT_145aa4710;                   // ActorMediator* pinstanceS

ActorMover* FUN_140dadfb0(Actor* apActor);               // Actor::GetCurrentActorMover  // src: PDB 1.10.155
void FUN_140f21130(ActorMover* apMover, BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>* aspRequest); // ActorMover::GetCurrentRequest  // src: PDB 1.10.155
unsigned int FUN_1407932a0();                            // PathingRequestFlyAction::GetClassType  // src: PDB 1.10.155
void FUN_140db8230(Actor* apActor, int aeFlyState);      // Actor::SetFlyState  // src: PDB 1.10.155
BGSDefaultObjectManager* FUN_14006b2a0();                // BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance  // src: PDB 1.10.155
void FUN_14016a990(ActionInput* pInput, int ePriority, Actor* arRef, BGSAction* pAction, TESObjectREFR* pTargetRef, ActionInputData actionData); // ActionInput::ActionInput  // src: PDB 1.10.155
void FUN_141b41ca0(BSFixedString* pString);              // BSFixedString::BSFixedString  // src: PDB 1.10.155
void FUN_141b41ed0(BSFixedString* pString, const BSFixedString* apOther); // BSFixedString::operator=  // src: PDB 1.10.155
void FUN_141b41e60(BSFixedString* pString);              // BSFixedString::~BSFixedString  // src: PDB 1.10.155
float FUN_1424e9fa0(const NiPoint3* apVector);           // MovementUtils::ComputeHeadingFromVector  // src: PDB 1.10.155
float FUN_142503660(BSPathingGoal* apGoal, const NiPoint3& arPoint, float afMaxAbsAngle); // BSPathingGoal::GetZAngle  // src: PDB 1.10.155
void FUN_140dc4f30(Actor* apActor, const NiPoint3* apLocation, const NiPoint3& apTargetOrient); // Actor::SetupGraphTweener  // src: PDB 1.10.155
void FUN_140e20fb0(void* apMediator, BGSActionData* apData); // ActorMediator::DoAction  // src: PDB 1.10.155
void FUN_14016a880(ActionInput* pInput);                 // ActionInput::~ActionInput  // src: PDB 1.10.155
}

// Actor::StartFlightActionEntry  // src: PC_PDB_2019 0x140dc5320
extern "C" void FUN_140dc5320(Actor* apActor)
{
    BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> sprequest;
    FUN_140f21130(FUN_140dadfb0(apActor), &sprequest);
    if (sprequest.pPtr != nullptr)
    {
        if (sprequest->GetType() == FUN_1407932a0())
        {
            PathingRequestFlyAction* pFlyAction = (PathingRequestFlyAction*)sprequest.pPtr;
            FUN_140db8230(apActor, 6);                   // FLY_STATE_ACTION

            const int actionType = pFlyAction->eActionType;
            BGSDefaultObjectManager* defaults = FUN_14006b2a0();

            TESActionData actionData;
            FUN_14016a990(&actionData, 0, apActor,
                          (BGSAction*)defaults->pObjectArray[actionType],
                          nullptr, 0.0f);
            FUN_141b41ca0(&actionData.AnimEvent);
            FUN_141b41ca0(&actionData.TargetAnimEvent);
            actionData.iResult = 0;
            actionData.pSequence = nullptr;
            actionData.pAnimObjIdle = nullptr;
            actionData.vftable = (void**)DAT_142c4a2a8;
            actionData.uiSequenceIndex = 0;
            actionData.uiFlags = 0;
            FUN_141b41ed0(&actionData.AnimEvent, &pFlyAction->pFormEntry->AnimEventName);

            {
                NiPointer<TESObjectREFR> spflyActionTarget;
                const TESObjectREFRHandle& target = pFlyAction->hTarget;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(target, spflyActionTarget);

                TESObjectREFR* pTarget = spflyActionTarget.m_pObject;
                NiPoint3 vecToTarget;
                if (pTarget != nullptr)
                {
                    const __m128& vecDelta = _mm_sub_ps(pTarget->data.Location, apActor->data.Location);
                    float fZAngle = apActor->data.Location.z;
                    const float x = vecDelta.m128_f32[0];
                    const float y = vecDelta.m128_f32[1];
                    float fLength = sqrtf(x * x + y * y);
                    if (fLength > DAT_142c4b190)
                    {
                        float fReciprocal = DAT_142c48d60 / fLength;
                        vecToTarget.x = vecDelta.m128_f32[0] * fReciprocal;
                        vecToTarget.y = vecDelta.m128_f32[1] * fReciprocal;
                        vecToTarget.z = 0.0f * fReciprocal;
                        if (fLength > DAT_142c5442c)
                            fZAngle = FUN_1424e9fa0(&vecToTarget);
                    }
                    else
                    {
                        vecToTarget.x = 0.0f;
                        vecToTarget.y = 0.0f;
                        vecToTarget.z = 0.0f;
                    }
                    FUN_140dc4f30(apActor, &pTarget->data.Location, NiPoint3(0.0f, 0.0f, fZAngle));
                }
                else
                {
                    BSPathingGoal& goal = sprequest.pPtr->Goal;
                    const float angle = FUN_142503660(&goal, goal.Location.Location, DAT_142c48d68);
                    FUN_140dc4f30(apActor, &pFlyAction->TargetLocation, NiPoint3(0.0f, 0.0f, angle));
                }
                FUN_140e20fb0((void*)DAT_145aa4710, &actionData);
            }

            actionData.vftable = (void**)DAT_142c4a270;
            FUN_141b41e60(&actionData.TargetAnimEvent);
            FUN_141b41e60(&actionData.AnimEvent);
            FUN_14016a880(&actionData);
        }
    }
}
}   // namespace f4m_140dc5320
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
