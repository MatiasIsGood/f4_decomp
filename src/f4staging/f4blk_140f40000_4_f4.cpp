// src/f4staging/f4blk_140f40000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "Actor.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <intrin.h>

// @f4 0x140f446c0
namespace f4m_140f446c0 {
// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiUnknown00;   // meaning unknown
    uint32_t uiUnknown04;   // meaning unknown
};

class InputEvent
{
public:
    enum HANDLED_RESULT { kUnhandled = 0, kContinue = 1, kStop = 2 };

    virtual ~InputEvent();

    uint32_t eDevice;
    int _DeviceID;
    uint32_t eEventType;   // 0 = button event
    InputEvent* pNext;
    uint32_t uiTimeCode;
    HANDLED_RESULT eHandled;
};

class ButtonEvent;

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void UnknownVirtual10();   // placeholders: slots this function does not use
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();

    void HandleInputEvent(const InputEvent* apEvent);

    bool bInputEventHandlingEnabled;   // name is a guess
};

class PlayerInputHandler : public BSInputEventUser
{
public:
    virtual void UnknownVirtual48();   // placeholder: not used here

    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class HeldStateHandler : public PlayerInputHandler
{
public:
    virtual void UpdateHeldStateActive(const ButtonEvent* apEvent);   // name is a guess
    virtual void SetHeldStateActive(bool abFlag);                     // name is a guess

    bool bHeldStateActive;      // name is a guess
    bool bTriggerReleaseEvent;  // name is a guess
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

// The game's free Find helper (out-of-line copies such as 0x1409eec70): index of the first slot equal to arItem, or -1.
template <class T, class Allocator, class U>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const U& arItem)
{
    uint32_t uiIndex = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.size && uiIndex == uint32_t(-1); ++i)
    {
        if (arArray.GetData()[i] == arItem)
            uiIndex = i;
    }
    return uiIndex;
}

class PlayerControls
{
public:
protected:
    void NotifyHandlers(InputEvent const* apEvent);
public:

    uint64_t uiUnknown00;   // base classes and Data, not used here
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    uint64_t uiUnknown78;
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
    BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator> HandlersA;
    BSTArray<HeldStateHandler*, BSTArrayHeapAllocator> HeldStateHandlersA;
    uint32_t uiTopGraphPoint[3];   // real arrays in the source (pdb layout)
    float pfGraphPointsA[3][10][2];
    uint32_t uiUnknown1BC;  // padding
    uint64_t uiUnknown1C0;  // ActionInterestedActorA, not used here
    uint64_t uiUnknown1C8;
    uint64_t uiUnknown1D0;
    BSSpinLock ActorArraySpinLock;
    void* pMovementHandler;
    void* pLookHandler;
    void* pSprintHandler;
    void* pReadyWeaponHandler;
    void* pAutoMoveHandler;
    void* pToggleRunHandler;
    void* pActivateHandler;
    void* pJumpHandler;
    void* pAttackHandler;
    void* pRunHandler;
    void* pSneakHandler;
    void* pTogglePOVHandler;
    void* pMeleeThrowHandler;
    void* pGrabRotationHandler;
    bool bNotifyingHandlers;
    bool bBlockPlayerInput;
    float CameraAutoRotationX;
    float CameraAutoRotationY;
};

extern BSReadWriteLock DAT_145ad4278;   // lock over the handler list (file-static in the source)
extern BSReadWriteLock DAT_145ad4280;   // lock over the held-state handler list (file-static in the source)

// src: PC_PDB_2019 0x140f446c0
void PlayerControls::NotifyHandlers(InputEvent const* apEvent)
{
    MemoryContextScope kContext(0x66);
    bNotifyingHandlers = true;
    DAT_145ad4278.LockForRead();
    for (BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>::iterator it = HandlersA.begin();
         apEvent->eHandled != InputEvent::kStop && it != HandlersA.end(); ++it)
    {
        (*it)->HandleInputEvent(apEvent);
        if ((*it)->ShouldHandleEvent(apEvent) && apEvent->eEventType == 0)
        {
            DAT_145ad4280.LockForRead();
            if (Find(HeldStateHandlersA, *it) != uint32_t(-1))
            {
                static_cast<HeldStateHandler*>(*it)->UpdateHeldStateActive(reinterpret_cast<const ButtonEvent*>(apEvent));
                static_cast<HeldStateHandler*>(*it)->bTriggerReleaseEvent = false;
            }
            DAT_145ad4280.UnlockRead();
        }
    }
    bNotifyingHandlers = false;
    DAT_145ad4278.UnlockRead();
}
}   // namespace f4m_140f446c0

// @f4 0x140f44b50
namespace f4m_140f44b50 {
// Movement output for one frame (PC_PDB_2019 layout).
struct MovementData
{
    NiPoint3A MovementRotation;   // 0x00
    NiPoint3A RotationSpeed;      // 0x10
    float fMovementSpeed;         // 0x20
};

struct PlayerControlsMovementData : public MovementData
{
    NiPoint3A TargetAngle_WS;   // 0x30
};

class TESCamera;

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const void* apEvent);
    bool bInputEventHandlingEnabled;   // 0x08
};

class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }
    long iRefCount;   // 0x00
};

class TESCameraState : public BSInputEventUser, public BSIntrusiveRefCounted
{
public:
    TESCamera* pCamera;   // 0x18
    unsigned int uiID;    // 0x20
};

class ThirdPersonState : public TESCameraState
{
public:
    unsigned char unknown_0028[0xf4 - 0x28];   // 0x28: not needed here
    float fCurrentYaw;                          // 0xf4
};

// Reference policy of BSTSmartPointer: the object counts its own references.
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { apObject->IncRef(); }
    static void Release(T* apObject) { if (apObject->DecRef() == 0) delete apObject; }
};
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { if (arOther.pPtr) RefManager<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefManager<T>::Release(pPtr); }
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    T* pPtr;   // 0x00
};

class TESCamera
{
public:
    virtual ~TESCamera();
    float RotationInput[2];     // 0x08
    float TranslationInput[3];  // 0x10
    float fZoomInput;           // 0x1c
    void* spCameraRoot;         // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
    bool bEnabled;              // 0x30
    BSTSmartPointer<TESCameraState> QCameraState() const { return spCurrentState; }
};

class PlayerCamera : public TESCamera
{
public:
    // The third-person family of camera states starts at ID 8.
    bool IsInThirdPerson() const { return spCurrentState.pPtr ? spCurrentState.pPtr->uiID >= 8 : false; }
};

extern PlayerCamera* DAT_1458ceb28;   // PlayerCamera singleton (pinstanceS)

// The movement-state interface inside Actor (at ActorState): only the slot called here is named.
class ActorMovementStateSlots
{
public:
    virtual void unresolved_vfunc_0();
    virtual unsigned int DoGetNumericID();
    virtual void DoGetPathingLocation(void* apLocation);
    virtual void DoGetLocation(NiPoint3& arLocation);
    virtual void DoGetEulerAngles(NiPoint3& arAngles);
};

// Actor's own virtual table up to ShouldPivotToFaceCamera; the shared Actor.h declares no virtual functions.
class ActorSlots
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual void unresolved_vfunc_205();
    virtual void unresolved_vfunc_206();
    virtual void unresolved_vfunc_207();
    virtual void unresolved_vfunc_208();
    virtual void unresolved_vfunc_209();
    virtual void unresolved_vfunc_210();
    virtual void unresolved_vfunc_211();
    virtual void unresolved_vfunc_212();
    virtual void unresolved_vfunc_213();
    virtual void unresolved_vfunc_214();
    virtual void unresolved_vfunc_215();
    virtual void unresolved_vfunc_216();
    virtual void unresolved_vfunc_217();
    virtual void unresolved_vfunc_218();
    virtual void unresolved_vfunc_219();
    virtual void unresolved_vfunc_220();
    virtual void unresolved_vfunc_221();
    virtual void unresolved_vfunc_222();
    virtual void unresolved_vfunc_223();
    virtual void unresolved_vfunc_224();
    virtual void unresolved_vfunc_225();
    virtual void unresolved_vfunc_226();
    virtual void unresolved_vfunc_227();
    virtual void unresolved_vfunc_228();
    virtual void unresolved_vfunc_229();
    virtual void unresolved_vfunc_230();
    virtual void unresolved_vfunc_231();
    virtual void unresolved_vfunc_232();
    virtual void unresolved_vfunc_233();
    virtual void unresolved_vfunc_234();
    virtual void unresolved_vfunc_235();
    virtual void unresolved_vfunc_236();
    virtual void unresolved_vfunc_237();
    virtual void unresolved_vfunc_238();
    virtual void unresolved_vfunc_239();
    virtual void unresolved_vfunc_240();
    virtual void unresolved_vfunc_241();
    virtual void unresolved_vfunc_242();
    virtual void unresolved_vfunc_243();
    virtual void unresolved_vfunc_244();
    virtual void unresolved_vfunc_245();
    virtual void unresolved_vfunc_246();
    virtual void unresolved_vfunc_247();
    virtual void unresolved_vfunc_248();
    virtual void unresolved_vfunc_249();
    virtual void unresolved_vfunc_250();
    virtual void unresolved_vfunc_251();
    virtual void unresolved_vfunc_252();
    virtual void unresolved_vfunc_253();
    virtual void unresolved_vfunc_254();
    virtual void unresolved_vfunc_255();
    virtual void unresolved_vfunc_256();
    virtual void unresolved_vfunc_257();
    virtual void unresolved_vfunc_258();
    virtual void unresolved_vfunc_259();
    virtual void unresolved_vfunc_260();
    virtual void unresolved_vfunc_261();
    virtual void unresolved_vfunc_262();
    virtual void unresolved_vfunc_263();
    virtual void unresolved_vfunc_264();
    virtual void unresolved_vfunc_265();
    virtual void unresolved_vfunc_266();
    virtual void unresolved_vfunc_267();
    virtual void unresolved_vfunc_268();
    virtual void unresolved_vfunc_269();
    virtual void unresolved_vfunc_270();
    virtual void unresolved_vfunc_271();
    virtual void unresolved_vfunc_272();
    virtual void unresolved_vfunc_273();
    virtual void unresolved_vfunc_274();
    virtual void unresolved_vfunc_275();
    virtual void unresolved_vfunc_276();
    virtual bool ShouldPivotToFaceCamera();   // +0x8a8
};

class IMovementPlayerControls
{
public:
    virtual ~IMovementPlayerControls();
    virtual void GetControllerOutput(unsigned int aeNumericID, PlayerControlsMovementData& arNormalizedOutputData) = 0;
};

// The part of PlayerControls in front of its IMovementPlayerControls base (0x30 bytes: the input receiver and four event sinks).
class PlayerControlsHeader
{
public:
    virtual void unresolved_vfunc_0();
    void* unknown_08[5];   // 0x08
};

class PlayerControls : public PlayerControlsHeader, public IMovementPlayerControls
{
protected:
    virtual void GetControllerOutput(unsigned int aeNumericID, PlayerControlsMovementData& arNormalizedOutputData);
private:
    void CalculateCameraLockedMovement(const Actor& arActor, PlayerControlsMovementData& arData);
    void CalculateScreenSpaceMovement(const Actor& arActor, PlayerControlsMovementData& arData);
};

void BSWrap(float& arValue, float afMin, float afMax);
TESForm* FUN_140152c90(unsigned int aiFormID);          // TESForm::GetFormByNumericID
bool FUN_140db0240(const Actor* apActor);               // Actor::UseScreenSpaceMovement
unsigned char FUN_140df76c0(const Actor* apActor);      // Actor::GetMobilityCrippled
extern const float DAT_142c49dd8;   // upper bound of the wrapped yaw
extern const float DAT_142c49ddc;   // lower bound of the wrapped yaw
extern float DAT_14371b7b0;         // speed multiplier with one crippled leg
extern float DAT_14371b7c8;         // speed multiplier with both legs crippled

// src: PC_PDB_2019 0x140f44b50
void PlayerControls::GetControllerOutput(unsigned int aeNumericID, PlayerControlsMovementData& arNormalizedOutputData)
{
    TESForm* pForm = FUN_140152c90(aeNumericID);
    Actor* pActor = pForm ? (pForm->cFormType == 0x41 ? static_cast<Actor*>(pForm) : 0) : 0;
    if (pActor)
    {
        if (DAT_1458ceb28->IsInThirdPerson() && FUN_140db0240(pActor))
        {
            CalculateScreenSpaceMovement(*pActor, arNormalizedOutputData);
        }
        else
        {
            CalculateCameraLockedMovement(*pActor, arNormalizedOutputData);
            if (DAT_1458ceb28->IsInThirdPerson() && reinterpret_cast<ActorSlots*>(pActor)->ShouldPivotToFaceCamera())
            {
                // Turn the movement by the difference between the camera yaw and the actor's heading.
                NiPoint3 currentOrientation_WS;
                reinterpret_cast<ActorMovementStateSlots*>(static_cast<ActorState*>(pActor))->DoGetEulerAngles(currentOrientation_WS);
                ThirdPersonState* pThirdPerson;
                {
                    BSTSmartPointer<TESCameraState> spState(DAT_1458ceb28->QCameraState());
                    pThirdPerson = spState ? static_cast<ThirdPersonState*>(spState.get()) : 0;
                }
                float fCameraYaw = pThirdPerson->fCurrentYaw;
                float fWrapMax = DAT_142c49dd8;
                float fWrapMin = DAT_142c49ddc;
                float& rfAngle = arNormalizedOutputData.MovementRotation.z;
                rfAngle += fCameraYaw - currentOrientation_WS.z;
                BSWrap(rfAngle, fWrapMin, fWrapMax);
            }
        }

        // Crippled legs slow the actor down.
        unsigned char eMobilityCrippled = FUN_140df76c0(pActor);
        if (eMobilityCrippled)
        {
            float fSpeedMultiplier = eMobilityCrippled == 1 ? DAT_14371b7b0 : DAT_14371b7c8;
            arNormalizedOutputData.fMovementSpeed *= fSpeedMultiplier;
        }
    }
}
}   // namespace f4m_140f44b50

// @f4 0x140f44cc0
namespace f4m_140f44cc0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryAutoTag {
    uint32_t prev;
    __forceinline MemoryAutoTag(uint32_t tag) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    __forceinline ~MemoryAutoTag() {
        DAT_146a8c9c0 = prev;
    }
};

class MemoryManager {
protected:
    static void UpdateInitState(char* instanceBuf, unsigned int* initState);
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[1];
extern "C" unsigned int DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

static __forceinline void* MemoryManager_Alloc(size_t size) {
    return MemoryManager::GetSingleton()->Allocate(size, 0, false);
}

struct PlayerControlsData {
    uint8_t unk00[0x4c];
};

class BSInputEventUser {
public:
    bool InputEventHandlingEnabled;

    virtual ~BSInputEventUser();
    __forceinline BSInputEventUser(bool enabled) : InputEventHandlingEnabled(enabled) {}

    static __forceinline void* operator new(size_t size) {
        return MemoryManager_Alloc(size);
    }
    static __forceinline void operator delete(void*) {}
};

class PlayerInputHandler : public BSInputEventUser {
public:
    PlayerControlsData& rData;
    bool InQuickContainer;

    __forceinline PlayerInputHandler(PlayerControlsData& data)
        : BSInputEventUser(true), rData(data), InQuickContainer(false) {}
};

class HeldStateHandler : public PlayerInputHandler {
public:
    bool bHeldStateActive;
    bool bTriggerReleaseEvent;

    __forceinline HeldStateHandler(PlayerControlsData& data)
        : PlayerInputHandler(data), bHeldStateActive(false), bTriggerReleaseEvent(false) {}
};

struct MovementHandler : public PlayerInputHandler {
    virtual ~MovementHandler();
    __forceinline MovementHandler(PlayerControlsData& data) : PlayerInputHandler(data) {}
};

struct LookHandler : public PlayerInputHandler {
    float fThumbstickMaxedSec;
    virtual ~LookHandler();
    __forceinline LookHandler(PlayerControlsData& data)
        : PlayerInputHandler(data), fThumbstickMaxedSec(0.0f) {}
};

struct SprintHandler : public HeldStateHandler {
    virtual ~SprintHandler();
    __forceinline SprintHandler(PlayerControlsData& data) : HeldStateHandler(data) {}
};

struct ReadyWeaponHandler : public PlayerInputHandler {
    bool bActionTaken;
    virtual ~ReadyWeaponHandler();
    __forceinline ReadyWeaponHandler(PlayerControlsData& data)
        : PlayerInputHandler(data), bActionTaken(false) {}
};

struct AutoMoveHandler : public PlayerInputHandler {
    virtual ~AutoMoveHandler();
    __forceinline AutoMoveHandler(PlayerControlsData& data) : PlayerInputHandler(data) {}
};

struct ToggleRunHandler : public PlayerInputHandler {
    virtual ~ToggleRunHandler();
    __forceinline ToggleRunHandler(PlayerControlsData& data) : PlayerInputHandler(data) {}
};

struct BSTSmartPointer {
    void* pObject;
    __forceinline BSTSmartPointer() : pObject(0) {}
};

struct ActivateHandler : public HeldStateHandler {
    BSTSmartPointer spInputLayer;
    bool bPressRegistered;
    bool bButtonHoldDebounceGrab;
    bool bButtonHoldDebounceExitPowerArmor;
    bool bHeldButtonActionSuccess;
    bool bProcessingLoopingActivate;
    virtual ~ActivateHandler();
    __forceinline ActivateHandler(PlayerControlsData& data)
        : HeldStateHandler(data),
          spInputLayer() {
        bPressRegistered = false;
        bButtonHoldDebounceGrab = false;
        bButtonHoldDebounceExitPowerArmor = false;
        bHeldButtonActionSuccess = false;
        bProcessingLoopingActivate = false;
    }
};

struct JumpHandler : public PlayerInputHandler {
    bool bDebounceAlternateExit;
    virtual ~JumpHandler();
    __forceinline JumpHandler(PlayerControlsData& data)
        : PlayerInputHandler(data), bDebounceAlternateExit(false) {}
};

struct AttackBlockHandler : public HeldStateHandler {
    uint8_t unk28[0x58];
    AttackBlockHandler(PlayerControlsData& data);
};

struct RunHandler : public HeldStateHandler {
    bool buttonPressed;
    virtual ~RunHandler();
    __forceinline RunHandler(PlayerControlsData& data)
        : HeldStateHandler(data), buttonPressed(false) {}
};

struct SneakHandler : public PlayerInputHandler {
    virtual ~SneakHandler();
    __forceinline SneakHandler(PlayerControlsData& data) : PlayerInputHandler(data) {}
};

struct TogglePOVHandler : public HeldStateHandler {
    BSTSmartPointer spInputLayer;
    bool bPressRegistered;
    bool NearbyWorkshop;
    virtual ~TogglePOVHandler();
    __forceinline TogglePOVHandler(PlayerControlsData& data)
        : HeldStateHandler(data),
          spInputLayer() {
        bPressRegistered = false;
        NearbyWorkshop = false;
    }
};

struct MeleeThrowHandler : public HeldStateHandler {
    bool bButtonHoldDebounce;
    bool bPressRegistered;
    bool bQueueThrow;
    virtual ~MeleeThrowHandler();
    __forceinline MeleeThrowHandler(PlayerControlsData& data)
        : HeldStateHandler(data),
          bButtonHoldDebounce(false),
          bPressRegistered(false),
          bQueueThrow(false) {}
};

struct GrabRotationHandler : public HeldStateHandler {
    unsigned char ucCurrentGrabRotAxis;
    virtual ~GrabRotationHandler();
    __forceinline GrabRotationHandler(PlayerControlsData& data)
        : HeldStateHandler(data), ucCurrentGrabRotAxis(0) {}
};

class PlayerControls {
public:
    uint8_t unk00[0x44];
    PlayerControlsData Data;
    uint8_t unk90[0x150];
    MovementHandler* pMovementHandler;
    LookHandler* pLookHandler;
    SprintHandler* pSprintHandler;
    ReadyWeaponHandler* pReadyWeaponHandler;
    AutoMoveHandler* pAutoMoveHandler;
    ToggleRunHandler* pToggleRunHandler;
    ActivateHandler* pActivateHandler;
    JumpHandler* pJumpHandler;
    AttackBlockHandler* pAttackHandler;
    RunHandler* pRunHandler;
    SneakHandler* pSneakHandler;
    TogglePOVHandler* pTogglePOVHandler;
    MeleeThrowHandler* pMeleeThrowHandler;
    GrabRotationHandler* pGrabRotationHandler;

private:
    void RegisterHandlers();
    void RegisterHandler(PlayerInputHandler* handler, bool held);
};

// src: PC_PDB_2019 0x140f44cc0
void PlayerControls::RegisterHandlers() {
    MemoryAutoTag tag(0x56);
    pMovementHandler = new MovementHandler(Data);
    pLookHandler = new LookHandler(Data);
    pSprintHandler = new SprintHandler(Data);
    pReadyWeaponHandler = new ReadyWeaponHandler(Data);
    pAutoMoveHandler = new AutoMoveHandler(Data);
    pToggleRunHandler = new ToggleRunHandler(Data);
    pActivateHandler = new ActivateHandler(Data);
    pJumpHandler = new JumpHandler(Data);
    pAttackHandler = new AttackBlockHandler(Data);
    pRunHandler = new RunHandler(Data);
    pSneakHandler = new SneakHandler(Data);
    pTogglePOVHandler = new TogglePOVHandler(Data);
    pMeleeThrowHandler = new MeleeThrowHandler(Data);
    pGrabRotationHandler = new GrabRotationHandler(Data);

    RegisterHandler(pMovementHandler, false);
    RegisterHandler(pLookHandler, false);
    RegisterHandler(pReadyWeaponHandler, false);
    RegisterHandler(pAutoMoveHandler, false);
    RegisterHandler(pToggleRunHandler, false);
    RegisterHandler(pActivateHandler, true);
    RegisterHandler(pJumpHandler, false);
    RegisterHandler(pSprintHandler, true);
    RegisterHandler(pGrabRotationHandler, true);
    RegisterHandler(pAttackHandler, true);
    RegisterHandler(pRunHandler, true);
    RegisterHandler(pSneakHandler, false);
    RegisterHandler(pTogglePOVHandler, true);
    RegisterHandler(pMeleeThrowHandler, true);
}
}   // namespace f4m_140f44cc0
